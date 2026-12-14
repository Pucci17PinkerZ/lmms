# Ce qui reste à faire pour coller au manuel FL (après fl-v1.1.0)

Inventaire du 2026-12-14, page par page du texte du manuel (`~/fl-manual/txt/`), comparé à ce que
le fork fait déjà (`FL-REFERENCE.md`, rapports v1.0 et v1.1, code). Une case = une fonction que
l'utilisateur peut voir ou toucher. ⚙ = demande de toucher au moteur audio (exception validée par
Pucci le 2026-12-14). ⚠ = conflit de touche avec LMMS ou le fork (choix proposé entre parenthèses).

Hors champ (services ou produits FL à part) : FL Cloud, Loop Starter, Edison, Gopher, mode
Performance, scripts Python, Patcher, DirectWave, extraction de stems, vidéo, plugins Fruity.

## Plan par versions

| Version | Contenu | État |
|---|---|---|
| fl-v1.2 | Channel Rack comme FL (A) + menu Patterns (B) | fait (reste : zip, verrou, solo `Ctrl+chiffre`) |
| fl-v1.3 | ⚙ Notes FL : Release, Mod X, Mod Y, Rep, pas retirés muets (C) | ensuite |
| fl-v1.4 | Mixer complet (D) | |
| fl-v1.5 | Playlist (E) | |
| fl-v1.6 | Piano roll (F) | |
| fl-v1.7 | Navigateur, barre d'outils, réglages, touches globales (G, H, I) | |
| plus tard | ⚙ swing, notes slide/portamento, notes muettes, rendu en clip audio, EQ de piste (J) | |

## A. Channel Rack / Pattern Editor (`channelrack`, raccourcis « Channel Rack »)

