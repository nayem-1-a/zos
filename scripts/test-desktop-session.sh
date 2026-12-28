#!/usr/bin/env bash
set -Eeuo pipefail

if ! command -v xvfb-run >/dev/null 2>&1 || ! command -v dbus-run-session >/dev/null 2>&1; then
  echo "Xvfb and dbus-run-session are required." >&2
  exit 1
fi
for app in startxfce4 xfwm4 thunar xfce4-terminal xfce4-appfinder gtk-launch xdotool; do
  command -v "$app" >/dev/null 2>&1 || { echo "Missing desktop test dependency: $app" >&2; exit 1; }
done

xvfb-run -a dbus-run-session -- bash -Eeuo pipefail -c '
  startxfce4 >/tmp/zos-xfce-session.log 2>&1 &
  session_pid=$!
  cleanup() {
    kill "$session_pid" 2>/dev/null || true
    pkill -x xfce4-appfinder 2>/dev/null || true
    pkill -x thunar 2>/dev/null || true
    pkill -x xfce4-terminal 2>/dev/null || true
  }
  trap cleanup EXIT

  for attempt in $(seq 1 30); do
    if pgrep -x xfwm4 >/dev/null 2>&1; then break; fi
    sleep 1
  done
  pgrep -x xfwm4 >/dev/null || { cat /tmp/zos-xfce-session.log; echo "Xfce window manager did not start." >&2; exit 1; }

  launch_and_find() {
    local desktop_id="$1" class="$2" window_id=""
    gtk-launch "$desktop_id"
    for attempt in $(seq 1 20); do
      window_id="$(xdotool search --onlyvisible --class "$class" 2>/dev/null | head -n1 || true)"
      if [[ -n "$window_id" ]]; then
        echo "$desktop_id opened window $window_id"
        printf "%s" "$window_id"
        return 0
      fi
      sleep 1
    done
    cat /tmp/zos-xfce-session.log
    echo "Desktop entry $desktop_id did not create a visible $class window." >&2
    return 1
  }

  files_id="$(launch_and_find zos-files Thunar)"
  terminal_id="$(launch_and_find zos-terminal Xfce4-terminal)"
  launcher_id="$(launch_and_find zos-app-launcher Xfce4-appfinder)"

  xdotool windowmove "$files_id" 40 40
  xdotool windowsize "$files_id" 800 600
  xdotool windowminimize "$files_id"
  sleep 1
  if xdotool getwindowgeometry "$files_id" >/dev/null 2>&1 && xdotool search --onlyvisible --class Thunar | grep -qx "$files_id"; then
    echo "Thunar minimize state was not applied." >&2
    exit 1
  fi
  xdotool windowmap "$files_id"
  xdotool windowactivate "$files_id"
  xdotool windowclose "$files_id"
  xdotool windowclose "$terminal_id"
  xdotool windowclose "$launcher_id"
  echo "Xfce session smoke test passed: launcher, file manager, terminal, move/resize, minimize/restore, and close."
'
