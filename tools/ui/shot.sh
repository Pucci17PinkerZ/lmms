#!/bin/bash
# Headless screenshot of the fork (Xvfb), FL layout applied.
# Usage: tools/ui/shot.sh OUT.png [PROJECT.mmp] [THEME_DIR]
# Run from the repo root after building (build/lmms).
set -u
OUT="$1"; PROJECT="${2:-}"; THEME="${3:-$PWD/data/themes/flstudio}"
SCREEN="${LMMS_UI_DISPLAY:-99}"   # virtual screen number: pick another one if :99 is busy
export DISPLAY=":$SCREEN" LMMS_THEME_PATH="$THEME"
[ -e "/tmp/.X11-unix/X$SCREEN" ] || { Xvfb ":$SCREEN" -screen 0 1600x1000x24 -nolisten tcp >/dev/null 2>&1 & sleep 2; }
pkill -x lmms; sleep 1
# Fresh config + working dir for every shot: no recovery prompt, no first-run
# dialog, and the user's real LMMS data is never touched.
WORK=$(mktemp -d /tmp/lmms-shot.XXXXXX)
mkdir -p "$WORK/work"
cat > "$WORK/lmmsrc.xml" <<XML
<?xml version="1.0"?>
<!DOCTYPE lmms-config-file>
<lmms version="1.3.0" configversion="3">
  <app configured="1"/>
  <paths workingdir="$WORK/work/" theme="$THEME/" backgroundtheme=""/>
  <audioengine audiodev="Dummy (no sound output)" mididev="Dummy MIDI"/>
  <ui welcomedone="1"/>
</lmms>
XML
(./build/lmms -c "$WORK/lmmsrc.xml" $PROJECT > "$WORK/lmms.log" 2>&1 &)
sleep 8
id=$(xdotool search --name " - LMMS " | tail -1)
xdotool windowsize "$id" 1600 1000; sleep 1
xdotool mousemove 1300 50 click 1; sleep 0.5
xdotool key ctrl+shift+l; sleep 2       # FL layout
import -window root "$OUT"
echo "wrote $OUT"
