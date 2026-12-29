#!/usr/bin/env bash
set -Eeuo pipefail

if [[ $# -ne 1 ]]; then
  echo "Usage: bash scripts/test-live-image-qemu.sh <path-to-iso>" >&2
  exit 2
fi

ISO_PATH="$(realpath "$1")"
if [[ ! -s "$ISO_PATH" ]]; then
  echo "Error: ISO not found or empty: $ISO_PATH" >&2
  exit 1
fi

QEMU_BIN="${QEMU_SYSTEM_X86_64:-qemu-system-x86_64}"
if ! command -v "$QEMU_BIN" >/dev/null 2>&1; then
  echo "Error: qemu-system-x86_64 is required." >&2
  exit 1
fi

LOG_DIR="$(mktemp -d)"
LOG_FILE="$LOG_DIR/serial.log"
cleanup() {
  rm -rf -- "$LOG_DIR"
}
trap cleanup EXIT

set +e
timeout --signal=TERM 120s "$QEMU_BIN" \
  -machine accel=tcg \
  -m 2048 \
  -smp 2 \
  -cdrom "$ISO_PATH" \
  -boot d \
  -display none \
  -serial "file:$LOG_FILE" \
  -monitor none \
  -no-reboot \
  -no-shutdown
QEMU_STATUS=$?
set -e

if [[ "$QEMU_STATUS" -ne 124 && "$QEMU_STATUS" -ne 0 ]]; then
  echo "Error: QEMU exited unexpectedly with status $QEMU_STATUS" >&2
  cat "$LOG_FILE" 2>/dev/null || true
  exit "$QEMU_STATUS"
fi

if ! grep -aEq 'Linux version|systemd\\[1\\]|Reached target.*sysinit\\.target|debian login:' "$LOG_FILE"; then
  echo "Error: guest kernel/userspace startup marker was not found in serial output." >&2
  cat "$LOG_FILE" 2>/dev/null || true
  exit 1
fi

echo "QEMU boot smoke test passed. Guest kernel/userspace startup was observed."