Pas (Stepsequencer, §13) :
- [x] Clic gauche = allumer, **clic droit = éteindre** (aujourd'hui : le clic gauche bascule, le clic droit ouvre un menu)
- [x] Glisser sur les pas : allumer (gauche) ou éteindre (droit) tous les pas survolés
- [x] Réglage « Utiliser les deux boutons dans le Step sequencer » (coupé = comportement LMMS)
- [x] `Ctrl+C` / `Ctrl+X` / `Ctrl+V` : copier / couper / coller les pas du canal choisi
- [x] `Shift+Ctrl+←/→` : décaler les pas (rotation)

Sélection et ordre des canaux (§10, raccourcis) :
- [x] Le sélecteur (barre verte à gauche) devient cliquable : clic gauche = ce canal seul,
      clic droit = ajouter / retirer, clic droit glissé = plusieurs, double-clic = tous
- [x] `↑` / `↓` : canal au-dessus / en dessous ; `Shift+↑/↓` : étendre la sélection
- [x] `Shift+molette` sur le bouton d'un canal : le déplacer
- [x] `Alt+Suppr` supprimer la sélection, `Alt+G` grouper la sélection (raccourcis manquants)
- [x] `1`…`9`, `0` : couper les 10 premiers canaux (clavier-piano coupé, `Ctrl+T`)
- [ ] `Ctrl+1`…`0` : solo (⚠ `Ctrl+1`…`7` ouvrent les fenêtres LMMS : touches à choisir)

Muet / solo (§12) :
- [x] Clic droit sur Muet = menu (Solo) ; `Ctrl+clic` = solo ; `Alt+clic` = muet du groupe
- [ ] `Shift+clic` = verrouiller l'état (demande de toucher au solo de LMMS)

Menu du Channel Rack (§1, « Channel options ») :
- [x] Sélectionner les canaux inutilisés
- [x] Trier par couleur, nom, piste de mixer, type
- [x] Transposer la sélection (demi-tons)
- [x] Couper / rétablir la sélection
- [x] `Ctrl+L` : envoyer la sélection vers des pistes de mixer libres
- [ ] Compacter (« zip ») `Alt+Z`, décompacter `Alt+U`, tout décompacter
- [ ] `Shift+molette` sur la barre de titre : pattern suivant / précédent

Menu du bouton de canal (§9) — déjà : Piano roll, Graph editor, Rename, Fill each 2/4/8 :
- [x] Insérer (un instrument avant), Remplacer (l'instrument), Cloner, Supprimer
- [x] Couper / copier / coller les pas, Rotation gauche / droite
- [x] Outil de remplissage avancé (`stepsequencer_advancedfilltool`) : « tous les N », **euclidien**,
      longueur de séquence, aperçu
- [x] `Ctrl+clic` sur le bouton de canal : écouter le son sans ouvrir l'instrument

## B. Patterns (`menu_patterns`, panneau Pattern)
- [x] `Shift+F4` premier pattern vide ; `Ctrl+4` pattern vide suivant sans nommer
- [x] Insérer un pattern `Shift+Ctrl+Inser`, supprimer, monter / descendre `Shift+Ctrl+↑/↓` (dans le Pattern Editor)
- [x] Couleur aléatoire ; « Sélectionner dans la Playlist »
- [x] Séparer par canal (un pattern par instrument)

## C. ⚙ Notes FL (chantier moteur choisi par Pucci)
- [ ] Release : vélocité de relâchement par note (envoyée aux instruments MIDI)
- [ ] Mod X / Mod Y par note, reliés au filtre de l'instrument (coupure / résonance, comme le Sampler de FL)
- [ ] Rep : répéter le pas N fois dans sa durée
- [ ] « Pas retirés muets » : un pas éteint garde ses valeurs
- [ ] Onglets correspondants dans le Graph Editor ; porte audio renforcée (projets existants inchangés)

## D. Mixer (`mixer`, `mixer_mixermenu`, `mixer_trackprops`, raccourcis « Mixer »)
- [ ] `S` solo de la piste courante, `Alt+S` solo avec ses envois / retours
- [ ] Clic droit sur Muet = Solo ; `Shift+clic` = verrou ; muet / solo d'un groupe
- [ ] Sélection multiple (`Ctrl+Shift+clic`, `Ctrl+A`) ; les faders de la sélection bougent ensemble
- [ ] `Ctrl+L` relier les canaux choisis à la piste ; `Shift+Ctrl+L` à la suite ; `Alt+L` choisir les canaux reliés
- [ ] Vue « Waves » des vu-mètres `Alt+W`
- [ ] Afficher / cacher l'inspecteur (effets) `Ctrl+Entrée` ; inspecteur à gauche (option)
- [ ] Menu View : lignes entre les pistes, mixer coloré (4 niveaux), noms en haut
- [ ] Séparateurs, groupes de pistes (créer, couleur du groupe), docks gauche / milieu / droite
- [ ] Menu d'un effet : Remplacer ; liste d'effets compacte
- [ ] ⚙ Propriétés de piste : EQ 3 bandes, séparation stéréo, inversion de phase, compensation de latence

## E. Playlist (`playlist`, `playlist_patterns`)
- [ ] Zoom `PgUp` / `PgDn`, zooms rapides `Shift+1`…`5`
- [ ] Marqueurs de temps (ajouter, renommer, boucle entre marqueurs, sauter)
- [ ] Insérer / supprimer du temps (`Ctrl+Inser` / `Ctrl+Suppr`)
- [ ] Panneau Picker (liste des patterns / clips à gauche, glisser dans la Playlist)
- [ ] Menu d'en-tête de piste : taille, verrou, grouper avec la piste au-dessus, couleur de groupe, nom auto
- [ ] Pistes d'instrument (R9) : déposer un instrument sur l'en-tête relie instrument, piste et mixer
- [ ] Menu d'un clip : rendre unique, sélectionner les clips semblables, renommer / colorer, découper
- [ ] Outil Slip `S`
- [ ] Muet / solo de groupe, verrou d'état sur les pistes

## F. Piano roll (`pianoroll`, `pianoroll_menu`, pages d'outils)
- [ ] Touches FL : `Shift+↑/↓` transposer, `Ctrl+↑/↓` octave, `Shift+←/→` décaler, `Ctrl+B` dupliquer,
      `Ctrl+L` legato, `Shift+Q` quantifier les débuts (⚠ `Shift+D` « Discard lengths » est pris par l'outil Dessin)
- [ ] Sélections : au hasard `Shift+R`, inverser `Shift+I`, par couleur `Shift+C`, une sur deux `Shift+O`
- [ ] Outils (boîtes) : Arpeggiate, Chop, Flam, Flip, Limit, Randomize, Scale levels, LFO, Claw machine, Articulate
- [ ] Riff machine, Chord progression (gros outils, à part)
- [ ] Propriétés de note (double-clic) ; zooms `PgUp` / `PgDn`, `Shift+1`…`5` ; marqueurs de temps
- [ ] Vue : styles et étiquettes du clavier, surlignage de la grille, fantômes éditables
- [ ] Gestes « clic maintenu » : copier une note en la tenant, molette = vélocité de la note tenue, coller deux notes
- [ ] ⚙ Couleurs de note (groupes), notes muettes, slide / portamento

## G. Navigateur (`browser`)
- [ ] Résultat suivant / précédent (`F3` / ⚠ `Shift+F3`, car `F2` = renommer dans le fork)
- [ ] Historique d'annulation dans « Current project »
- [ ] Historique de navigation (`Retour arrière`), tout replier (`Ctrl+↑`)
- [ ] « Un seul dossier ouvert à la fois », tri (nom, type, date), afficher les extensions
- [ ] Menu d'un fichier : envoyer au canal choisi, ouvrir dans un nouveau canal, situer le fichier, favori (étoile)

## H. Barre d'outils, fenêtres, touches globales (`toolbar_*`, `menu_view`, `menu_options`, `menu_tools`)
- [ ] Barre d'outils éditable : mode édition, déplacer / cacher les panneaux, séparateurs, boutons plats,
      préréglages, cacher la barre `Ctrl+F11`
- [ ] Grand panneau d'aide déplaçable
- [ ] Panneau Snap global ; panneau Time (mesures ou minutes)
- [ ] `L` pattern / song, `Ctrl+H` arrêter tous les sons, `Ctrl+M` métronome, `Retour arrière` snap aucun / ligne,
      `Entrée` agrandir la Playlist, `Échap` fermer la fenêtre, `F10` réglages MIDI, `F11` infos du projet
- [ ] `Ctrl+F12` fermer les fenêtres non actives, `Shift+F12` aligner les fenêtres d'instruments
- [ ] Project picker `Ctrl+F8`
- [ ] Outils : sélectionner les canaux inutilisés, purger les clips audio inutilisés
- [ ] ⚠ `Ctrl+N` (FL : nouvelle version du projet ; LMMS : nouveau projet), `Alt+1`…`0` (FL : projets récents ;
      fork : panneaux 1–4) : garder les touches LMMS / fork, ajouter les actions FL sans touche

## I. Réglages et thème (`envsettings_general`, `envsettings_themes`)
- [ ] Couleurs clés du thème : sélection, surbrillance, muet, option, pas, vu-mètres, formes d'onde, texte
- [ ] Préréglages de thème (enregistrer), mode clair
- [ ] Niveau d'animations, traits épais, menus transparents
- [ ] Noms des notes : anglais, germanique, solfège (do ré mi)
- [ ] Inverser les boutons du crayon
- [ ] Historique d'annulation : nombre de niveaux, annuler les réglages de potards

## J. ⚙ Plus tard (moteur, gros chantiers)
- [ ] Swing global + swing par canal
- [ ] Notes slide / portamento
- [ ] Notes muettes dans le Piano roll
- [ ] Rendre un pattern en clip audio, consolider une piste
- [ ] Propriétés de piste du mixer (voir D)
