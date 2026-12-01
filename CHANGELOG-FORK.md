# Changelog du fork "LMMS FL" (Pucci17PinkerZ/lmms, branche `flstudio`)

Versions du fork, indépendantes de la version LMMS (1.3.0-alpha).
Tags git : `fl-v<version>`.

## fl-v0.5.0 — 2026-12-01

**Cahier des charges `HJKL.md`** (12 points + maquette). Plan et décisions : `doc/fork/ROADMAP.md`.
Guide des touches : `doc/fork/GUIDE-HJKL.md`.

**Fenêtres façon VS Code** (Qt Advanced Docking System 5.1.1, LGPL 2.1, dans `src/3rdparty/ads`)
- Navigateur, Pattern Editor, Piano Roll, Automation et Mixer sont des panneaux : onglets,
  glisser-déposer avec zones de dépôt, panneaux flottants. La Playlist reste au centre
  (les fenêtres d'instruments flottent par-dessus, comme avant).
- 4 dispositions : **HJKL** (la maquette), **FL classique**, **Compose**, **Mix**.
  `Ctrl+Alt+L` disposition suivante, `Ctrl+Alt+flèches` déplace le panneau actif,
  `Ctrl+Shift+L` remet la disposition en ordre. Gardée d'un lancement à l'autre.
- Boutons **[1] [2] [3] [4]** en haut à droite + `Alt+1..4` : Pattern Editor, Piano Roll,
  Mixer, Song Editor. Allumé = visible ; appuyer sur un panneau visible le cache.
- Mode classique (MDI) toujours possible : Settings > Layout > décocher les panneaux.

**Raccourcis et Settings**
- Menu **Settings** dans la barre du haut (menus séparés par des barres) : Thème,
  Raccourcis, Taille, Potards/faders, Disposition, Astuces, réglages LMMS.
- Tous les raccourcis sont modifiables (recherche, capture, conflits, retour par défaut),
  sauvés dans `~/.lmmsrc.xml` (section `shortcuts`).
- **Palette de commandes** `Ctrl+Tab` : taper quelques lettres, Entrée lance l'action.

**Barre de gauche** : les navigateurs de LMMS réunis en **un arbre** (Instruments, Favoris,
Projets, Samples, Presets, Home, Racine), une ligne repliable par catégorie, icônes.
`Ctrl+Shift+B` l'affiche ou la cache.

**Icônes** : jeu SVG cohérent (grille 16 px, trait 1,5 px, couleurs de la palette) pour
l'arbre, les panneaux et les outils (`*_*.svg.in` dans le thème).

**Pattern Editor**
- Barre **+ / −** sous les pistes (comme le Channel Rack) : + ajoute un instrument
  (ou une piste sample / automation), − retire une piste (avec confirmation).
- Pas **arrondis** (propriété de thème `stepRadius`, 0 = carré LMMS).
- **Couleur par pattern** : chaque nouveau pattern prend la couleur suivante d'une palette
  de 12 ; pastille de couleur à côté du sélecteur ; palette rapide dans le menu de piste.

**Édition**
- Piano Roll : lignes des touches noires plus foncées, ligne sous chaque Do
  (propriétés `blackKeyRowShade`, `octaveLineColor`, transparentes par défaut).
- **Panneau d'outils** façon FL à gauche du Piano Roll (dessin, gomme, sélection, ciseaux,
  pitch bend, strum, zoom, lecture) et de la Playlist (dessin, sélection, ciseaux, zoom,
  lecture). L'outil allumé suit le vrai mode de l'éditeur.

**Apparence**
- Palette changeable **à chaud** (Settings > Thème) : le CSS est régénéré dans LMMS
  depuis `style.css.in` + la palette (`ThemeBuilder`, même règles que `build_theme.py`).
  Les icônes déjà affichées changent au prochain démarrage.
- **Taille** : échelle globale (75 à 200 %, au prochain démarrage) + taille du texte par zone
  (navigateur, onglets, menus, tout de suite).
- **Potards** : Thème, Plat, Arc fin, Vintage. **Faders** : Thème, Plat, Console classique.

**Accueil** : au premier lancement, choix de la disposition (vignettes), puis les
**Astuces** façon app Apple (cartes, touches dessinées, thèmes). Rouvrables avec `F1`.

**Vérifié** : 8 tests unitaires OK, rendu audio de la démo boom bap identique à
l'octet près, thème `default` + mode classique OK, `lint_theme.py` 0 FAIL.
Relecture du code faite par moi (pas de revue indépendante cette fois).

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
