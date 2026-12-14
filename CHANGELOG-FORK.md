# Changelog du fork "LMMS FL" (Pucci17PinkerZ/lmms, branche `flstudio`)

Versions du fork, indépendantes de la version LMMS (1.3.0-alpha).
Tags git : `fl-v<version>`.

## fl-v1.2.0 — 2026-12-14 — Channel Rack comme FL, menu Patterns, un plantage d'origine LMMS corrigé

Inventaire de tout ce qui reste pour coller au manuel : `doc/fork/RESTE-A-FAIRE.md`.
Rapport : `doc/fork/RAPPORT-fl-v1.2.0.md`. Scénarios : `steps selector mute rackmenu chanmenu patterns`.

**Pas (manuel, Stepsequencer)**
- Clic gauche = allumer, **clic droit = éteindre**, glisser = tous les pas survolés (réglage
  Settings > Controls > Mouse ; coupé = comportement LMMS).
- `Ctrl+C` / `Ctrl+X` / `Ctrl+V` : copier / couper / coller les pas ; `Shift+Ctrl+←/→` : rotation des pas.

**Sélection des canaux (manuel, Channel Selector)**
- Le voyant juste avant les pas est le **sélecteur** : clic = ce canal seul, clic droit = ajouter / retirer,
  clic droit glissé = plusieurs, double-clic = tous ; son bord s'allume quand le canal est choisi.
- Bouton de canal : clic = sélectionne ce canal, **`Ctrl+clic` = écouter** sans ouvrir (avant : sélection),
  `Shift+clic` = plage, `Shift+molette` = déplacer les canaux choisis.
- `↑` / `↓` canal voisin, `Shift+↑/↓` étendre ; `Alt+Suppr` supprimer ; `Alt+G` grouper ;
  `1`…`9`, `0` couper les 10 premiers canaux (clavier-piano coupé).

**Muet / solo (manuel, Mute Control)**
- `Ctrl+clic` sur Muet = solo ; `Alt+clic` = couper / rétablir le groupe ; clic droit = menu (Solo d'abord).

**Menus**
- **Menu du Channel Rack** (≡ en haut à gauche du Pattern Editor) : Add one, canaux inutilisés, cloner,
  supprimer, monter / descendre, **trier** (couleur, nom, piste de mixer, type), grouper, colorer,
  couper / rétablir, **transposer**, **pistes de mixer libres** (`Ctrl+L`).
- **Menu du canal** (clic droit sur le nom) au complet : Piano roll, Graph editor, Rename, **Insert**,
  **Replace**, Clone, Delete, Cut / Copy / Paste, Fill each 2 / 4 / 8, **Advanced fill**, Rotate.
- **Advanced fill** : anneau de pas, rotation, Manual / Fill every / **Euclidean**, longueur, nombre de pas,
  Dice, Play / stop, Solo, Reset, All.
- **Menu Patterns** (barre de menus) : premier / suivant vide (`Shift+F4` / `F4`), insérer
  (`Shift+Ctrl+Inser`), déplacer (`Shift+Ctrl+↑/↓` dans le Pattern Editor), supprimer, couleur au hasard,
  transposer, sélectionner dans la Playlist, séparer par canal. `F4` va au pattern vide suivant (comme FL).

**Correction**
- Plantage au hasard sur `Ctrl+N` (nouveau projet) : un pointeur de LMMS restait sur une piste détruite
  quand aucun périphérique MIDI n'existe (`InstrumentTrack`, bug d'origine LMMS). C'était la vraie cause du
  plantage noté en v1.1 ; la fermeture différée de la fenêtre `F4` reste une sécurité.

## fl-v1.1.0 — 2026-12-13 — relecture de la v1.0, Graph Editor, vues du mixer

Rapport complet : `doc/fork/RAPPORT-fl-v1.1.0.md`. Scénarios : `tools/ui/scenario.sh fixes graph_editor mixer`.

**Lot 0 — Relecture de fl-v1.0.0 (10 bugs corrigés)**
- Potards / faders : après `Alt+clic`, la valeur ne saute plus si la souris bouge encore.
- Piano Roll : l'outil **Pinceau** montre son icône sous le curseur ; **clic droit = effacer** avec le Pinceau aussi.
- Fenêtre `F2` / `F4` : plus de plantage si le pattern disparaît (nouveau projet) ; elle se ferme toute seule.
- Monter / descendre la sélection (`Alt+haut/bas`) : l'ordre ne s'inverse plus au bord.
- Filtre de groupe : glisser une piste la met au bon endroit, la liste ne clignote plus.
- Charger un preset ne change plus le groupe de la piste (le groupe appartient au projet).
- Taille de l'interface : lue dans le bon fichier de réglages (build de dev, portable, `-c`).
- Piano Roll : une note tenue est relâchée même si `Ctrl+T` coupe le clavier-piano entre-temps.
- La Playlist reste au centre au chargement d'un projet (vérification corrigée).
- Thème : les curseurs teinte / saturation / luminosité / contraste s'appliquent aussi au clavier, à la molette, au clic.

**Lot 1 — Graph Editor (manuel FL : Channel Rack > Graph Editor)**
- `Ctrl+K`, le bouton de la barre du Pattern Editor, ou **clic droit sur le nom d'une piste > Graph editor** :
  un panneau **sous la piste**, une barre par pas, alignée sur les pas.
