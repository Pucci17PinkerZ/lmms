#!/bin/bash
# Replayable UI scenarios (Xvfb + xdotool), one screenshot per step.
# Usage: tools/ui/scenario.sh OUTDIR [scenario...]   (no scenario = all)
# Run from the repo root after building. Uses a fresh config each run.
set -u
OUT="${1:-/tmp/lmms-scenarios}"; shift || true
mkdir -p "$OUT"
THEME="$PWD/data/themes/flstudio"
DEMO="$PWD/tools/music/out/demo_boombap.mmp"
export DISPLAY=:99 LMMS_THEME_PATH="$THEME"
pgrep -x Xvfb >/dev/null || { Xvfb :99 -screen 0 1600x1000x24 -nolisten tcp >/dev/null 2>&1 & sleep 2; }

# start [project] [extra <ui .../> attributes]: fresh LMMS, main window focused
start() {
	pkill -x lmms; sleep 1
	WORK=$(mktemp -d /tmp/lmms-scn.XXXXXX); mkdir -p "$WORK/work"
	cat > "$WORK/lmmsrc.xml" <<XML
<?xml version="1.0"?>
<!DOCTYPE lmms-config-file>
<lmms version="1.3.0" configversion="3">
  <app configured="1"/>
  <paths workingdir="$WORK/work/" theme="$THEME/" backgroundtheme=""/>
  <audioengine audiodev="Dummy (no sound output)" mididev="Dummy MIDI"/>
  <ui welcomedone="1" ${2:-}/>
</lmms>
XML
	(./build/lmms -c "$WORK/lmmsrc.xml" ${1:-} > "$WORK/lmms.log" 2>&1 &)
	sleep 8
	WIN=$(xdotool search --name " - LMMS " | tail -1)
	xdotool windowsize "$WIN" 1600 1000; sleep 1; xdotool windowfocus "$WIN"; sleep 0.5
}
key() { xdotool windowfocus "$WIN"; xdotool key "$@"; sleep 0.6; }
click() { xdotool mousemove "$1" "$2" click "${3:-1}"; sleep 0.6; }
shot() { import -window root "$OUT/$1.png"; echo "  shot $1"; }

# --- scenarios ---------------------------------------------------------------
scn_gestures() {        # Lot 1: hint bar gestures, Alt+click reset on a mixer fader knob area
	start "$DEMO"
	xdotool mousemove 366 905; sleep 1; shot gestures_hover   # Kick fader in the mixer
	xdotool mousedown 1 mousemove 366 860 mouseup 1; sleep 0.5; shot gestures_moved
	xdotool keydown alt click 1 keyup alt; sleep 0.6; shot gestures_alt_reset
}
scn_tools_playlist() {  # Lot 1: Ctrl+T then letters in the playlist
	start "$DEMO"
	key ctrl+t; shot tools_typing_off
	click 700 400; key d; shot tools_delete_mode
	click 700 222; shot tools_clip_deleted
	key t; click 700 190; shot tools_clip_muted
	key b; xdotool mousemove 700 254 mousedown 1 mousemove 900 254 mousemove 1060 254 mouseup 1; sleep 0.6; shot tools_painted
}
scn_tools_pianoroll() { # Lot 1: paint notes in the piano roll
	start "$DEMO"
	xdotool mousemove 640 222; sleep 0.3; xdotool click --repeat 2 --delay 120 1; sleep 1.2
	key ctrl+t; click 1300 400; key b
	xdotool mousemove 1000 420 mousedown 1 mousemove 1200 420 mousemove 1400 420 mouseup 1; sleep 0.6
	shot pianoroll_painted
}

scn_channel_rack() {    # Lot 2: select tracks, group them, filter, F2 rename pattern
	start "$DEMO"
	xdotool keydown ctrl; click 985 180; click 985 244; xdotool keyup ctrl; shot rack_selected
	click 1052 584; shot rack_selection_menu
	xdotool key Escape; sleep 0.3
	key F2; sleep 0.8
	DLG=$(xdotool search --name "Pattern name and color" | tail -1); xdotool windowfocus "$DLG"; sleep 0.3
	xdotool key ctrl+a; xdotool type --delay 40 "Drums A"; xdotool key F2 F2; sleep 0.5; shot rack_rename_dialog
	xdotool key Return; sleep 0.6; shot rack_renamed
}

scn_channel_groups() {  # Lot 2: group Kick + Hat as "Drums", filter with PgDn
	start "$DEMO"
	xdotool keydown ctrl; click 985 180; click 985 244; xdotool keyup ctrl
	click 1052 584; for i in 1 2 3 4 5 6 7 8 9; do xdotool key Down; done; xdotool key Return; sleep 0.8
	DLG=$(xdotool search --name "Group selected tracks" | tail -1); xdotool windowfocus "$DLG"; sleep 0.3
	xdotool key ctrl+a; xdotool type --delay 40 "Drums"; xdotool key Return; sleep 0.6; shot groups_set
	click 1200 450; xdotool key Next; sleep 0.6; shot groups_filtered
	xdotool key Next; sleep 0.6; shot groups_all_again
}

scn_project_browser() { # Lot 3: current project in the tree, mixer link
	start "$DEMO"
	shot project_tree
	xdotool keydown ctrl; click 985 180; xdotool keyup ctrl
	click 1052 584; for i in 1 2 3 4 5 6 7 8; do xdotool key Down; done; xdotool key Return; sleep 1
	shot mixer_linked
}

scn_comfort() {         # Lot 4: theme adjust + high visibility + F8 picker
	start "$DEMO" 'themeadjust="40,20,0,10" highvis="1"'
	xdotool mousemove 1052 584; sleep 0.6; shot comfort_theme_highvis
	key F8; sleep 0.6; shot comfort_plugin_picker
	xdotool key Escape
}

scn_audit() {           # Audit FL manual: drag-delete, context tool menu, Ctrl+F, F12
	start "$DEMO"
	key ctrl+t; click 700 400; key d
	xdotool mousemove 700 190 mousedown 1 mousemove 700 205 mousemove 700 222 mouseup 1; sleep 0.6; shot audit_drag_delete
	xdotool mousemove 800 400 mousedown 2 mousedown 3; sleep 0.8; shot audit_context_menu
	xdotool mouseup 3 mouseup 2; xdotool key Escape; sleep 0.3
	key ctrl+f; xdotool type --delay 40 "kick"; sleep 1; shot audit_search
	key F12; shot audit_f12
}

ALL="gestures tools_playlist tools_pianoroll channel_rack channel_groups project_browser comfort audit"
for s in ${@:-$ALL}; do echo "scenario $s"; "scn_$s"; done
pkill -x lmms
