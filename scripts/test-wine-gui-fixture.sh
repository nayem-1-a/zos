#!/usr/bin/env bash
set -Eeuo pipefail

if [[ $# -ne 1 || ! -s "$1" ]]; then
  echo "Usage: bash scripts/test-wine-gui-fixture.sh <windows-gui-fixture.exe>" >&2
  exit 2
fi
command -v wine >/dev/null 2>&1 || { echo "Wine is required." >&2; exit 1; }
command -v xdotool >/dev/null 2>&1 || { echo "xdotool is required." >&2; exit 1; }
command -v openbox >/dev/null 2>&1 || { echo "openbox is required." >&2; exit 1; }

openbox --sm-disable >/tmp/zos-openbox.log 2>&1 &
wm_pid=$!
for attempt in $(seq 1 10); do
  if kill -0 "$wm_pid" 2>/dev/null; then break; fi
  sleep 1
done

WINEDEBUG=-all wine "$1" >/tmp/zos-wine-gui.log 2>&1 &
wine_pid=$!
cleanup() {
  kill "$wine_pid" 2>/dev/null || true
  kill "$wm_pid" 2>/dev/null || true
}
trap cleanup EXIT

window_id=""
for attempt in $(seq 1 30); do
  window_id="$(xdotool search --onlyvisible --name '^ZOS Wine GUI Fixture$' 2>/dev/null | head -n1 || true)"
  if [[ -n "$window_id" ]]; then break; fi
  if ! kill -0 "$wine_pid" 2>/dev/null; then
    cat /tmp/zos-wine-gui.log >&2
    echo "Wine GUI fixture exited before creating its window." >&2
    exit 1
  fi
  sleep 1
done

if [[ -z "$window_id" ]]; then
  cat /tmp/zos-wine-gui.log >&2
  echo "Wine did not create the expected Win32 window." >&2
  exit 1
fi

xdotool windowactivate "$window_id"
xdotool key --window "$window_id" alt+F4
for attempt in $(seq 1 15); do
  if ! xdotool search --onlyvisible --name '^ZOS Wine GUI Fixture
    echo "Wine GUI fixture passed: Win32 window created and closed cleanly."
    exit 0
  fi
  sleep 1
done

echo "Wine GUI fixture window remained visible after Alt+F4." >&2
exit 1
 >/dev/null 2>&1; then
    echo "Wine GUI fixture passed: Win32 window created and closed cleanly."
    exit 0
  fi
  sleep 1
done

echo "Wine GUI fixture window remained visible after Alt+F4." >&2
exit 1
