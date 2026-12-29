#!/usr/bin/env bash
set -Eeuo pipefail

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_ROOT="${ZOS_BUILD_DIR:-"$ROOT_DIR/out/live-image"}"
WORK_DIR="$BUILD_ROOT/work"
ARTIFACT_DIR="$BUILD_ROOT/artifacts"
ISO_NAME="zos-trixie-amd64.iso"

if ! command -v lb >/dev/null 2>&1; then
  echo "Error: live-build (lb) is required. Install live-build first." >&2
  exit 1
fi

if [[ "$BUILD_ROOT" == "/" || "$BUILD_ROOT" == "$ROOT_DIR" ]]; then
  echo "Error: unsafe build directory: $BUILD_ROOT" >&2
  exit 1
fi

if [[ "$(dpkg --print-architecture 2>/dev/null || true)" != "amd64" ]]; then
  echo "Error: build this image from an amd64 Debian/Ubuntu host." >&2
  exit 1
fi

run_lb() {
  if [[ "$(id -u)" -eq 0 ]]; then
    lb "$@"
  else
    sudo lb "$@"
  fi
}

rm -rf -- "$WORK_DIR"
mkdir -p "$WORK_DIR" "$ARTIFACT_DIR"
cp -a "$ROOT_DIR/config/." "$WORK_DIR/config/"

cd "$WORK_DIR"

# Debian live-build defaults to casper on some Ubuntu build hosts. Select Debian\x27s live-boot stack explicitly.
export LB_LIVE_PACKAGES="live-boot live-config"

# Force Debian live-build defaults even when the build host is Ubuntu.
# Ignore host-wide live-build settings so they cannot silently change the image.
run_lb config \
  --mode debian \
  --ignore-system-defaults \
  --distribution trixie \
  --architectures amd64 \
  --mirror-bootstrap https://deb.debian.org/debian/ \
  --mirror-chroot https://deb.debian.org/debian/ \
  --mirror-chroot-security https://security.debian.org/debian-security/ \
  --mirror-binary https://deb.debian.org/debian/ \
  --mirror-binary-security https://security.debian.org/debian-security/ \
  --binary-images iso-hybrid \
  --bootloaders "syslinux grub-efi" \
  --debian-installer false \
  --linux-packages linux-image \
  --linux-flavours amd64 \
  --initramfs live-boot \
  --initsystem systemd \
  --archive-areas main \
  --security false \
  --apt-recommends true \
  --bootappend-live "boot=live components quiet console=ttyS0,115200n8" \
  --iso-application "ZOS Live" \
  --iso-publisher "ZOS Project" \
  --iso-volume "ZOS_LIVE"

# Debian 13 (trixie) uses the "trixie-security" suite. The live-build
# version on some CI images still generates the obsolete "trixie/updates"
# security suite, so disable that generated entry and add the current suite
# explicitly for both image construction and the resulting live system.
mkdir -p config/archives
printf '%s\n' 'deb https://security.debian.org/debian-security trixie-security main' \
  | sudo tee config/archives/zos-security.list.chroot >/dev/null
printf '%s\n' 'deb https://security.debian.org/debian-security trixie-security main' \
  | sudo tee config/archives/zos-security.list.binary >/dev/null

run_lb build

ISO_PATH="$WORK_DIR/live-image-amd64.hybrid.iso"
if [[ ! -s "$ISO_PATH" ]]; then
  echo "Error: live-build did not produce the expected ISO: $ISO_PATH" >&2
  find "$WORK_DIR" -maxdepth 2 -type f -name '*.iso' -print >&2 || true
  exit 1
fi

cp -- "$ISO_PATH" "$ARTIFACT_DIR/$ISO_NAME"
(
  cd "$ARTIFACT_DIR"
  sha256sum "$ISO_NAME" > "$ISO_NAME.sha256"
)

echo "Build complete:"
echo "  ISO: $ARTIFACT_DIR/$ISO_NAME"
echo "  SHA256: $ARTIFACT_DIR/$ISO_NAME.sha256"
