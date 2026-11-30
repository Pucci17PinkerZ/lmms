# Changelog du fork "LMMS FL" (Pucci17PinkerZ/lmms, branche `flstudio`)

Versions du fork, indépendantes de la version LMMS (1.3.0-alpha).
Tags git : `fl-v<version>`.

## fl-v0.2.0 — 2026-11-30

**Thème modifiable**
- Palette centralisée : `data/themes/flstudio/palette.ini` (~25 couleurs nommées) +
  gabarits `*.in` + générateur `data/themes/build_theme.py` (`--check`, `--palette`).
- Palette alternative `palettes/midnight.ini`. Guide : `doc/fork/GUIDE-LOOK.md`.

**Interface façon FL Studio**
- Disposition FL au démarrage (Pattern Editor à gauche, playlist au centre, mixer en
  bas, hauteur réelle du mixer) ; `Ctrl+Shift+L` pour re-ranger.
- Touches F5 playlist, F6 pattern editor, F7 piano roll, F9 mixer.
- LCD 7 segments lisibles (marges, épaisseur, inclinaison, segments éteints discrets).
- Grille playlist anthracite, alternance une mesure sur deux (qproperty `barsPerShade`).
- Piano roll : grille anthracite, notes opaques avec contour, sélection rouge.
- Clips : patterns bleu-teal, mélodies vertes, automation violette.
- 62 gris bleutés hérités du thème default ramenés dans la palette.
- Curseurs du haut en SVG (suivent la palette).
- `LMMS_THEME_PATH` s'applique aussi aux icônes (tests headless fiables).

**Musique**
- `tools/music/` : générateur Python de projets `.mmp` + 2 démos (boom bap 90 BPM,
  trap 140 BPM). Rendu : `lmms render`.

## fl-v0.1.0 — 2026-08-15

- Thème `flstudio` : palette anthracite + vert FL, relief 1 px, LEDs/steps verts.
- Knobs (face + couronne + arc), faders (vu-mètre LED segmenté), onglets bevel.
- LCD vectoriel 7 segments.
