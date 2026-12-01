---
name: fl-ui-pass
description: Improve or review the look of this LMMS fork (theme flstudio, QSS + QPainter widgets) with the fork's UI method - audit, direction, ordered passes, lint gate, headless screenshots. Use for any visual change to data/themes/flstudio or src/gui/widgets.
---

# FL UI pass (LMMS fork)

Read `doc/fork/UI-METHOD.md` first (direction, passes, checklist), and
`doc/fork/FL-REFERENCE.md` (FL manual rules R1-R13 + per-feature checklist): it is
the design reference of the fork. Local text copy of the FL manual: `~/fl-manual/txt/`. Method adapted
from heydamir/unslop (CC BY 4.0) for a native Qt DAW.

## Rules

- Colors live in `data/themes/flstudio/palette.ini`. Rules in `style.css.in` use
  `{{name}}` / `rgba({{name:rgb}}, a)`. Never edit generated files (`style.css`,
  `*.svg` that have a `.svg.in`).
- New color needed? Add a named token to `palette.ini` AND to every
  `palettes/*.ini` (the build refuses a palette with missing colors).
- Audio engine untouched (`src/core` audio/DSP). Visual code only: `data/themes/`,
  `src/gui/`.
- C++ widget changes must keep LMMS default behavior when the property is not set
  (theme `default` must look the same).
- Never delete files: move them.

## Loop (max 3 render rounds per pass)

1. Audit: `python3 data/themes/lint_theme.py data/themes/flstudio --verbose` +
   screenshot `tools/ui/shot.sh /tmp/a.png tools/music/out/demo_boombap.mmp`.
   List each problem in one line with where it is.
2. Re-read the direction (UI-METHOD.md §1). Decide: heavy change / polish / say
   it is fine.
3. Apply passes in order: spacing, color, icons, text, type, layout, details, motion,
   accessibility (never color alone; check the lint `cvd` lines).
4. Gate: `build_theme.py ... && build_theme.py ... --check && lint_theme.py ...`
   (0 FAIL), `cmake --build build -j12`, screenshots (new project, demo project,
   piano roll, mixer, menu, `--palette palettes/midnight.ini`).
5. Template check, then report what changed and what is left.

## Research rounds

Round 1: design skills (unslop...). Round 2: HCI studies, accessibility, FL manual.
Next rounds: vary the source type again (user tests, performance, other DAWs' docs).

## Testing notes

- Headless: Xvfb `:99`, `LMMS_THEME_PATH` selects the theme (CSS and icons).
- A loaded project keeps its saved layout; `tools/ui/shot.sh` presses Ctrl+Shift+L.
- Pixel compare: `compare -metric AE a.png b.png diff.png`.
