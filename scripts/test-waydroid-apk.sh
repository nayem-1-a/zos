#!/usr/bin/env bash
set -Eeuo pipefail
if [[ $# -ne 1 ]]; then
  echo "Usage: bash scripts/test-waydroid-apk.sh <zos-mobile-preview.apk>" >&2
  exit 2
fi
APK="$(realpath "$1")"
if [[ ! -s "$APK" ]]; then
  echo "Error: APK not found or empty: $APK" >&2
  exit 1
fi
if ! command -v waydroid >/dev/null 2>&1; then
  echo "Error: Waydroid is not installed on this test host." >&2
  exit 1
fi
if [[ -z "${WAYLAND_DISPLAY:-}" || -z "${XDG_RUNTIME_DIR:-}" ||
      ! -S "$XDG_RUNTIME_DIR/$WAYLAND_DISPLAY" ]]; then
  echo "Error: an active Wayland user session is required." >&2
  exit 1
fi
binder_found=0
for device in /dev/binder /dev/vndbinder /dev/hwbinder; do
  if [[ -e "$device" ]]; then binder_found=1; break; fi
done
if [[ "$binder_found" -ne 1 ]]; then
  echo "Error: no binder device found; this host is not ready for Waydroid." >&2
  exit 1
fi
STATUS="$(waydroid status 2>&1)" || {
  echo "$STATUS" >&2
  echo "Error: Waydroid status check failed." >&2
  exit 1
}
if ! grep -q "Session: RUNNING" <<<"$STATUS" ||
   ! grep -q "Container: RUNNING" <<<"$STATUS"; then
  echo "$STATUS" >&2
  echo "Error: both Waydroid session and container must be RUNNING." >&2
  echo "Start and verify the Waydroid session using your host's documented procedure, then retry." >&2
  exit 1
fi
echo "Installing the ZOS mobile preview APK into the existing Waydroid test session."
waydroid app install "$APK"
echo "Launching org.zos.mobile."
waydroid app launch org.zos.mobile
echo "If the ZOS Mobile Preview screen appears, record the host kernel, Waydroid image, and APK version for the compatibility matrix."
