# ROADMAP du fork — fl-v0.5.0 (« HJKL ») — fait

Source : cahier des charges `HJKL.md` (12 points + maquette), décisions prises le 2026-12-01.

## Décisions

| Sujet | Choix |
|---|---|
| Ancrage des fenêtres (pt 5) | Qt Advanced Docking System (LGPL 2.1), intégré dans `src/3rdparty/ads` |
| Barre de gauche (pt 7) | Le navigateur actuel (plugins, favoris, projets, samples, presets, home, racine), réuni en **un seul arbre** avec icônes |
| Ctrl+Tab (pt 4) | Palette de commandes (recherche + lancement de n'importe quelle action) |
| Disposition (pt 4/5) | Ctrl+Alt+flèches = déplacer le panneau actif, Ctrl+Alt+L = disposition suivante. Modifiable |
| `[1] [2] [3] [4]` + Alt+1..4 | Pattern Editor, Piano Roll, Mixer, Song Editor |
| Couleur par groupe (pt 6) | Couleur **par pattern** (pistes du Pattern Editor) : auto à la création, palette rapide, visible partout |
| Taille de l'interface (pt 1) | Échelle globale + réglages par zone (barre gauche, éditeurs, mixer) |

## Étapes

### A. Socle
- [x] A1. `ShortcutManager` : registre des actions (id, nom, touche par défaut), touches sauvées dans `~/.lmmsrc.xml` (section `shortcuts`).
- [x] A2. Menu **Settings** dans la barre du haut (séparateurs entre les menus) : Thème, Raccourcis, Taille, Contrôles, Disposition, Astuces.
- [x] A3. Page Raccourcis : liste filtrable, capture de touche, détection des conflits, retour par défaut.
- [x] A4. Palette de commandes (Ctrl+Tab) : liste de toutes les actions enregistrées, recherche floue, Entrée pour lancer.

### B. Fenêtres (ancrage façon VS Code)
- [x] B1. Intégrer ADS (sources dans `src/3rdparty/ads`, option CMake, licence notée).
- [x] B2. Song Editor, Pattern Editor, Piano Roll, Automation, Mixer, navigateur = panneaux ancrables (onglets, glisser-déposer avec aperçu, flottants). Les fenêtres d'instruments/effets restent dans la zone de travail (MDI) comme avant.
- [x] B3. Disposition par défaut = maquette HJKL : arbre à gauche, Song Editor au centre, éditeur à droite (PE / Piano Roll / Automation en onglets), Mixer en bas.
- [x] B4. Barre `[1] [2] [3] [4]` au-dessus de la zone éditeur + Alt+1..4 (afficher / focaliser / masquer). F5–F9 gardés.
- [x] B5. Ctrl+Alt+flèches (déplacer le panneau actif), Ctrl+Alt+L (disposition suivante), sauvegarde de la disposition à la fermeture.
- [x] B6. Préréglages : « HJKL », « FL classique », « Composition » (piano roll large), « Mixage » (mixer large).
- [x] B7. Compatibilité projets : la position des éditeurs dans les `.mmp` reste lue/écrite sans casser les anciens projets.

### C. Barre de gauche et icônes
- [x] C1. Arbre unique : une racine par catégorie (Instruments, Favoris, Projets, Samples, Presets, Home, Racine), repliable, recherche commune.
- [x] C2. Petites icônes par catégorie et par type de fichier.
- [x] C3. Jeu d'icônes SVG cohérent (même grille 16 px, même trait, palette du thème) : catégories, outils, `[1]–[4]`.

### D. Pattern Editor
- [x] D1. Bouton **+** sous les pistes (ajouter un instrument, façon Channel Rack) et bouton **−** / Suppr pour retirer les pistes sélectionnées (avec confirmation).
- [x] D2. Pas arrondis (rayon réglable par le thème, `qproperty`).
- [x] D3. Couleur par pattern : couleur auto à la création (palette de 12), menu « Couleur » rapide, couleur visible dans le sélecteur du PE, les clips de la Playlist et l'en-tête.

### E. Édition
- [x] E1. Piano Roll : lignes alternées foncées/claires selon les touches noires/blanches, ligne d'octave (Do) marquée.
- [x] E2. Panneau d'outils façon FL (Dessin P, Pinceau B, Suppression D, Muet T, Ciseaux C, Sélection E, Zoom Z, Lecture Y) pour la Playlist et le Piano Roll.

### F. Apparence
- [x] F1. Changement de palette à chaud (Settings > Thème) : génération du CSS à l'exécution depuis `style.css.in` + `palette.ini`.
- [x] F2. Échelle globale de l'interface (redémarrage) + tailles par zone.
- [x] F3. Styles de potards (FL, Plat, Arc fin, Vintage) et de faders (LED, Plat, Classique), réglables.

### G. Accueil
- [x] G1. Premier lancement : choix de la disposition (vignettes des préréglages).
- [x] G2. « Astuces » façon app Apple : cartes illustrées des raccourcis et gestes, ouvrable depuis Settings et l'aide.

### H. Livraison
- [x] H1. Build propre, tests unitaires, thème `default` inchangé, `lint_theme.py` 0 FAIL.
- [x] H2. Captures headless des 4 préréglages + palette de commandes + Astuces.
- [x] H3. Audit indépendant du code, corrections.
- [x] H4. CHANGELOG, README, guide, tag `fl-v0.5.0`, push.
- [x] H5. Installation sur le PC (sur accord).

## Écarts avec le cahier des charges (à savoir)

- `Ctrl+Super` remplacé par `Ctrl+Alt` (GNOME prend Super) ; modifiable dans Settings.
- Outils : pas d'outil « Muet » ni « Pinceau » séparés, LMMS n'a pas ces modes ; les outils
  sont ceux de LMMS (dessin, gomme, sélection, ciseaux, pitch bend, strum) + zoom et lecture.
  Pas de touches à une lettre dans le Piano Roll : le clavier y joue des notes, donc `Shift+lettre`.
- Taille par zone = taille du texte (Qt ne sait pas zoomer une seule zone) ; la taille globale
  s'applique au prochain démarrage.
- Palette à chaud : les couleurs changent tout de suite, les icônes au prochain démarrage.
- La Playlist reste la zone centrale (non déplaçable) : les fenêtres d'instruments et
  d'effets flottent dessus, comme dans FL.

## Pistes pour la suite

- Outil « Muet » (mode réel dans la Playlist), pinceau qui répète le dernier clip.
- Panneau Projet (pistes du projet en arbre) à côté du navigateur.
- Revue de code indépendante de fl-v0.5.0.

---

# ROADMAP — fl-v1.0.0 (mise à jour majeure, base : manuel FL, méthode `doc/fork/METHOD.md`)

Chaque étape cite sa règle de `doc/fork/FL-REFERENCE.md`.

## Lot 1 — Les mêmes gestes partout (R1, R2, R4)
- [x] 1.1 Potards / faders : `Alt+clic` = valeur par défaut (le clic du milieu le fait déjà), `Ctrl` maintenu pendant le glisser = réglage fin.
- [x] 1.2 Hint bar : 3e ligne avec les gestes possibles sur le contrôle survolé (clic droit, Alt+clic, Ctrl+glisser, double-clic).
- [x] 1.3 Interrupteur **clavier = piano** (`Ctrl+T`), visible dans la barre du haut.
- [x] 1.4 Lettres FL dans la Playlist et le Piano Roll quand l'interrupteur est coupé : `P` dessin, `B` pinceau, `D` gomme, `T` muet, `C` ciseaux, `E` sélection, `Z` zoom, `Y` lecture.
- [x] 1.5 Playlist : nouveaux outils Muet, Gomme, Pinceau (répète le clip en glissant).
- [x] 1.6 Piano Roll : outil Pinceau (pose des notes en glissant).

## Lot 2 — Channel Rack complet (R7, R8)
- [x] 2.1 Patterns : `F4` nouveau pattern vide, `F2` renommer + cycle de couleur, `Alt+C` cloner.
- [x] 2.2 Pattern Editor : sélection de pistes (clic sur la pastille de la piste, Ctrl / Shift), actions groupées : cloner, supprimer, colorer (dégradé / aléatoire), monter / descendre (`Alt+flèches`).
- [x] 2.3 **Groupes de canaux** : chaque piste peut avoir un groupe ; filtre d'affichage dans le Pattern Editor (`PgUp` / `PgDn`) ; sauvé dans le projet (attribut optionnel).

## Lot 3 — Tout est relié (R9, R10, R11)
- [x] 3.1 Couleur et nom d'un instrument propagés à son canal de mixer (option).
- [x] 3.2 Navigateur : catégorie **Projet** dans l'arbre (instruments, patterns, effets du projet).
- [x] 3.3 Mixer : `F2` renomme le canal sélectionné.

## Lot 4 — Confort (R5, R6, R12, R13)
- [x] 4.1 **Ma disposition** : enregistrer la disposition actuelle comme préréglage perso.
- [x] 4.2 `F12` ferme toutes les fenêtres de plugins ; `F8` ouvre un sélecteur d'instruments.
- [x] 4.3 Thème : teinte / saturation / luminosité / contraste par-dessus la palette, en direct, avec comparaison A/B.
- [x] 4.4 Mode **haute visibilité** (contours de survol et de focus épais).

## Lot 5 — Livraison
- [x] 5.1 `tools/ui/scenario.sh` : un scénario rejouable par fonction (xdotool + capture).
- [x] 5.2 Portes de qualité (METHOD §2), relecture complète du diff.
- [x] 5.3 CHANGELOG, guide des touches, Astuces, FL-REFERENCE (tableau d'état), tag `fl-v1.0.0`, push.
- [x] 5.4 Installation sur le PC (avec accord).

## Écarts fl-v1.0.0 (à savoir)

- Piano Roll : pas d'outil Muet (les notes LMMS n'ont pas d'état muet).
- Groupes de canaux : seulement dans le Pattern Editor (comme le Channel Rack de FL).
- Rendu audio : la démo ne sort pas toujours identique à l'octet près (2 rendus sur 6),
  exactement comme fl-v0.5.0 (vérifié en le recompilant) : variation du moteur LMMS, pas de cette version.
- Pas encore : barre d'outils éditable, éditeur de valeurs par pas, tailles du mixer,
  historique / F3 dans le navigateur, niveau d'animations, menu de fenêtre unifié (R3).
  Liste complète et chiffrée : `doc/fork/RAPPORT-fl-v1.0.0.md` §2 et §5.

---

# ROADMAP — fl-v1.1.0 (relecture de la v1.0, Graph Editor, mixer)

Choix de Pucci (2026-12-11) : relire la v1.0, puis l'éditeur de valeurs par pas et les tailles du
mixer, « le plus proche possible de FL, en suivant le manuel de A à Z ». Pages du manuel :
`channelrack` §6 (Graph Editor), §9 (menu du bouton de canal), §13 (Stepsequencer) ; `mixer`
(Reorder Mixer Tracks, Mixer layout menu) ; `mixer_mixermenu` (Layout : Move left / right).

## Lot 0 — Relecture de fl-v1.0.0
- [x] 0.1 Relecture du diff fl-v0.4.0..fl-v1.0.0 (7 500 lignes de code, hors ADS) : 10 bugs confirmés.
- [x] 0.2 Corrections + test `ChannelGroupTest` + scénario `fixes` (un geste par bug).
- [x] 0.3 Nouveau bug trouvé en livraison : plantage sur `Ctrl+N` avec la fenêtre `F4` ouverte (fermeture
  pendant la destruction du projet) -> fermeture mise en file d'attente.

## Lot 1 — Graph Editor (R8)
- [x] 1.1 Panneau sous la piste choisie, colonnes alignées sur les pas (`TrackContainerView` : « footer »).
- [x] 1.2 Ouverture : `Ctrl+K`, bouton de la barre du Pattern Editor, clic droit sur le nom > Graph editor.
- [x] 1.3 Onglets Note, Velocity, Pan, Fine pitch, Shift (`StepProperties`).
- [x] 1.4 Gestes du manuel (`GraphGesture`) : glisser, Ctrl = tout suit, clic droit glissé = rampe, Alt = défaut ;
  molette ; une annulation par geste.
- [x] 1.5 Shift : un pas décalé reste son pas (`MidiClip::noteAtStep`).
- [x] 1.6 Menu du canal au clic droit (Piano roll, Graph editor, Rename, Fill each 2 / 4 / 8 steps).
- [x] 1.7 Test `StepPropertiesTest`, scénario `graph_editor`.

## Lot 2 — Mixer (R11, R3)
- [x] 2.1 Menu Mixer : dans la barre de titre du panneau (mode panneaux), en haut à gauche (fenêtre classique).
- [x] 2.2 Layout : 8 vues (Compact, Wide, Extra wide, Extra large, + Alt), gardées dans les réglages.
- [x] 2.3 Extra wide / Extra large : effets listés sous chaque piste (ouvrir, monter / descendre, supprimer, ajouter).
- [x] 2.4 Déplacer : `Alt+←/→` (existait), `Shift+←/→`, `Shift+molette` ; menu Mixer.
- [x] 2.5 Scénario `mixer`.

## Lot 3 — Livraison
- [x] 3.1 Portes : build, 10/10 tests, thème 0 FAIL, rendu audio identique à fl-v1.0.0, mode classique, scénarios.
- [x] 3.2 CHANGELOG, guide des touches, Astuces, README, FL-REFERENCE, rapport `RAPPORT-fl-v1.1.0.md`.
- [x] 3.3 Tag `fl-v1.1.0`, push (accord de Pucci le 2026-12-14). Installation sur le PC : Hermes.

## Écarts fl-v1.1.0 (à savoir)
- Graph Editor : pas d'onglets **Release**, **Mod X**, **Mod Y**, **Rep** (les notes LMMS n'ont pas ces
  données ; il faudrait toucher au moteur). Pas d'option « Mute removed steps ».
- Shift : 12 crans par pas (la résolution LMMS est de 12 ticks par double croche).
- Mixer : les noms exacts des 8 vues ne sont pas dans le texte du manuel (seulement « de Compact à
  Extra large » et les vues « Alt ») ; pas de « Replace » dans le menu d'un effet (LMMS ne sait pas remplacer).
- Menu Mixer en mode panneaux : à droite de la barre de titre (place imposée par ADS), pas tout à gauche.
- `Shift+molette` sur le fader et le potard d'envoi : garde le pas grossier de LMMS (pas de déplacement).

## Suite décidée par Pucci (2026-12-14)
- Prochain chantier : étudier une modification du **moteur** pour donner aux notes les valeurs FL
  qui manquent au Graph Editor : **Release** (vélocité de relâchement), **Mod X**, **Mod Y**, **Rep**
  (répétition du pas). C'est une exception voulue à la règle « moteur intact » : prévoir une porte audio
  renforcée (rendus identiques quand ces valeurs restent à leur défaut, anciens projets inchangés).
- Gardé : clic droit sur le nom d'une piste du Pattern Editor = menu du canal FL.

---

# ROADMAP — fl-v1.2.0 (Channel Rack comme FL, menu Patterns)

Demande de Pucci (2026-12-14) : « une to-do list de tout ce qu'il reste à faire, puis en production ».
Inventaire : `doc/fork/RESTE-A-FAIRE.md` (sections A à J, plan v1.2 à v1.7). Cette version = A et B.

- [x] Lot 1 — Pas : clic gauche allume, clic droit éteint, glisser ; copier / couper / coller, rotation (StepPainter, StepEdit)
- [x] Lot 2 — Sélection : sélecteur FL (voyant avant les pas), Ctrl+clic = écoute, flèches, Shift+molette,
  Alt+Suppr, Alt+G, chiffres = muet (ChannelSelector, ChannelCommands) ; plantage d'origine LMMS corrigé
- [x] Lot 3 — Muet : Ctrl+clic solo, Alt+clic groupe, clic droit menu (MuteGestures)
- [x] Lot 4 — Menu du Channel Rack : canaux inutilisés, tri, transposer, Ctrl+L (ChannelRackTools)
- [x] Lot 5 — Menu du canal complet, Advanced fill euclidien (ChannelMenu, AdvancedFillDialog, StepRing, StepFill)
- [x] Lot 6 — Menu Patterns (PatternCommands)
- [x] Lot 7 — Portes, documentation
- [x] Tag `fl-v1.2.0`, push (accord de Pucci le 2026-12-14)

## Écarts fl-v1.2.0 (à savoir)
- Compacter (« zip ») un canal : pas encore (la ligne d'un canal LMMS ne sait pas rétrécir proprement).
- `Ctrl+1`…`0` (solo des 10 premiers canaux) et `Ctrl+4` (pattern vide sans nommer) : touches déjà prises
  par LMMS (fenêtres) ; les actions existent sans touche ou pas encore.
- `Shift+clic` sur Muet (verrouiller l'état) : demande de changer le solo de LMMS.
- `Shift+Ctrl+↑/↓` (déplacer un pattern) : seulement dans le Pattern Editor (le Piano Roll garde ces touches).
- Ctrl+clic sur le nom d'un canal = écouter (FL) : la sélection se fait maintenant au sélecteur.
