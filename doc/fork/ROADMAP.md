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
