#!/usr/bin/env python3
"""Report host prerequisites for optional Wine and Waydroid experiments."""

import json
import os
import pathlib
import shutil
import subprocess


def probe_wine():
    executable = shutil.which("wine") or shutil.which("wine64")
    if not executable:
        return {"available": False, "reason": "wine executable not found"}
    try:
        result = subprocess.run(
            [executable, "--version"], capture_output=True, text=True,
            timeout=5, check=False,
        )
    except (OSError, subprocess.TimeoutExpired) as exc:
        return {"available": False, "reason": str(exc)}
    return {
        "available": result.returncode == 0,
        "executable": executable,
        "version": (result.stdout or result.stderr).strip(),
    }


def probe_waydroid():
    executable = shutil.which("waydroid")
    binder_paths = ["/dev/binder", "/dev/vndbinder", "/dev/hwbinder"]
    binder = [path for path in binder_paths if pathlib.Path(path).exists()]
    runtime_dir = os.environ.get("XDG_RUNTIME_DIR", "")
    wayland_display = os.environ.get("WAYLAND_DISPLAY", "")
    wayland_socket = (
        pathlib.Path(runtime_dir) / wayland_display
        if runtime_dir and wayland_display else None
    )
    wayland_ready = bool(wayland_socket and wayland_socket.exists())
    return {
        "available": bool(executable and binder and wayland_ready),
        "executable": executable,
        "binder_devices": binder,
        "wayland_session": wayland_ready,
        "reason": (
            "prerequisites detected; still requires isolated boot and APK test"
            if executable and binder and wayland_ready
            else "requires Waydroid, binder devices, and an active Wayland socket"
        ),
    }


def main():
    print(json.dumps({
        "wine": probe_wine(),
        "waydroid": probe_waydroid(),
        "note": "Prerequisite probe only; not a compatibility certification.",
    }, indent=2, sort_keys=True))


if __name__ == "__main__":
    main()
