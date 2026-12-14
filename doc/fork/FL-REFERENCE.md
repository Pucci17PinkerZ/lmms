# Référence : le manuel FL Studio, base de construction du fork

Source : manuel en ligne d'Image-Line, pages `html/<page>.htm` sous
`https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/`
(l'ancien index `Index_Frame_left.html` renvoie 404). Lu le 2026-12-01 : 116 pages, dont
`basics_interface`, `basics_workflow`, `toolbar_panels`, `toolbar_edit`, `menu_view`,
`menu_add`, `menu_options`, `channelrack`, `playlist`, `pianoroll`, `mixer`, `browser`,
`basics_shortcuts`, `envsettings_general`, `envsettings_themes`.

Ce document est un **résumé avec nos mots**, pas une copie. Le but n'est pas de cloner
FL Studio (marque d'Image-Line) mais de reprendre **les règles qui rendent l'interface
logique pour un humain**. Chaque nouvelle fonction du fork se compare d'abord à ce document.

---

## 1. Les règles d'interface de FL (ce qu'on garde)

### R1. Tout s'explique au survol
- La **hint bar** décrit l'objet sous la souris, et affiche la valeur pendant qu'on la règle.
- Elle montre aussi des **petites icônes d'actions possibles** : clic droit disponible,
  paramètre automatisable, paramètre reliable à un contrôleur MIDI, avertissement.
- Il existe un grand panneau de hint optionnel, que l'on peut déplacer.
- Règle du fork : **aucun contrôle sans texte d'aide**. Si un geste caché existe (clic droit,
  Alt+clic), la hint bar le dit.

### R2. Un même geste fait la même chose partout
- **Tous** les potards et faders : glisser haut/bas ; `Ctrl` = réglage fin ; `Shift` = pas
  d'aimantation sur les valeurs utiles ; `Alt+clic` ou clic du milieu = valeur par défaut ;
  clic droit = menu (taper une valeur, automatisation, lien contrôleur).
- Les afficheurs LCD : glisser, ou cliquer en haut/bas pour +1/−1.
- **Dans les éditeurs** : clic gauche = poser, **clic droit = effacer**, clic droit maintenu
  = petit menu d'outils, clic du milieu = déplacer la vue.
- `Alt` pendant un glissé = **ignorer la grille**, partout.

### R3. Chaque fenêtre a son menu en haut à gauche
- Playlist, Channel Rack, Piano roll, Mixer… ont tous une petite icône menu au même endroit.
  On sait toujours où chercher les options d'une fenêtre.

### R4. Les mêmes outils, les mêmes lettres
- Playlist **et** Piano roll partagent les outils et leurs touches :
  `P` dessin, `B` pinceau (répète en glissant), `D` gomme, `T` muet, `C` ciseaux,
  `E` sélection, `Z` zoom, `Y` lecture d'un élément, `S` slip (Playlist) / slide (Piano roll).
- Ces lettres marchent parce qu'un interrupteur global **« clavier d'ordinateur = piano »**
  (`Ctrl+T`) décide si le clavier joue des notes ou lance des raccourcis.
- Un **menu d'outils contextuel** s'ouvre sous la souris (clic milieu + clic droit) :
  on change d'outil sans quitter la zone de travail.

### R5. Les fenêtres principales ont des touches fixes
- `F5` Playlist, `F6` Channel Rack, `F7` Piano roll, `F9` Mixer, `F8` sélecteur de plugins,
  `Alt+F8` navigateur, `F12` fermer toutes les fenêtres, `Ctrl+Shift+H` re-ranger.
- La même touche **montre ou cache** (bascule).
- Glisser un fichier sur le bouton d'une fenêtre l'amène au premier plan.

### R6. Dispositions et fenêtres détachées
- Préréglages de disposition : bureau, alternatif, tablette, **personnalisé** (on enregistre
  le sien), et « tout ramener dans l'espace de travail ».
- Chaque fenêtre peut être **détachée** (autre écran). Les fenêtres s'aimantent entre elles
  (`Alt` pour désactiver).

### R7. Le travail par patterns est rapide
- Sélecteur de pattern toujours visible ; `+` / `−` suivant / précédent.
- `F4` = **prochain pattern vide** (habitude de travail recommandée), `F2` = renommer +
  **recolorer** (appuyer encore fait tourner les couleurs), `Alt+C` = cloner.
- Chaque pattern a un nom et une couleur, repris sur ses clips.

### R8. Le Channel Rack est le centre
- Une ligne par instrument : muet, pan, volume, **piste de mixer**, bouton (ouvre
  l'instrument), **LED de sélection**, puis les pas.
- **Bouton + en bas** : ajouter un instrument depuis les favoris (« plus de plugins »).
- Sélection multiple (LED) puis actions groupées : cloner, supprimer, monter/descendre,
  **colorer** (dégradé ou aléatoire), compacter (« zip »), router vers le mixer.
- **Groupes de canaux** (filtre d'affichage) : on range les instruments (ex. « Drums ») et
  on n'affiche qu'un groupe ; `PgUp` / `PgDn` changent de groupe.
- Les pas : clic gauche allume, clic droit éteint. Un éditeur de valeurs par pas
  (vélocité, pan, hauteur…) sous les pas.

### R9. Les liens instrument ↔ piste ↔ mixer
- Mode « piste d'instrument » : déposer un instrument sur l'en-tête d'une piste de la
  Playlist relie **instrument, piste et piste de mixer**. Renommer ou recolorer l'un
  **se propage aux autres**. Double-clic sur l'en-tête = ouvrir l'instrument.

### R10. Le navigateur est une bibliothèque
- Onglets : tout, **projet en cours** (patterns, instruments, effets, historique d'annulation),
  base de plugins, **favoris (étoile)**.
- Recherche `Ctrl+F`, `F3` résultat suivant, replier tout, relire les dossiers,
  « un seul dossier ouvert à la fois » en option.
- Ancrable à droite ou détachable.

### R11. Le mixer se lit d'un coup d'œil
- Pistes nommées et colorées (`F2`), inspecteur de piste (effets) à droite ou à gauche,
  réordonner avec `Alt+flèches`, plusieurs tailles d'affichage (compact → très grand).
- Muet : clic ; **solo : Ctrl+clic ou clic droit** ; `Shift+clic` verrouille l'état.

### R12. Le thème est réglable sans être graphiste
- Boutons **teinte, saturation, luminosité, contraste, texte** sur tout le thème, plus
  quelques couleurs clés : sélection, surbrillance, muet, option, **pas pairs/impairs**,
  vu-mètres. Comparaison **A/B**, préréglages de thème.

### R13. Accessibilité et confort
- Échelle de l'interface et des menus, **niveau d'animations** (« sobre » à « animé »),
  mode **haute visibilité** pour les troubles de la vision des couleurs, traits épais.
- **Barre d'outils éditable** : déplacer ou masquer les panneaux, séparateurs, boutons plats,
  préréglages, masquer la barre (`Ctrl+F11`).
- Fenêtre d'accueil au premier lancement (projets récents, outils).

---

## 2. Où en est le fork (fl-v1.2.0)

Détail point par point : `doc/fork/RAPPORT-fl-v1.0.0.md` (60 points) et `doc/fork/RAPPORT-fl-v1.1.0.md`.

| Règle | État | Détail |
|---|---|---|
| R1 hint bar | Fait | Nom, valeur, gestes possibles du contrôle survolé |
| R2 gestes communs | Fait | Alt+clic défaut, Ctrl fin, clic milieu défaut, clic droit menu ; pas : clic droit = éteindre |
| R3 menu de fenêtre | Partiel | Mixer et Channel Rack : menu propre ; menu Patterns ; Playlist et Piano roll : pas encore |
| R4 outils + lettres | Fait | Ctrl+T, lettres P B D T C E Z Y, Gomme / Muet (clic ou glisser), Pinceau, menu d'outils milieu + droit |
| R5 touches F | Fait | F2 F4 F5-F9, Alt+F8, F12 / Alt+F12, Ctrl+Shift+H, Alt+1..4, glisser sur [1]-[4] |
| R6 dispositions | Fait | 4 dispositions + My layout, flottants, sauvegarde |
| R7 patterns | Fait | F4 / Shift+F4 (pattern vide), F2 + cycle de couleur, Alt+C, menu Patterns complet |
| R8 Channel Rack | Fait | sélecteur, pas clic gauche / droit, menus du rack et du canal, tri, Ctrl+L, remplissage euclidien, Graph Editor ; reste : zip |
| R9 liens | Partiel | Couleur + nom instrument → canal de mixer ; pas encore playlist ↔ instrument |
| R10 navigateur | Partiel | Arbre, catégorie Projet, favoris LMMS, Ctrl+F ; pas d'historique ni F3 |
| R11 mixer | Presque | F2, Ctrl+clic Muet = solo, 8 vues (Compact → Extra large + Alt), effets sous les pistes, Alt / Shift + flèches, Shift+molette ; pas de verrou Shift+clic |
| R12 thème | Fait | Palettes à chaud, teinte / saturation / luminosité / contraste, A/B |
| R13 confort | Partiel | Échelle, texte par zone, haute visibilité, accueil ; pas de barre d'outils éditable |

## 3. Suite proposée (par priorité)

**v0.6 — « Les mêmes gestes partout » (R2, R4, R1)**
1. Interrupteur `Ctrl+T` « clavier = piano » (affiché dans la barre). Désactivé : lettres
   `P B D T C E Z Y` dans le Piano roll **et** la Playlist, comme FL.
2. Outils manquants : **Muet (T)** et **Pinceau (B)** dans la Playlist et le Piano roll.
3. Menu d'outils contextuel sous la souris.
4. Audit des potards/faders : `Ctrl` fin, `Alt+clic` défaut, clic du milieu défaut, clic droit menu.
5. Hint bar : icônes « clic droit » / « automatisable » / « lien MIDI ».

**v0.7 — « Channel Rack complet » (R7, R8)**
6. LED de sélection par piste, sélection multiple, actions groupées (cloner, supprimer,
   colorer en dégradé, monter/descendre).
7. **Groupes de canaux** avec filtre d'affichage (`PgUp`/`PgDn`).
8. `F4` prochain pattern vide, `F2` renommer + cycle de couleur, `Alt+C` cloner.

**v0.8 — « Tout est relié » (R9, R10, R11)**
9. Propagation nom + couleur : piste du Pattern Editor ↔ piste de mixer.
10. Navigateur : onglet « Projet en cours » (patterns, instruments, effets, historique), favoris étoile, `Ctrl+F`.
11. Mixer : solo `Ctrl+clic` / clic droit, `F2` renommer, tailles compact / large.

**v0.9 — « Confort » (R6, R12, R13, R3)**
12. « Enregistrer ma disposition » + `F12` tout fermer + `F8` sélecteur de plugins.
13. Thème : réglages teinte / saturation / luminosité / contraste par-dessus la palette, comparaison A/B.
14. Niveau d'animations, mode haute visibilité, barre d'outils éditable.
15. Menu de fenêtre unifié en haut à gauche de chaque éditeur.

---

## 4. Checklist pour chaque nouvelle fonction

1. Quelle règle R1–R13 est concernée ? Comment FL fait-il (page du manuel) ?
2. Le geste est-il **le même** que partout ailleurs (clic droit, `Alt`, `Ctrl`, `Shift`) ?
3. La hint bar explique-t-elle la fonction et ses gestes cachés ?
4. Y a-t-il un raccourci, modifiable dans Settings et visible dans la palette `Ctrl+Tab` ?
5. Une touche affiche → la même touche cache.
6. Couleurs depuis la palette du thème ; testées en daltonisme (`lint_theme.py`).
7. Comportement LMMS par défaut intact quand l'option est coupée, rendu audio identique.

Copie texte locale du manuel (VPS, hors dépôt) : `~/fl-manual/txt/`.
