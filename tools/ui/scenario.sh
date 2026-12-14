#!/bin/bash
# Replayable UI scenarios (Xvfb + xdotool), one screenshot per step.
# Usage: tools/ui/scenario.sh OUTDIR [scenario...]   (no scenario = all)
# Run from the repo root after building. Uses a fresh config each run.
set -u
OUT="${1:-/tmp/lmms-scenarios}"; shift || true
mkdir -p "$OUT"
THEME="$PWD/data/themes/flstudio"
DEMO="$PWD/tools/music/out/demo_boombap.mmp"
SCREEN="${LMMS_UI_DISPLAY:-99}"   # virtual screen number: pick another one if :99 is busy
export DISPLAY=":$SCREEN" LMMS_THEME_PATH="$THEME"
[ -e "/tmp/.X11-unix/X$SCREEN" ] || { Xvfb ":$SCREEN" -screen 0 1600x1000x24 -nolisten tcp >/dev/null 2>&1 & sleep 2; }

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
	# LMMS_UI_GDB=1: run LMMS under gdb (address randomization kept), a crash leaves
	# its backtrace in $WORK/lmms.log
	if [ -n "${LMMS_UI_GDB:-}" ]; then
		(gdb -batch -ex "set disable-randomization off" -ex run -ex bt \
			--args ./build/lmms -c "$WORK/lmmsrc.xml" ${1:-} > "$WORK/lmms.log" 2>&1 &)
		sleep 6
	elif [ -n "${LMMS_UI_PRELOAD:-}" ]; then
		# LMMS_UI_PRELOAD=lib.so: preloaded into LMMS only (e.g. a crash tracer)
		(LD_PRELOAD="$LMMS_UI_PRELOAD" ./build/lmms -c "$WORK/lmmsrc.xml" ${1:-} > "$WORK/lmms.log" 2>&1 &)
	else
		(./build/lmms -c "$WORK/lmmsrc.xml" ${1:-} > "$WORK/lmms.log" 2>&1 &)
	fi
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
	click 1192 180 3; click 1192 244 3; shot rack_selected
	click 1052 584; shot rack_selection_menu
	xdotool key Escape; sleep 0.3
	key F2; sleep 0.8
	DLG=$(xdotool search --name "Pattern name and color" | tail -1); xdotool windowfocus "$DLG"; sleep 0.3
	xdotool key ctrl+a; xdotool type --delay 40 "Drums A"; xdotool key F2 F2; sleep 0.5; shot rack_rename_dialog
	xdotool key Return; sleep 0.6; shot rack_renamed
}

scn_channel_groups() {  # Lot 2: group Kick + Hat as "Drums", filter with PgDn
	start "$DEMO"
	click 1192 180 3; click 1192 244 3
	click 1052 584; for i in 1 2 3 4 5 6 7 8 9; do xdotool key Down; done; xdotool key Return; sleep 0.8
	DLG=$(xdotool search --name "Group selected tracks" | tail -1); xdotool windowfocus "$DLG"; sleep 0.3
	xdotool key ctrl+a; xdotool type --delay 40 "Drums"; xdotool key Return; sleep 0.6; shot groups_set
	click 1200 450; xdotool key Next; sleep 0.6; shot groups_filtered
	xdotool key Next; sleep 0.6; shot groups_all_again
}

