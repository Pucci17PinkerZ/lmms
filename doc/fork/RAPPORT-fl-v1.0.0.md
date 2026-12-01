# Rapport des changements — fl-v1.0.0

Date : 2026-12-01. Branche `flstudio` (Pucci17PinkerZ/lmms). Base : le manuel en ligne de
FL Studio, résumé en 13 règles dans `doc/fork/FL-REFERENCE.md`. Méthode : `doc/fork/METHOD.md`.

## 1. En bref

fl-v1.0.0 applique au fork les règles d'interface du manuel FL :
- les **mêmes gestes partout** (potards, outils, lettres) ;
- un **Pattern Editor de niveau Channel Rack** (sélection, actions groupées, groupes) ;
- les instruments **reliés** à leur canal de mixer ;
- une **catégorie Projet** dans le navigateur ;
- les **touches F de FL** ;
- des réglages de **thème A/B** et un mode **haute visibilité**.

Chaque fonction a un scénario rejouable (`tools/ui/scenario.sh`, 24 captures).

## 2. Conformité au manuel, point par point

Légende : **Oui** = fait et vérifié à l'écran · **Partiel** = une partie · **Non** = pas fait.

### R1 — Tout s'explique au survol
| Point du manuel | État | Preuve / remarque |
|---|---|---|
| Hint bar : nom + valeur pendant le réglage | Oui | scénario `gestures` |
| Hint bar : actions possibles (clic droit, automatisable…) | Oui | 3e ligne « Right-click menu, Alt+click reset, Ctrl+drag link » |
| Grand panneau de hint déplaçable | Non | Une seule hint bar dans la barre du haut |

### R2 — Un même geste partout
| Point | État | Preuve / remarque |
|---|---|---|
| Glisser = régler ; `Ctrl` = fin | Oui | `Ctrl` ou `Shift` (LMMS) pendant le glisser |
| `Alt+clic` / clic du milieu = défaut | Oui | scénario `gestures` (1 → 2 → 1) |
| Clic droit = menu (taper une valeur, automatisation) | Oui | Déjà dans LMMS |
| `Shift` = pas d'aimantation | Non | Dans LMMS, `Shift` sert déjà au réglage fin ; gardé |
| Éditeurs : clic droit = effacer | Partiel | Piano Roll oui (LMMS) ; Playlist : clic droit = menu LMMS gardé, gomme `D` à la place |
| `Alt` pendant un glissé = sans grille | Oui | Déjà dans LMMS (Playlist, Piano Roll) |

### R3 — Un menu par fenêtre au même endroit
| Point | État | Remarque |
|---|---|---|
| Icône menu en haut à gauche de chaque fenêtre | Partiel | Chaque zone de panneaux a son menu d'onglets ; pas de menu propre unifié par éditeur |

