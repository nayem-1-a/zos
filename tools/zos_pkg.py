#!/usr/bin/env python3
"""Safe fixture-only ZOS package installer; never touches the host package DB."""

import argparse
import hashlib
import json
import os
import pathlib
import shutil
import stat
import subprocess
import sys
import tempfile
import zipfile


class PackageError(Exception):
    pass


MAX_FILE_SIZE = 10 * 1024 * 1024
MAX_TOTAL_SIZE = 50 * 1024 * 1024


def validate_package_id(value):
    if (not isinstance(value, str) or not value or
            not value.replace("-", "").replace("_", "").isalnum()):
        raise PackageError(f"invalid package id: {value!r}")
    return value


def safe_relative_path(value):
    path = pathlib.PurePosixPath(value)
    if (not value or path.is_absolute() or
            any(part in ("", ".", "..") for part in path.parts) or
            "\\" in value or "\x00" in value):
        raise PackageError(f"unsafe package path: {value!r}")
    return path


def verify_signature(manifest_path, signature_path, public_key):
    for path in (signature_path, public_key):
        if not pathlib.Path(path).is_file():
            raise PackageError(f"required trust file not found: {path}")
    result = subprocess.run(
        ["openssl", "pkeyutl", "-verify", "-pubin", "-inkey",
         str(public_key), "-rawin", "-in", str(manifest_path),
         "-sigfile", str(signature_path)],
        stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=False,
        text=True,
    )
    if result.returncode != 0:
        raise PackageError("manifest signature verification failed")


def load_package(package_path, public_key, signature_path):
    package_path = pathlib.Path(package_path)
    if not package_path.is_file():
        raise PackageError(f"package/download not found: {package_path}")
    try:
        archive = zipfile.ZipFile(package_path)
    except (OSError, zipfile.BadZipFile) as exc:
        raise PackageError(f"invalid package archive: {exc}") from exc

    with archive:
        names = archive.namelist()
        if len(names) != len(set(names)):
            raise PackageError("duplicate archive entries are forbidden")
        if "manifest.json" not in names:
            raise PackageError("package is missing manifest.json")
        manifest_bytes = archive.read("manifest.json")
        with tempfile.NamedTemporaryFile(delete=False) as temp:
            temp.write(manifest_bytes)
            manifest_path = pathlib.Path(temp.name)
        try:
            verify_signature(manifest_path, signature_path, public_key)
        finally:
            manifest_path.unlink(missing_ok=True)

        try:
            manifest = json.loads(manifest_bytes.decode("utf-8"))
        except (UnicodeDecodeError, json.JSONDecodeError) as exc:
            raise PackageError("manifest is not valid UTF-8 JSON") from exc
        if not isinstance(manifest, dict):
            raise PackageError("manifest root must be an object")

        package_id = validate_package_id(manifest.get("id"))
        version = manifest.get("version")
        files = manifest.get("files")
        if (not isinstance(version, str) or not version or
                not version.replace(".", "").replace("-", "").isalnum()):
            raise PackageError("invalid package version")
        if not isinstance(files, dict) or not files:
            raise PackageError("manifest files must be a non-empty object")

        expected_names = {"manifest.json"}
        payload = {}
        total_size = 0
        for name, expected_hash in files.items():
            relative = safe_relative_path(name)
            if (not isinstance(expected_hash, str) or len(expected_hash) != 64
                    or any(c not in "0123456789abcdef" for c in expected_hash)):
                raise PackageError(f"invalid SHA-256 for {name}")
            normalized = relative.as_posix()
            if normalized in expected_names:
                raise PackageError("manifest cannot list itself as payload")
            expected_names.add(normalized)
            try:
                info = archive.getinfo(normalized)
            except KeyError as exc:
                raise PackageError(f"missing payload file: {normalized}") from exc
            mode = (info.external_attr >> 16) & 0xFFFF
            file_type = stat.S_IFMT(mode)
            if file_type not in (0, stat.S_IFREG):
                raise PackageError(f"non-regular payload entry: {normalized}")
            if info.file_size > MAX_FILE_SIZE:
                raise PackageError(f"payload file exceeds size limit: {normalized}")
            total_size += info.file_size
            if total_size > MAX_TOTAL_SIZE:
                raise PackageError("package payload exceeds total size limit")
            data = archive.read(normalized)
            if hashlib.sha256(data).hexdigest() != expected_hash:
                raise PackageError(f"SHA-256 mismatch: {normalized}")
            payload[normalized] = data

        if set(names) != expected_names:
            raise PackageError("archive contains files not listed in manifest")
        return package_id, version, payload