- Onglets **Note**, **Velocity**, **Pan**, **Fine pitch** (± 100 cents), **Shift** (retard dans le pas,
  100 % = 99 % d'un pas comme dans FL).
- Gestes du manuel : **glisser** = régler (les colonnes survolées suivent la souris), **Ctrl** = toutes les
  barres suivent celle qu'on tient, **clic droit glissé** = rampe, **Alt+clic / Alt+glisser** = valeur par défaut.
  Molette = le plus petit pas. Une annulation par geste.
- Il suit la piste cliquée et le pattern affiché ; il se cache avec le filtre de groupe.
- Barre d'aide : onglet, pas survolé et sa valeur (« Step 8: A4 »), gestes.
- **Clic droit sur le nom** d'une piste du Pattern Editor : menu du canal FL (Piano roll, Graph editor,
  Rename, Fill each 2 / 4 / 8 steps). Le double-clic renomme toujours.

**Lot 2 — Mixer (manuel FL : Mixer, menu Layout)**
- Menu **Mixer** (icône ≡ dans la barre de titre du panneau Mixer ; en haut à gauche en fenêtre classique,
  règle R3) : **Layout** = 8 vues, **Compact**, **Wide**,
  **Extra wide**, **Extra large**, chacune en variante **Alt** (noms sous les faders). Vue gardée dans les réglages.
- Pistes plus larges, nom écrit en travers quand il y a la place ; en Extra wide / Extra large, **les effets de
  chaque piste listés dessous** : clic = ouvrir, clic droit = monter / descendre / supprimer, « + » = ajouter.
- Déplacer la piste choisie : `Alt+←/→` (déjà là), `Shift+←/→` (menu Layout du manuel), **`Shift+molette`**
  sur la piste ; aussi dans le menu Mixer. La barre d'aide d'une piste annonce ces gestes.

## fl-v1.0.0 — 2026-12-01 — mise à jour majeure (base : manuel FL Studio)

Méthode : `doc/fork/METHOD.md` (cycle en 7 étapes, portes de qualité, checklist).
Référence : `doc/fork/FL-REFERENCE.md` (règles R1–R13 tirées du manuel FL).
Scénarios rejouables : `tools/ui/scenario.sh` (un par fonction, avec captures).

**Lot 1 — Les mêmes gestes partout (R1, R2, R4)**
- Potards / faders : `Alt+clic` = valeur par défaut, `Ctrl` maintenu = réglage fin.
- Hint bar sur 3 lignes : nom, valeur, et **les gestes possibles** du contrôle survolé.
- Interrupteur **clavier = piano** (`Ctrl+T`, bouton en haut à droite). Coupé : les
  lettres FL sont des outils dans la Playlist et le Piano Roll :
  `P` dessin, `B` pinceau, `D` gomme, `T` muet, `C` ciseaux, `E` sélection, `Z` zoom, `Y` lecture.
- Playlist : nouveaux outils **Gomme**, **Muet** (un clic sur un clip) et **Pinceau** (répète les clips en glissant).
- Piano Roll : outil **Pinceau** (pose des notes en glissant).

**Lot 2 — Channel Rack complet (R7, R8)**
- `F4` nouveau pattern vide (avec son nom), `F2` renommer + couleur (`F2` encore = couleur
  suivante), `Alt+C` cloner le pattern.
- Pattern Editor : sélection de pistes (`Ctrl+clic` / `Shift+clic` sur le nom, barre verte),
  bouton **Selection** : cloner, supprimer, monter / descendre (`Alt+haut/bas`), colorer
  (dégradé, aléatoire), grouper.
- **Groupes de canaux** : liste « Group » + `PgUp` / `PgDn`, nouveaux instruments dans le
  groupe affiché. Sauvé dans le projet (attribut optionnel `flgroup`, ignoré ailleurs).

**Lot 3 — Tout est relié (R9, R10, R11)**
- La couleur (et le nom, tant que le canal a son nom par défaut) d'un instrument passe à
  son **canal de mixer** (option dans Settings > Layout).
- Arbre de gauche : catégorie **Current project** (instruments, patterns, canaux de mixer ;
  double-clic pour ouvrir / afficher).
- `F2` dans le Mixer renomme toujours le canal sélectionné.

**Lot 4 — Confort (R5, R6, R12, R13)**
- **My layout** : enregistrer la disposition actuelle comme 5e préréglage.
- `F8` sélecteur d'instruments sous la souris ; `F12` ferme toutes les fenêtres de plugins.
- Thème : **teinte, saturation, luminosité, contraste** par-dessus la palette, comparaison **A / B**.
- Mode **haute visibilité** : contours épais au survol et au focus.

**Audit final contre le manuel FL** (ajouts après relecture de FL-REFERENCE)
- Gomme / Muet : **glisser sur plusieurs clips** ; menu d'outils sous la souris (**clic milieu + clic droit**).
- Touches FL d'origine : `Alt+F8` navigateur, `Ctrl+Shift+H` re-ranger (`Ctrl+Shift+L` gardé),
  `F12` ferme toutes les fenêtres, `Alt+F12` les fenêtres de plugins, `Ctrl+F` recherche dans le navigateur.
- Glisser un fichier sur un bouton `[1]`–`[4]` amène ce panneau devant.
- Mixer : `Ctrl+clic` sur Muet = solo.
- Rapport complet et tableau de conformité : `doc/fork/RAPPORT-fl-v1.0.0.md`.

**Astuces** : 21 cartes (nouvelles : lettres, outils, patterns, sélection, groupes, gestes, F8/F12, disposition, couleurs).

**Vérifié** : build, 8 tests unitaires, thème à jour + lint 0 FAIL, 24 captures de scénarios,
mode classique, persistance. Rendu audio : 2 rendus sur 6 diffèrent de quelques trames, comme
fl-v0.5.0 recompilé pour comparer (variation du moteur LMMS, pas de cette version).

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
`Ctrl+Shift+B` l'affiche ou la cache (fl-v1.0.0 : `Alt+F8`, comme FL).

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
