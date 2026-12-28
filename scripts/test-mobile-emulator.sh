#!/usr/bin/env bash
set -Eeuo pipefail

APK="${1:-mobile/android/app/build/outputs/apk/debug/app-debug.apk}"
PACKAGE="org.zos.mobile"
ACTIVITY="$PACKAGE/.MainActivity"

if [[ ! -s "$APK" ]]; then
  echo "Android debug APK not found: $APK" >&2
  exit 1
fi
command -v adb >/dev/null 2>&1 || { echo "adb is required." >&2; exit 1; }

adb wait-for-device
adb shell getprop sys.boot_completed | grep -q '^1$'
adb install -r "$APK"
adb shell am force-stop "$PACKAGE"
adb shell am start -W -n "$ACTIVITY"
sleep 4

if [[ -z "$(adb shell pidof "$PACKAGE" | tr -d '\r')" ]]; then
  echo "ZOS Mobile process did not remain running after launch." >&2
  adb logcat -d -t 500 | grep -iE 'FATAL EXCEPTION|UnsatisfiedLinkError' || true
  exit 1
fi

dump_ui() {
  adb shell uiautomator dump /sdcard/zos-ui.xml >/dev/null
  adb pull /sdcard/zos-ui.xml "$RUNNER_TEMP/zos-ui.xml" >/dev/null
}
dump_ui
grep -q 'ZOS Mobile' "$RUNNER_TEMP/zos-ui.xml"
grep -q 'Shared native core' "$RUNNER_TEMP/zos-ui.xml"
grep -q 'Refresh device report' "$RUNNER_TEMP/zos-ui.xml"

python3 - "$RUNNER_TEMP/zos-ui.xml" <<'PY'
import re
import sys
from xml.etree import ElementTree as ET

root = ET.parse(sys.argv[1]).getroot()
for node in root.iter("node"):
    if node.attrib.get("text") == "Refresh device report":
        bounds = node.attrib.get("bounds", "")
        match = re.fullmatch(r"\[(\d+),(\d+)\]\[(\d+),(\d+)\]", bounds)
        if not match:
            raise SystemExit("Refresh button has no valid screen bounds")
        left, top, right, bottom = map(int, match.groups())
        print(f"{(left + right) // 2} {(top + bottom) // 2}")
        break
else:
    raise SystemExit("Refresh button was not exposed in the accessibility tree")
PY
read -r x y < <(python3 - "$RUNNER_TEMP/zos-ui.xml" <<'PY'
import re
import sys
from xml.etree import ElementTree as ET
root = ET.parse(sys.argv[1]).getroot()
for node in root.iter("node"):
    if node.attrib.get("text") == "Refresh device report":
        a = list(map(int, re.findall(r"\d+", node.attrib["bounds"])))
        print((a[0]+a[2])//2, (a[1]+a[3])//2)
        break
PY
)
adb shell input tap "$x" "$y"
sleep 2
dump_ui
grep -q 'ZOS Mobile' "$RUNNER_TEMP/zos-ui.xml"
grep -q 'Shared native core' "$RUNNER_TEMP/zos-ui.xml"
echo "Android emulator smoke test passed: install, launch, native library screen, accessibility labels, and refresh tap."
