#!/bin/bash
# Headless screenshot of the fork (Xvfb), FL layout applied.
# Usage: tools/ui/shot.sh OUT.png [PROJECT.mmp] [THEME_DIR]
# Run from the repo root after building (build/lmms).
set -u
OUT="$1"; PROJECT="${2:-}"; THEME="${3:-$PWD/data/themes/flstudio}"
export DISPLAY=:99 LMMS_THEME_PATH="$THEME"
pgrep -x Xvfb >/dev/null || { Xvfb :99 -screen 0 1600x1000x24 -nolisten tcp >/dev/null 2>&1 & sleep 2; }
pkill -x lmms; sleep 1
(./build/lmms $PROJECT > /tmp/lmms-shot.log 2>&1 &)
sleep 8
id=$(xdotool search --name "LMMS" | tail -1)
xdotool windowsize "$id" 1600 1000; sleep 1
xdotool mousemove 1300 50 click 1; sleep 0.5
xdotool key ctrl+shift+l; sleep 2       # FL layout
import -window root "$OUT"
echo "wrote $OUT"
