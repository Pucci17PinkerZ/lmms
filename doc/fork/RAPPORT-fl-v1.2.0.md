# Rapport des changements — fl-v1.2.0

Date : 2026-12-14. Branche de travail `fl-v1.2` (partie de fl-v1.1.0). Base : le texte du manuel FL
(`channelrack`, `stepsequencer_advancedfilltool`, `menu_patterns`, raccourcis « Channel Rack »).
Demande de Pucci : faire l'inventaire de tout ce qui reste (`doc/fork/RESTE-A-FAIRE.md`), puis produire.

## 1. En bref

Le Channel Rack (Pattern Editor) se comporte maintenant comme celui de FL : on allume les pas au clic
gauche, on les éteint au clic droit, on choisit les canaux avec le sélecteur, on écoute un canal avec
`Ctrl+clic`, et deux menus FL sont là (celui du rack et celui du canal), avec le tri, la transposition,
les pistes de mixer libres et le remplissage euclidien. Le menu Patterns rejoint la barre de menus.
Un plantage de LMMS lui-même (nouveau projet) est corrigé.

## 2. Conformité au manuel

| Point du manuel | État | Remarque |
|---|---|---|
| Pas : clic gauche allume, clic droit éteint | Oui | réglage « deux boutons » (coupé = LMMS) |
| Glisser sur les pas | Oui | une annulation par geste |
| Copier / couper / coller les pas | Oui | `Ctrl+C` / `Ctrl+X` / `Ctrl+V`, canaux choisis ou canal courant |
| Décaler les pas (`Shift+Ctrl+←/→`) | Oui | |
| Sélecteur : clic, clic droit, glisser, double-clic | Oui | le voyant d'activité, bord allumé = choisi |
| `Ctrl+clic` sur le bouton de canal = écouter | Oui | la sélection n'est plus au `Ctrl+clic` |
| `↑` / `↓`, `Shift+↑/↓` | Oui | |
| `Shift+molette` = déplacer les canaux | Oui | sur le nom |
| `Alt+Suppr`, `Alt+G` | Oui | |
| `1`…`0` muet, `Ctrl+1`…`0` solo | Partiel | muet oui ; solo : touches prises par LMMS |
| Muet : `Ctrl+clic` solo, `Alt+clic` groupe, clic droit Solo | Oui | |
| Muet : `Shift+clic` verrou | Non | changerait le solo de LMMS |
| Menu du rack : Add one, inutilisés, cloner, supprimer, déplacer | Oui | |
| Menu du rack : trier (couleur, nom, piste, type) | Oui | |
| Menu du rack : couper / rétablir, transposer, `Ctrl+L` | Oui | `Ctrl+L` : première piste de mixer libre, sinon une nouvelle |
| Menu du rack : zip / unzip | Non | |
| Menu du canal : Insert, Replace, Clone, Delete, Cut / Copy / Paste, Rotate | Oui | |
| Advanced fill : anneau, rotation, Manual / Fill every / Euclidean, longueur, nombre, Dice, Solo, Reset, All | Oui | |
| Menu Patterns : premier / suivant vide, insérer, déplacer, supprimer, couleur, transposer, sélectionner, séparer | Oui | `Ctrl+4` pris par LMMS |
| Menu Patterns : temps de mesure, rendu audio | Non | moteur (section J) |

## 3. Correction d'un bug de LMMS

`InstrumentTrack` garde un pointeur statique vers la piste qui reçoit l'entrée MIDI automatique. Sans
périphérique MIDI, ce pointeur n'était pas remis à zéro quand la piste était détruite ; la piste
suivante l'appelait (fonction d'une piste morte) : plantage au hasard sur `Ctrl+N` (4 fois sur 7 à 2 fois
sur 5 selon les versions). Trouvé avec un traceur de plantage préchargé (`LMMS_UI_PRELOAD`), gdb le
masquait. Test `InstrumentTrackLifetimeTest` : échoue sans la correction, passe avec ; scénario 5 / 5.

## 4. Portes de qualité

| Porte | Résultat |
|---|---|
| Build | OK, 0 avertissement hors bibliothèques importées |
| Tests unitaires | 14/14 (nouveaux : StepEdit, StepFill, PatternCommands, InstrumentTrackLifetime) |
| Thème | à jour, `lint_theme.py` 0 FAIL (5 avertissements déjà présents) |
| Audio | deux démos rendues 2 fois : identiques octet par octet à fl-v1.1.0 |
| Scénarios | 17 scénarios, 83 captures, `fixes` sans plantage |

## 5. Fichiers ajoutés

| Fichier | Rôle |
|---|---|
| `StepPainter` | gestes FL sur les pas |
| `StepEdit` | copier / couper / coller / rotation des pas et des notes |
| `ChannelSelector` | le voyant sélecteur |
| `ChannelCommands` | commandes de canaux partagées |
| `MuteGestures` | gestes FL sur Muet |
| `ChannelRackTools` | menu du rack, tri, transposer, pistes libres |
| `StepFill`, `StepRing`, `AdvancedFillDialog` | remplissage avancé |
| `PatternCommands` | menu Patterns |

## 6. Suite

`doc/fork/RESTE-A-FAIRE.md` : fl-v1.3 = notes FL dans le moteur (Release, Mod X, Mod Y, Rep), puis le
mixer complet, la Playlist, le Piano roll, le navigateur et la barre d'outils.
