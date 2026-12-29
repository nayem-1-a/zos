#!/usr/bin/env bash
set -Eeuo pipefail

if [[ $# -ne 1 ]]; then
  echo "Usage: bash scripts/test-live-image-firmware-qemu.sh <path-to-iso>" >&2
  exit 2
fi

ISO_PATH="$(realpath "$1")"
if [[ ! -s "$ISO_PATH" ]]; then
  echo "Error: ISO not found or empty: $ISO_PATH" >&2
  exit 1
fi

QEMU_BIN="${QEMU_SYSTEM_X86_64:-qemu-system-x86_64}"
BOOT_TIMEOUT="${QEMU_BOOT_TIMEOUT:-240}"
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
for binary in "$QEMU_BIN" python3 timeout cp; do
  if ! command -v "$binary" >/dev/null 2>&1; then
    echo "Error: required command not found: $binary" >&2
    exit 1
  fi
done

if ! [[ "$BOOT_TIMEOUT" =~ ^[1-9][0-9]*$ ]]; then
  echo "Error: QEMU_BOOT_TIMEOUT must be a positive integer." >&2
  exit 2
fi

find_ovmf_file() {
  local variable_name="$1"
  shift
  local candidate
  local configured="${!variable_name:-}"

  if [[ -n "$configured" ]]; then
    if [[ -s "$configured" ]]; then
      printf '%s\n' "$configured"
      return 0
    fi
    echo "Error: $variable_name points to a missing file: $configured" >&2
    return 1
  fi

  for candidate in "$@"; do
    if [[ -s "$candidate" ]]; then
      printf '%s\n' "$candidate"
      return 0
    fi
  done

  echo "Error: could not locate OVMF firmware file for $variable_name. Install the ovmf package or set $variable_name." >&2
  return 1
}

LOG_DIR="$(mktemp -d)"
cleanup() {
  rm -rf -- "$LOG_DIR"
}
trap cleanup EXIT

run_boot_test() {
  local firmware="$1"
  local log_file="$LOG_DIR/$firmware-serial.log"
  local qemu_status=0
  local -a qemu_args

  qemu_args=(
    -m 3072
    -smp 2
    -boot order=d
    -cdrom "$ISO_PATH"
    -display none
    -serial "file:$log_file"
    -monitor none
    -no-reboot
    -no-shutdown
  )

  if [[ "$firmware" == "bios" ]]; then
    # QEMU's default PC firmware is SeaBIOS. Booting the ISO as a CD-ROM
    # exercises the ISO boot catalog and BIOS bootloader, not a direct kernel.
    qemu_args=( -machine pc,accel=tcg "${qemu_args[@]}" )
  else
    local ovmf_code ovmf_vars vars_copy
    ovmf_code="$(find_ovmf_file OVMF_CODE \
      /usr/share/OVMF/OVMF_CODE_4M.fd \
      /usr/share/OVMF/OVMF_CODE.fd \
      /usr/share/edk2/ovmf/OVMF_CODE.fd)"
    ovmf_vars="$(find_ovmf_file OVMF_VARS \
      /usr/share/OVMF/OVMF_VARS_4M.fd \
      /usr/share/OVMF/OVMF_VARS.fd \
      /usr/share/edk2/ovmf/OVMF_VARS.fd)"
    vars_copy="$LOG_DIR/OVMF_VARS.fd"
    cp -- "$ovmf_vars" "$vars_copy"
    qemu_args=(
      -machine q35,accel=tcg
      -drive "if=pflash,format=raw,readonly=on,file=$ovmf_code"
      -drive "if=pflash,format=raw,file=$vars_copy"
      "${qemu_args[@]}"
    )
  fi

  echo "Starting full ISO boot test with $firmware firmware..."
  set +e
  timeout --signal=TERM "${BOOT_TIMEOUT}s" "$QEMU_BIN" "${qemu_args[@]}"
  qemu_status=$?
  set -e

  # A timeout is expected: QEMU is intentionally left running after the
  # guest reaches userspace. Any other non-zero exit is an emulator failure.
  if [[ "$qemu_status" -ne 124 && "$qemu_status" -ne 0 ]]; then
    echo "Error: QEMU $firmware boot exited with status $qemu_status" >&2
    cat "$log_file" 2>/dev/null || true
    return "$qemu_status"
  fi

  if ! python3 "$SCRIPT_DIR/check-qemu-boot-log.py" "$log_file"; then
    echo "Error: $firmware firmware did not reach the Linux userspace boot marker." >&2
    cat "$log_file" 2>/dev/null || true
    return 1
  fi

  echo "$firmware ISO boot test passed."
}

run_boot_test bios
run_boot_test uefi
echo "Full ISO firmware boot tests passed (SeaBIOS and UEFI/OVMF)."