scn_project_browser() { # Lot 3: current project in the tree, mixer link
	start "$DEMO"
	shot project_tree
	click 1192 180 3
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

scn_fixes() {           # fl-v1.1 review: each fixed bug replayed
	start "$DEMO"
	# Fader: drag down, then Alt+click the knob and keep moving down -> back to default, stays there
	xdotool mousemove 369 884 mousedown 1 mousemove 369 910 mousemove 369 940 mouseup 1; sleep 0.5
	shot fix_fader_dragged
	xdotool mousemove 369 940 keydown alt mousedown 1 mousemove 369 965 mousemove 369 990 mouseup 1 keyup alt; sleep 0.5
	shot fix_fader_alt_reset
	# Mixer: select Snare, Alt+Right moves it after Hat
	click 369 760; key alt+Right; shot fix_mixer_alt_right
	# Move selected up at the top: Kick + Snare stay in order
	click 1192 182 3; click 1192 214 3
	click 1200 450; key alt+Up; shot fix_move_edge
	# Group filter: Kick + Hat in "Drums", filter, drag Hat above Kick
	xdotool key Escape; click 1200 450
	click 1192 182 3; click 1192 214 3   # clear selection
	click 1192 182 3; click 1192 246 3
	click 1052 584; for i in 1 2 3 4 5 6 7 8 9; do xdotool key Down; done; xdotool key Return; sleep 0.8
	DLG=$(xdotool search --name "Group selected tracks" | tail -1); xdotool windowfocus "$DLG"; sleep 0.3
	xdotool key ctrl+a; xdotool type --delay 40 "Drums"; xdotool key Return; sleep 0.6
	click 1200 450; xdotool key Next; sleep 0.6
	xdotool mousemove 869 214 mousedown 1 mousemove 869 200 mousemove 869 185 mousemove 869 172 mouseup 1; sleep 0.8
	shot fix_group_drag_filtered
	click 1200 450; xdotool key Next; sleep 0.6; shot fix_group_drag_all
	# F4 rename window open, then a new project: the window closes, no crash
	click 1200 450; key F4; sleep 0.6; shot fix_f4_open
	xdotool windowfocus "$WIN"; xdotool key ctrl+n; sleep 1.5
	shot fix_f4_prompt
	xdotool search --name "Project not saved" >/dev/null && { click 900 482; sleep 2; }   # Discard
	shot fix_f4_new_project
	pgrep -x lmms >/dev/null && echo "  ok: lmms still running" || echo "  FAIL: LMMS CRASHED (log: $WORK/lmms.log)"
	xdotool search --onlyvisible --name "Pattern name and color" >/dev/null \
		&& echo "  FAIL: rename window still open" || echo "  ok: rename window closed with its pattern"
}

scn_graph_editor() {    # fl-v1.1 lot 1: graph editor under the Kick (Ctrl+K), tabs, gestures
	start "$DEMO"
	click 985 182; key ctrl+k; sleep 0.5; shot graph_open
	# Kick steps 1, 8, 11 -> bar centers x 1216, 1387, 1460; bars y 201 (max) .. 307 (min)
	xdotool mousemove 1216 290 mousedown 1 mousemove 1300 270 mousemove 1387 250 mousemove 1460 225 mouseup 1; sleep 0.4
	shot graph_draw                                  # drag across: a rising line of velocities
	xdotool mousemove 1387 280 keydown alt click 1 keyup alt; sleep 0.4
	shot graph_alt_reset                             # step 8 back to 100 %
	xdotool mousemove 1460 225 keydown ctrl mousedown 1 mousemove 1460 245 mousemove 1460 265 mouseup 1 keyup ctrl; sleep 0.4
	shot graph_ctrl_scale                            # all bars follow the one held
	xdotool mousemove 1216 300 mousedown 3 mousemove 1300 260 mousemove 1460 210; sleep 0.4
	shot graph_ramp_preview
	xdotool mouseup 3; sleep 0.4; shot graph_ramp_done
	key ctrl+z; sleep 0.4; shot graph_ramp_undone                                   # one undo = the whole ramp
	click 1157 253; xdotool mousemove 1216 215 mousedown 1 mouseup 1; sleep 0.3   # Pan: step 1 to the right
	xdotool mousemove 1387 254 click --repeat 3 4; sleep 0.4                       # wheel: step 8 +3
	shot graph_pan
	click 1157 211; sleep 0.4; shot graph_note
	key ctrl+z; sleep 0.4; shot graph_undo                                          # undo the wheel step
	xdotool mousemove 1387 254; sleep 0.6; shot graph_hint
	click 985 182 3; sleep 0.6; shot graph_menu; xdotool key Escape; sleep 0.3
	click 985 327; sleep 0.6; shot graph_follow                                   # click Snare (below the editor): it moves there
	key ctrl+k; sleep 0.5; shot graph_closed
}

mixer_view() {          # mixer menu > layout view number $1 (1 Compact ... 8 Extra large Alt)
	click 1562 624; for i in $(seq "$1"); do xdotool key Down; done; xdotool key Return; sleep 0.8   # menu in the panel title bar
}
scn_mixer() {           # fl-v1.1 lot 2: mixer menu, the 8 layout views, effects list, moves
	start "$DEMO"
	shot mixer_compact
	click 1562 624; sleep 0.5; shot mixer_menu; xdotool key Escape; sleep 0.3
	mixer_view 2; shot mixer_compact_alt
	mixer_view 3; shot mixer_wide
	mixer_view 5; shot mixer_xwide
	mixer_view 7; shot mixer_xlarge
	click 407 938; sleep 1.5; shot mixer_add_dialog                          # Kick: "+" slot
	xdotool key Return; sleep 1.5                                             # modal selector: first effect
	shot mixer_fx_added
	xdotool mousemove 407 711 keydown shift click 5 keyup shift; sleep 0.6; shot mixer_shift_wheel   # Kick moves right
	mixer_view 8; shot mixer_xlarge_alt
	xdotool mousemove 407 945; sleep 0.6; shot mixer_fx_hint                      # hint bar on the effect
	# The view chosen in the menu comes back at the next start (user settings)
	start "$DEMO" 'mixerlayout="2,1"'; shot mixer_saved_view
}

scn_steps() {           # fl-v1.2: FL step gestures, copy / paste / rotate the steps of a channel
	start "$DEMO"
	shot steps_before
	# Kick row (y 182): step n (0-based) at x = 1218 + 24.4 n; steps 0, 7, 10 are lit
	click 1267 182                                                           # left: step 2 on
	click 1218 182 3                                                         # right: step 0 off
	xdotool mousemove 1511 182 mousedown 1 mousemove 1540 182 mousemove 1584 182 mouseup 1; sleep 0.4   # drag on: 12-15
	xdotool mousemove 1389 182 mousedown 3 mousemove 1430 182 mousemove 1462 182 mouseup 3; sleep 0.4   # right drag off: 7-10
	shot steps_paint
	click 985 182; xdotool key Escape; click 1200 450; key ctrl+c            # Kick is the current channel
	click 985 214; xdotool key Escape; click 1200 450; key ctrl+v            # paste on the Snare
	shot steps_paste
	key shift+ctrl+Right; shot steps_rotate
}

scn_selector() {        # fl-v1.2: FL channel selector LED, arrows, Ctrl+click preview, Shift+wheel move
	start "$DEMO"
	# Selector LEDs at x 1192, rows Kick 182, Snare 214, Hat 246, Open Hat 278
	click 1192 182 3                                                         # right: add Kick
	xdotool mousemove 1192 214 mousedown 3 mousemove 1192 240 mousemove 1192 278 mouseup 3; sleep 0.4   # right drag
	shot sel_rightdrag
	click 1192 246; shot sel_left                                            # left: Hat alone
	xdotool mousemove 1192 182 click --repeat 2 --delay 80 1; sleep 0.5; shot sel_all   # double: all
	click 1192 246; key Down; shot sel_down                                  # Hat -> Open Hat
	key shift+Up; shot sel_shift_up                                          # + Hat
	xdotool mousemove 985 246 keydown shift click 4 keyup shift; sleep 0.5; shot sel_wheel   # move Hat + Open Hat up
	xdotool mousemove 985 182 keydown ctrl mousedown 1; sleep 0.4; xdotool mouseup 1 keyup ctrl; sleep 0.5
	shot sel_preview                                                         # Ctrl+click: no window opens
	key ctrl+t; click 1200 450; key 1; shot sel_mute                         # typing off: 1 mutes channel 1
}

scn_mute() {            # fl-v1.2: FL mute LED gestures (Ctrl+click solo, right-click menu, Alt+click group)
	start "$DEMO"
	# Pattern editor mute buttons at x 909; rows Kick 182, Snare 214, Hat 246, Open Hat 278
	xdotool mousemove 909 214 keydown ctrl click 1 keyup ctrl; sleep 0.5; shot mute_ctrl_solo   # Snare solo
	xdotool mousemove 909 214 keydown ctrl click 1 keyup ctrl; sleep 0.5; shot mute_unsolo         # unsolo
	click 909 182 3; sleep 0.5; shot mute_menu; xdotool key Escape; sleep 0.3
	click 1192 182 3; click 1192 246 3                                                   # Kick + Hat
	click 1052 584; for i in 1 2 3 4 5 6 7 8 9; do xdotool key Down; done; xdotool key Return; sleep 0.8
	DLG=$(xdotool search --name "Group selected tracks" | tail -1); xdotool windowfocus "$DLG"; sleep 0.3
	xdotool key ctrl+a; xdotool type --delay 40 "Drums"; xdotool key Return; sleep 0.6
	xdotool mousemove 909 182 keydown alt click 1 keyup alt; sleep 0.5; shot mute_alt_group     # Kick + Hat muted
}

scn_rackmenu() {        # fl-v1.2: FL Channel Rack menu (top left), sort by name, Ctrl+L free mixer track
	start "$DEMO"
	click 882 127; sleep 0.6; shot rack_menu
	xdotool key Down Down Down Right Down Return; sleep 0.8   # Sort by > Name (greyed entries are skipped)
	shot rack_sorted
	click 1192 246; click 1200 450; key ctrl+l; sleep 0.8; shot rack_ctrl_l                    # 3rd channel -> free mixer track
}

scn_chanmenu() {        # fl-v1.2: FL channel button menu (insert, replace, cut/copy/paste, advanced fill)
	start "$DEMO"
	click 985 182 3; sleep 0.6; shot chan_menu; xdotool key Escape; sleep 0.3
	click 985 182 3; for i in $(seq 13); do xdotool key Down; done; xdotool key Return; sleep 1.5   # Advanced fill...
	shot chan_fill_dialog
	click 954 384; xdotool key Down Down Return; sleep 0.5                    # Sequence: Euclidean
	xdotool mousemove 952 448 click --repeat 3 1; xdotool type "5"; xdotool key Tab; sleep 0.6   # 5 steps
	shot chan_fill_euclid
	click 888 574; sleep 0.6; shot chan_fill_done                             # OK
}

scn_patterns() {        # fl-v1.2: FL Patterns menu (menu bar)
	start "$DEMO"
	click 160 10; sleep 0.6; shot patterns_menu; xdotool key Escape
}

ALL="gestures tools_playlist tools_pianoroll channel_rack channel_groups project_browser comfort audit fixes graph_editor mixer steps selector mute rackmenu chanmenu patterns"
for s in ${@:-$ALL}; do echo "scenario $s"; "scn_$s"; done
pkill -x lmms