def validate_test_root(root):
    root = pathlib.Path(root).expanduser().resolve()
    temp_root = pathlib.Path(tempfile.gettempdir()).resolve()
    if root == temp_root or not root.is_relative_to(temp_root):
        raise PackageError(
            "package prototype is restricted to a dedicated directory under "
            f"{temp_root}; it must never target host system paths"
        )
    return root


def load_state(root, package_id):
    package_id = validate_package_id(package_id)
    state_file = root / "state" / f"{package_id}.json"
    if not state_file.exists():
        return {"current": None, "previous": None}
    try:
        state = json.loads(state_file.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        raise PackageError(f"invalid package state: {exc}") from exc
    if not isinstance(state, dict):
        raise PackageError("package state must be an object")
    return state


def write_state(root, package_id, state):
    package_id = validate_package_id(package_id)
    state_dir = root / "state"
    state_dir.mkdir(parents=True, exist_ok=True)
    fd, temp_name = tempfile.mkstemp(prefix=".state-", dir=state_dir)
    try:
        with os.fdopen(fd, "w", encoding="utf-8") as stream:
            json.dump(state, stream, sort_keys=True)
            stream.write("\n")
            stream.flush()
            os.fsync(stream.fileno())
        os.replace(temp_name, state_dir / f"{package_id}.json")
    finally:
        pathlib.Path(temp_name).unlink(missing_ok=True)


def install(args):
    root = validate_test_root(args.root)
    package_id, version, payload = load_package(
        args.package, args.public_key, args.signature)
    package_dir = root / "packages" / package_id
    destination = package_dir / version
    if destination.exists():
        raise PackageError(f"version already installed: {package_id} {version}")
    package_dir.mkdir(parents=True, exist_ok=True)
    staging = pathlib.Path(tempfile.mkdtemp(prefix=".staging-", dir=package_dir))
    published = False
    try:
        for name, data in payload.items():
            target = staging.joinpath(*safe_relative_path(name).parts)
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
        os.replace(staging, destination)
        published = True
        state = load_state(root, package_id)
        write_state(root, package_id, {
            "current": version,
            "previous": state.get("current"),
        })
    except Exception:
        shutil.rmtree(staging, ignore_errors=True)
        if published:
            shutil.rmtree(destination, ignore_errors=True)
        raise
    print(f"Installed {package_id} {version} in fixture root {root}")


def list_packages(args):
    root = validate_test_root(args.root)
    state_dir = root / "state"
    if not state_dir.exists():
        print("No packages installed.")
        return
    for state_file in sorted(state_dir.glob("*.json")):
        state = json.loads(state_file.read_text(encoding="utf-8"))
        print(f"{state_file.stem}: {state.get('current') or 'inactive'}")


def rollback(args):
    root = validate_test_root(args.root)
    state = load_state(root, args.package_id)
    previous = state.get("previous")
    if not previous or not (root / "packages" / args.package_id / previous).is_dir():
        raise PackageError("no previous installed version is available to roll back to")
    write_state(root, args.package_id, {
        "current": previous,
        "previous": state.get("current"),
    })
    print(f"Rolled back {args.package_id} to {previous}")


def remove(args):
    root = pathlib.Path(args.root).expanduser().resolve()
    state = load_state(root, args.package_id)
    if not state.get("current"):
        raise PackageError(f"package is not active: {args.package_id}")
    write_state(root, args.package_id, {
        "current": None,
        "previous": state.get("current"),
    })
    print(f"Deactivated {args.package_id}; cached files were retained")


def parser():
    result = argparse.ArgumentParser(description=__doc__)
    sub = result.add_subparsers(dest="command", required=True)
    install_cmd = sub.add_parser("install")
    install_cmd.add_argument("package")
    install_cmd.add_argument("--root", required=True)
    install_cmd.add_argument("--public-key", required=True)
    install_cmd.add_argument("--signature", required=True)
    install_cmd.set_defaults(func=install)
    item = sub.add_parser("list")
    item.add_argument("--root", required=True)
    item.set_defaults(func=list_packages)
    for command, func in (("rollback", rollback), ("remove", remove)):
        item = sub.add_parser(command)
        item.add_argument("package_id")
        item.add_argument("--root", required=True)
        item.set_defaults(func=func)
    return result


def main(argv=None):
    args = parser().parse_args(argv)
    try:
        args.func(args)
    except (PackageError, OSError, zipfile.BadZipFile) as exc:
        print(f"zos-pkg: error: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
