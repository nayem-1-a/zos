#!/usr/bin/env bash
set -Eeuo pipefail

for binary in xvfb-run dbus-run-session startxfce4 xfwm4 thunar xfce4-terminal xfce4-appfinder gtk-launch xdotool pgrep pkill; do
  command -v "$binary" >/dev/null 2>&1 || { echo "Missing desktop test dependency: $binary" >&2; exit 1; }
done

export XDG_DATA_DIRS="$PWD/config/includes.chroot/usr/share:/usr/local/share:/usr/share"
xvfb-run -a dbus-run-session -- bash -Eeuo pipefail -c '
  startxfce4 >/tmp/zos-xfce-session.log 2>&1 &
  session_pid=$!
  cleanup() {
    kill "$session_pid" 2>/dev/null || true
    pkill -x xfce4-appfinder 2>/dev/null || true
    pkill -x thunar 2>/dev/null || true
    pkill -x xfce4-terminal 2>/dev/null || true
    pkill -x xfce4-session 2>/dev/null || true
    pkill -x xfwm4 2>/dev/null || true
    pkill -x xfce4-panel 2>/dev/null || true
  }
  trap cleanup EXIT

  for attempt in $(seq 1 30); do
    if pgrep -x xfwm4 >/dev/null 2>&1; then break; fi
    sleep 1
  done
  pgrep -x xfwm4 >/dev/null || { cat /tmp/zos-xfce-session.log; echo "Xfce window manager did not start." >&2; exit 1; }

  launch_and_find() {
    local desktop_id="$1" process="$2" pid="" window_id=""
    local launch_log="/tmp/zos-launch-${desktop_id}.log"
    gtk-launch "$desktop_id" >"$launch_log" 2>&1 &
    local launcher_pid=$!
    for attempt in $(seq 1 20); do
      pid="$(pgrep -n -x "$process" || true)"
      if [[ -n "$pid" ]]; then
        window_id="$(xdotool search --onlyvisible --pid "$pid" 2>/dev/null | head -n1 || true)"
      fi
      if [[ -n "$window_id" ]]; then
        kill "$launcher_pid" 2>/dev/null || true
        wait "$launcher_pid" 2>/dev/null || true
        echo "$desktop_id opened window $window_id (pid $pid)" >&2
        printf "%s" "$window_id"
        return 0
      fi
      sleep 1
    done
    kill "$launcher_pid" 2>/dev/null || true
    wait "$launcher_pid" 2>/dev/null || true
    cat "$launch_log" /tmp/zos-xfce-session.log
    echo "Desktop entry $desktop_id did not create a visible window for $process." >&2
    return 1
  }

  files_id="$(launch_and_find zos-files thunar)"
  terminal_id="$(launch_and_find zos-terminal xfce4-terminal)"
  launcher_id="$(launch_and_find zos-app-launcher xfce4-appfinder)"

  xdotool windowmove "$files_id" 40 40
  xdotool windowsize "$files_id" 800 600
  xdotool windowminimize "$files_id"
  sleep 1
  if xdotool search --onlyvisible --pid "$(pgrep -n -x thunar)" 2>/dev/null | grep -qx "$files_id"; then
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
