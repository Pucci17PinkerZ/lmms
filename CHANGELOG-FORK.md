# Changelog du fork "LMMS FL" (Pucci17PinkerZ/lmms, branche `flstudio`)

Versions du fork, indépendantes de la version LMMS (1.3.0-alpha).
Tags git : `fl-v<version>`.

## fl-v0.4.0 — 2026-11-30

**Boucle 2 : recherches d'un autre type** (études HCI, accessibilité, manuel FL)
- **Hint bar** façon FL dans la barre du haut : nom + valeur en direct du contrôle
  survolé (marche aussi tooltips coupées). Style `lmms--gui--HintBar`.
- **Daltonisme** : `lint_theme.py` simule protan / deutan / tritan (Machado 2009) sur
  les paires critiques, et vérifie le contraste 3:1 des notes et du playhead sur leur
  fond. Notes sélectionnées et playhead d'enregistrement passés en rose-magenta
  (avant : rouge sur vert, indistinguables pour ~8 % des hommes).
- Méthode : passe "Accessibilité" + tableau des sources de la boucle 2
  (`doc/fork/UI-METHOD.md`).
- `tools/ui/shot.sh` : config LMMS temporaire à chaque capture (plus de fenêtre de
  récupération ni de réglages, données réelles jamais touchées).

**Audit** (revue indépendante) : statut "automatisé" mis en cache (évite un parcours
du projet à chaque changement de valeur pendant la lecture), valeur effacée quand
elle n'est plus suivie, garde `qApp` au destructeur, lint signale une paire de
couleurs absente. Tests 8/8, thème `default` OK.

## fl-v0.3.0 — 2026-11-30

**Méthode qualité UI** (recherche : unslop, taste-skill, frontend-design d'Anthropic)
- `doc/fork/UI-METHOD.md` : direction (produit, caractère, monde, moments, signature),
  passes ordonnées, checklist, "template check". Adapté de heydamir/unslop (CC BY 4.0).
- `data/themes/lint_theme.py` : gate automatique (contraste de toutes les palettes,
  dégradés bicolores, couleurs en dur, grille 2 px, tailles de police, tokens inutilisés).
- Skill projet `.claude/skills/fl-ui-pass/` + capture headless `tools/ui/shot.sh`.

**Passes appliquées au thème flstudio** (lint : 0 FAIL, 0 WARN)
- Espacement sur la grille 2/4 px (menus, barre d'outils, boutons à menu).
- 4 tailles de texte (9/10/11/12 px), graisse 600 max.
- Dernières couleurs en dur -> palette : traits des knobs, playhead d'enregistrement,
  boucles et règle de la timeline, notes muettes, barres de titre, touches du piano roll.
- Nouveaux tokens : `record`, `key_white`, `key_white_shade`.

**Audit (revue indépendante du C++ depuis fl-v0.1.0) et corrections**
- Récupération après crash : la disposition FL n'écrase plus les fenêtres restaurées.
- Modèle avec erreurs de chargement (boîte de dialogue ouverte) : la disposition
  attend la fin du chargement au lieu d'être sautée.
- Démarrage : si la fenêtre finit de s'agrandir juste après, la disposition se
  recalcule une fois.
- Petit espace de travail : le mixer reste dans la zone visible.
- `barsPerShade` borné à 1..16 (limite de taille des pixmaps Qt).
- LCD minuscules (6x11) : segments toujours visibles, plus de polygones croisés.
- `LMMS_THEME_PATH` vide ignoré. Raccourci Ctrl+Shift+L via `keySequence()` (Qt6).
- Vérifié : 8 tests unitaires OK, thème `default` inchangé, rendus audio identiques.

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
