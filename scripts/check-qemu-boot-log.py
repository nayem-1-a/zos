#!/usr/bin/env python3
"""Validate that a captured serial log reached Linux userspace."""

from __future__ import annotations

import pathlib
import re
import sys

ANSI_ESCAPE = re.compile(r"\x1b\[[0-?]*[ -/]*[@-~]")
BOOT_MARKER = re.compile(
    r"Linux version|systemd\[1\]|Reached target.*sysinit\.target|^[\w.-]+ login:\s*$",
    re.IGNORECASE | re.MULTILINE,
)


def has_boot_marker(log_text: str) -> bool:
    """Return True when the serial output proves kernel/userspace startup."""
    normalized = ANSI_ESCAPE.sub("", log_text)
    return BOOT_MARKER.search(normalized) is not None


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print("Usage: check-qemu-boot-log.py <serial-log>", file=sys.stderr)
        return 2

    log_path = pathlib.Path(argv[1])
    try:
        log_text = log_path.read_text(encoding="utf-8", errors="replace")
    except OSError as error:
        print(f"Error: cannot read QEMU serial log: {error}", file=sys.stderr)
        return 1

    if not has_boot_marker(log_text):
        print(
            "Error: no Linux kernel or systemd userspace startup marker was found.",
            file=sys.stderr,
        )
        return 1

    print("QEMU boot smoke test passed. Guest Linux userspace startup was observed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
