import hashlib
import json
import pathlib
import subprocess
import tempfile
import unittest
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
TOOL = ROOT / "tools/zos_pkg.py"


class PackagePrototypeTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = pathlib.Path(self.temp.name)
        self.install_root = self.root / "install-root"
        self.install_root.mkdir()
        self.private = self.root / "private.pem"
        self.public = self.root / "public.pem"
        subprocess.run(
            ["openssl", "genpkey", "-algorithm", "ED25519", "-out", str(self.private)],
            check=True, capture_output=True,
        )
        subprocess.run(
            ["openssl", "pkey", "-in", str(self.private), "-pubout", "-out", str(self.public)],
            check=True, capture_output=True,
        )
        self.payload = b"fixture payload\n"
        self.manifest = {
            "id": "demo",
            "version": "1.0.0",
            "files": {"bin/demo.txt": hashlib.sha256(self.payload).hexdigest()},
        }
        self.manifest_bytes = (json.dumps(self.manifest, separators=(",", ":")) + "\n").encode()
        self.package = self.root / "demo.zip"
        self.signature = self.root / "demo.sig"
        self.write_package()
        self.sign()

    def tearDown(self):
        self.temp.cleanup()

    def write_package(self, extra=None, payload=None):
        with zipfile.ZipFile(self.package, "w") as archive:
            archive.writestr("manifest.json", self.manifest_bytes)
            archive.writestr("bin/demo.txt", self.payload if payload is None else payload)
            if extra:
                for name, value in extra.items():
                    archive.writestr(name, value)

    def sign(self):
        subprocess.run(
            ["openssl", "pkeyutl", "-sign", "-inkey", str(self.private), "-rawin",
             "-in", str(self.root / "manifest.json"), "-out", str(self.signature)],
            check=False, capture_output=True,
        ) if False else None
        manifest_path = self.root / "manifest.json"
        manifest_path.write_bytes(self.manifest_bytes)
        subprocess.run(
            ["openssl", "pkeyutl", "-sign", "-inkey", str(self.private),
             "-rawin", "-in", str(manifest_path), "-out", str(self.signature)],
            check=True, capture_output=True,
        )

    def run_tool(self, *args):
        return subprocess.run(
            ["python3", str(TOOL), *args],
            text=True, capture_output=True, check=False,
        )

    def install(self, package=None, signature=None):
        return self.run_tool(
            "install", str(package or self.package), "--root", str(self.install_root),
            "--public-key", str(self.public), "--signature", str(signature or self.signature),
        )

    def test_valid_signed_fixture_installs(self):
        result = self.install()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(
            (self.install_root / "packages/demo/1.0.0/bin/demo.txt").read_bytes(),
            self.payload,
        )

    def test_system_install_root_is_refused(self):
        result = self.run_tool(
            "install", str(self.package), "--root", "/usr",
            "--public-key", str(self.public), "--signature", str(self.signature),
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("restricted to a dedicated directory", result.stderr)

    def test_package_id_path_traversal_is_refused(self):
        result = self.run_tool(
            "remove", "../outside", "--root", str(self.install_root)
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertFalse((self.root / "outside.json").exists())

    def test_missing_download_is_rejected(self):
        result = self.install(self.root / "missing.zip")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("not found", result.stderr)

    def test_invalid_signature_is_rejected(self):
        bad_signature = self.root / "bad.sig"
        bad_signature.write_bytes(b"not a valid signature")
        result = self.install(signature=bad_signature)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("signature verification failed", result.stderr)

    def test_hash_mismatch_does_not_publish_package(self):
        self.write_package(payload=b"tampered")
        result = self.install()
        self.assertNotEqual(result.returncode, 0)
        self.assertFalse((self.install_root / "packages/demo/1.0.0").exists())

    def test_oversized_payload_is_rejected(self):
        large_payload = b"x" * (10 * 1024 * 1024 + 1)
        self.manifest["files"] = {
            "bin/demo.txt": hashlib.sha256(large_payload).hexdigest()
        }
        self.manifest_bytes = (json.dumps(self.manifest, separators=(",", ":")) + "\\n").encode()
        self.write_package(payload=large_payload)
        self.sign()
        result = self.install()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("size limit", result.stderr)
        self.assertFalse((self.install_root / "packages/demo/1.0.0").exists())

    def test_path_traversal_is_rejected(self):
        self.manifest["files"] = {
            "../outside.txt": hashlib.sha256(self.payload).hexdigest()
        }
        self.manifest_bytes = (json.dumps(self.manifest, separators=(",", ":")) + "\n").encode()
        self.write_package(extra={"../outside.txt": self.payload})
        self.sign()
        result = self.install()
        self.assertNotEqual(result.returncode, 0)
        self.assertFalse((self.root / "outside.txt").exists())

    def test_interrupted_invalid_package_never_becomes_active(self):
        self.write_package(extra={"unlisted.txt": b"not allowed"})
        result = self.install()
        self.assertNotEqual(result.returncode, 0)
        state = self.install_root / "state/demo.json"
        self.assertFalse(state.exists())
        versions = self.install_root / "packages/demo"
        self.assertFalse(versions.exists() and any(versions.iterdir()))

    def test_remove_deactivates_and_keeps_rollback_data(self):
        self.assertEqual(self.install().returncode, 0)
        result = self.run_tool("remove", "demo", "--root", str(self.install_root))
        self.assertEqual(result.returncode, 0, result.stderr)
        state = json.loads((self.install_root / "state/demo.json").read_text())
        self.assertIsNone(state["current"])
        self.assertTrue((self.install_root / "packages/demo/1.0.0").is_dir())


if __name__ == "__main__":
    unittest.main()