### R4 — Mêmes outils, mêmes lettres
| Point | État | Preuve / remarque |
|---|---|---|
| Interrupteur clavier = piano (`Ctrl+T`) | Oui | Bouton en haut à droite + message |
| `P B D T C E Z Y` dans Playlist et Piano Roll | Oui | `T` (muet) : Playlist seulement, les notes LMMS n'ont pas d'état muet |
| Pinceau (répète en glissant) | Oui | Playlist (clips) + Piano Roll (notes), scénarios `tools_*` |
| Gomme / Muet, au clic et en glissant sur plusieurs | Oui | scénario `audit` (2 clips effacés d'un geste) |
| Menu d'outils sous la souris (milieu + droit) | Oui | scénario `audit` |
| Outil Slip (`S`) | Non | Pas de mode équivalent dans LMMS |

### R5 — Touches fixes des fenêtres
| Point | État | Remarque |
|---|---|---|
| `F5` `F6` `F7` `F9` en bascule | Oui | + `Alt+1..4` et boutons `[1]–[4]` |
| `F8` sélecteur de plugins | Oui | Instruments, ajoutés au Pattern Editor |
| `Alt+F8` navigateur | Oui | (ancienne touche `Ctrl+Shift+B` remplacée) |
| `F12` tout fermer / `Alt+F12` plugins | Oui | scénario `audit` |
| `Ctrl+Shift+H` re-ranger | Oui | `Ctrl+Shift+L` gardé en plus |
| Glisser sur un bouton de fenêtre = l'amener devant | Oui | Boutons `[1]–[4]` |

### R6 — Dispositions et fenêtres détachées
| Point | État | Remarque |
|---|---|---|
| Préréglages de disposition | Oui | HJKL, FL classique, Compose, Mix |
| Disposition personnalisée | Oui | « My layout » |
| Fenêtres détachées (autre écran) | Oui | Panneaux flottants (glisser l'onglet hors de la fenêtre) |
| Aimantation des fenêtres entre elles | Partiel | Les panneaux s'ancrent ; pas d'aimantation des fenêtres de plugins |

### R7 — Patterns rapides
| Point | État | Preuve |
|---|---|---|
| `+` / `−` pattern suivant / précédent | Oui | Déjà dans LMMS (Pattern Editor) |
| `F4` nouveau pattern vide (avec nom) | Oui | scénario mode classique |
| `F2` renommer, `F2` encore = couleur suivante | Oui | scénario `channel_rack` (« Drums A », orange) |
| `Alt+C` cloner | Oui | |
| Nom + couleur repris sur les clips | Oui | |

### R8 — Channel Rack
| Point | État | Remarque |
|---|---|---|
| Bouton `+` en bas (ajouter un instrument) | Oui | Depuis fl-v0.5.0 |
| Sélection de canaux (LED) | Oui | `Ctrl+clic` / `Shift+clic` sur le nom, barre verte |
| Actions groupées : cloner, supprimer, monter/descendre | Oui | Bouton **Selection**, `Alt+haut/bas` |
| Colorer la sélection (dégradé, aléatoire) | Oui | |
| Groupes de canaux + filtre `PgUp`/`PgDn` | Oui | scénario `channel_groups` ; sauvé dans le projet |
| Compacter (« zip ») | Non | |
| Éditeur de valeurs par pas (vélocité, pan…) sous les pas | Non | LMMS le fait dans le Piano Roll |
| Router vers le mixer | Oui | Déjà dans LMMS (menu de piste) |

### R9 — Instrument ↔ piste ↔ mixer
| Point | État | Remarque |
|---|---|---|
| Nom / couleur propagés au mixer | Oui | scénario `project_browser` (canal Kick coloré) |
| Instrument = piste de playlist | Oui | C'est déjà le cas dans LMMS (une piste d'instrument porte ses clips) |
| Ouvrir l'instrument depuis l'en-tête | Oui | Clic sur le nom (LMMS) |

### R10 — Navigateur
| Point | État | Remarque |
|---|---|---|
| Onglet projet en cours | Oui | Catégorie « Current project » |
| Favoris | Oui | « My Favorites » de LMMS |
| Recherche `Ctrl+F` | Oui | scénario `audit` |
| `F3` résultat suivant, historique d'annulation dans le navigateur | Non | |
| Ancrable / détachable | Oui | Panneau |

### R11 — Mixer
| Point | État | Remarque |
|---|---|---|
| `F2` renommer, couleurs | Oui | LMMS + lien couleur |
| Solo `Ctrl+clic` sur Muet | Oui | Le bouton solo de LMMS reste |
| Réordonner `Alt+flèches` | Partiel | LMMS : menu du canal |
| Tailles d'affichage (compact → grand) | Non | |

### R12 — Thème
| Point | État | Remarque |
|---|---|---|
| Teinte, saturation, luminosité, contraste | Oui | scénario `comfort` |
| Comparaison A / B | Oui | |
| Préréglages de thème | Oui | Palettes |
| Couleurs clés séparées (pas pairs/impairs, vu-mètres) | Partiel | Dans la palette (fichier), pas encore de sélecteur dédié |

### R13 — Confort
| Point | État | Remarque |
|---|---|---|
| Échelle de l'interface | Oui | Globale + texte par zone |
| Haute visibilité | Oui | scénario `comfort` |
| Fenêtre d'accueil | Oui | Depuis fl-v0.5.0 |
| Niveau d'animations | Non | |
| Barre d'outils éditable | Non | |

**Bilan** : sur 60 points du manuel, **46 faits**, **5 partiels**, **9 non faits**. Les points
non faits demandent soit des modes qui n'existent pas dans LMMS (Slip, notes muettes), soit des
chantiers à part (barre d'outils éditable, éditeur de valeurs par pas, tailles du mixer).

## 3. Portes de qualité

| Porte | Résultat |
|---|---|
| Build | OK, 0 erreur |
| Tests unitaires | 8/8 |
| Thème | `build_theme.py --check` à jour, `lint_theme.py` 0 FAIL (5 avertissements déjà présents) |
| Scénarios écran | 24 captures, toutes vérifiées |
| Mode classique (sans panneaux, thème `default`) | Démarre, F4 et Ctrl+T marchent |
| Persistance | Disposition et réglages retrouvés après redémarrage |
| Rendu audio | Voir ci-dessous |

**Rendu audio.** La démo boom bap ne sort pas toujours identique à l'octet près :
- sur 6 rendus avec fl-v1.0.0, 2 diffèrent de la référence ;
- sur 6 rendus avec **fl-v0.5.0**, compilé exprès pour vérifier, 2 diffèrent aussi.

L'écart porte sur quelques dizaines de trames, à un endroit différent à chaque fois. C'est une
variation du moteur LMMS (ordre des threads), **présente avant cette version**, et non une
modification du son. fl-v1.0.0 ne touche pas au moteur audio. La seule modification du cœur
est un attribut optionnel `flgroup` sur les pistes.

## 4. Fichiers principaux ajoutés

| Fichier | Rôle |
|---|---|
| `KeyboardMode` | Interrupteur clavier = piano (`Ctrl+T`) |
| `EditToolStrip` (étendu) | Lettres FL, menu d'outils sous la souris |
| `ClipBrush` | Gomme / Muet en glissant sur plusieurs clips |
| `PatternRenameDialog` | `F2` nom + cycle de couleur |
| `TrackSelection` | Sélection de pistes du Pattern Editor |
| `ChannelGroups` | Groupes de canaux et filtre |
| `MixerLink` | Couleur / nom instrument → canal de mixer |
| `ProjectBrowser` | Catégorie « Current project » |
| `ThemeBuilder` (étendu) | Teinte / saturation / luminosité / contraste, A/B |
| `UiScale` (étendu) | Haute visibilité |
| `tools/ui/scenario.sh` | Scénarios rejouables avec captures |
| `doc/fork/METHOD.md` | Méthode de travail |

## 5. Ce qui reste (proposition fl-v1.1)

1. Barre d'outils éditable (déplacer / masquer les blocs, préréglages).
2. Éditeur de valeurs par pas sous les pas du Pattern Editor (vélocité, pan, hauteur).
3. Mixer : tailles d'affichage, réordonner avec `Alt+flèches`.
4. Navigateur : historique d'annulation, `F3` résultat suivant.
5. Niveau d'animations, grand panneau de hint déplaçable, menu unifié par éditeur.
6. Sélecteur dédié pour les couleurs clés du thème (pas pairs/impairs, vu-mètres).
