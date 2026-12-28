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
XORRISO_BIN="${XORRISO:-xorriso}"
for binary in "$QEMU_BIN" "$XORRISO_BIN"; do
  if ! command -v "$binary" >/dev/null 2>&1; then
    echo "Error: required command not found: $binary" >&2
    exit 1
  fi
done

LOG_DIR="$(mktemp -d)"
LOG_FILE="$LOG_DIR/serial.log"
KERNEL="$LOG_DIR/vmlinuz"
INITRD="$LOG_DIR/initrd.img"
cleanup() {
  rm -rf -- "$LOG_DIR"
}
trap cleanup EXIT

# Boot the kernel/initramfs extracted from the ISO directly. This avoids
# relying on a graphical boot menu in a headless CI runner while still
# attaching the complete ISO so live-boot must locate and mount its rootfs.
"$XORRISO_BIN" -osirrox on -indev "$ISO_PATH" \
  -extract /live/vmlinuz "$KERNEL" \
  -extract /live/initrd.img "$INITRD" >/dev/null 2>&1

if [[ ! -s "$KERNEL" || ! -s "$INITRD" ]]; then
  echo "Error: live kernel or initramfs was not found at /live in the ISO." >&2
  "$XORRISO_BIN" -indev "$ISO_PATH" -find / -type f -name vmlinuz -print 2>&1 || true
  exit 1
fi

set +e
timeout --signal=TERM 240s "$QEMU_BIN" \
  -machine accel=tcg \
  -m 3072 \
  -smp 2 \
  -kernel "$KERNEL" \
  -initrd "$INITRD" \
  -append "boot=live components quiet console=ttyS0,115200n8 earlycon=uart,io,0x3f8,115200 systemd.log_target=console systemd.log_level=info systemd.show_status=1" \
  -cdrom "$ISO_PATH" \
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

if ! grep -Eq 'Linux version|systemd\[1\]' "$LOG_FILE"; then
  echo "Error: systemd userspace startup marker was not found in serial output." >&2
  cat "$LOG_FILE" 2>/dev/null || true
  exit 1
fi

echo "QEMU boot smoke test passed. Guest systemd userspace startup was observed."
