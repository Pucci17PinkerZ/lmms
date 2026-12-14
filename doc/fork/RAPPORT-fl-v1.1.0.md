# Rapport des changements — fl-v1.1.0

Date : 2026-12-13. Branche de travail `fl-v1.1` (partie de `flstudio` = fl-v1.0.0), pas encore
poussée. Base : le texte du manuel FL Studio (`~/fl-manual/txt/` : `channelrack`, `mixer`,
`mixer_mixermenu`), les règles R1–R13 de `doc/fork/FL-REFERENCE.md`, la méthode `doc/fork/METHOD.md`.

## 1. En bref

Scope choisi par Pucci : **relire la v1.0**, puis le **Graph Editor** (valeurs par pas) et les
**tailles du mixer** / déplacement des pistes, « le plus proche possible de FL, en suivant le manuel ».

- 11 bugs corrigés : 10 trouvés en relisant la v1.0, 1 trouvé en livrant cette version.
- **Graph Editor** sous la piste choisie du Pattern Editor, avec les gestes du manuel.
- **Menu du canal** au clic droit sur le nom (comme le bouton de canal de FL).
- **Mixer** : 8 vues (Compact → Extra large, + Alt), effets listés sous les pistes, déplacements
  `Alt` / `Shift` + flèches et `Shift+molette`, menu Mixer.
- Le son ne change pas : rendus des deux démos identiques octet par octet à fl-v1.0.0.

## 2. Relecture de fl-v1.0.0

Relu : le diff fl-v0.4.0..fl-v1.0.0, hors bibliothèque ADS importée (87 fichiers, 7 500 lignes).
Chaque bug a été confirmé dans le code avant d'être corrigé, puis vérifié (test ou scénario `fixes`).

| # | Bug | Effet pour l'utilisateur | Preuve de la correction |
|---|---|---|---|
| 1 | `Alt+clic` sur potard / fader commençait aussi un glisser | la valeur sautait ailleurs si la souris bougeait | scénario `fixes` (fader reste au défaut) |
| 2 | Outil Pinceau du Piano Roll absent du `switch` d'icônes | pas d'icône sous le curseur, avertissement de compilation | build sans avertissement |
| 3 | Fenêtre `F2`/`F4` gardait un pointeur brut sur la piste | plantage si on valide après un nouveau projet | scénario `fixes` |
| 4 | Monter / descendre la sélection au bord | l'ordre des pistes sélectionnées s'inversait | scénario `fixes` |
| 5 | Filtre de groupe : les pistes cachées comptaient dans la hauteur | glisser une piste la mettait au mauvais endroit, clignotement | scénario `fixes` |
| 6 | Preset : `flgroup` enregistré et relu | charger un preset vidait ou changeait le groupe | test `ChannelGroupTest` |
| 7 | Taille de l'interface lue dans `~/.lmmsrc.xml` seulement | réglage ignoré en build de dev ou en portable | relu (même ordre que ConfigManager) |
| 8 | Relâcher une touche ignoré quand `Ctrl+T` est coupé | note bloquée si on coupe le clavier-piano en jouant | relu |
| 9 | Vérification « Playlist au centre » jamais vraie | Playlist replacée puis re-agrandie au chargement | relu |
| 10 | Curseurs du thème appliqués seulement au relâché | clavier, molette, clic sur le rail sans effet | relu |
| 11 | (trouvé en livraison) fermeture de la fenêtre `F4` pendant la destruction du projet | **plantage** sur `Ctrl+N` > Discard (4 fois sur 7) | 5 sur 5 sans plantage, puis suite complète |

Aussi : clic droit = effacer avec le Pinceau du Piano Roll (règle R2), constructeur ADS non
obsolète, écran virtuel configurable pour les scénarios (`LMMS_UI_DISPLAY`), option `LMMS_UI_GDB`.

## 3. Graph Editor — conformité au manuel (Channel Rack §6, §9, §13)

| Point du manuel | État | Remarque |
|---|---|---|
| Ouvrir avec `Ctrl+K` | Oui | modifiable dans Settings, dans la palette `Ctrl+Tab` |
| Bouton « Graph editor » en haut du Channel Rack | Oui | barre du Pattern Editor, s'allume quand il est ouvert |
| Menu du bouton de canal > Graph editor | Oui | clic droit sur le nom (menu du canal) |
| Sous le canal choisi, suit la sélection | Oui | clic sur un autre nom : il le suit |
| Onglet Note | Oui | hauteur de chaque pas, noms comme le Piano Roll (A4 = 69) |
| Onglet Velocity | Oui | 0–200 % (échelle LMMS, 100 % par défaut) |
| Onglet Pan | Oui | depuis la ligne du milieu |
| Onglet Fine pitch (± 100 cents) | Oui | désaccord de la note ; une courbe de pitch bend est décalée en bloc |
| Onglet Shift (100 % = 99 % d'un pas) | Oui | 12 crans (résolution LMMS) ; le pas reste son pas |
| Onglets Release, Mod X, Mod Y, Rep | Non | données absentes des notes LMMS (moteur) |
| Glisser une colonne = régler | Oui | les colonnes traversées suivent la souris |
| `Ctrl` : les autres colonnes suivent | Oui | en proportion (vélocité, pan, fine pitch, shift) ; transposées (note) |
| Clic droit glissé = rampe interpolée | Oui | ligne pointillée pendant le geste |
| `Alt+clic` (ou glisser) = valeur par défaut | Oui | |
| Option « Mute removed steps » | Non | pas d'état muet pour les notes LMMS |
| Une annulation par geste | Oui | `Ctrl+Z` |
| Barre d'aide (R1) | Oui | onglet, pas survolé et sa valeur, gestes |
| Menu du canal : Piano roll, Rename, Fill each 2 / 4 / 8 steps | Oui | le double-clic renomme toujours |

## 4. Mixer — conformité au manuel (Mixer, Mixer menu > Layout)

| Point du manuel | État | Remarque |
|---|---|---|
| « 8 view modes, from Compact to Extra large » | Oui | Compact, Wide, Extra wide, Extra large, chacune + Alt ; noms exacts non donnés par le texte |
| « The Alt views place mixer track names under the Peak Meters » | Oui | nom sous le fader et son vu-mètre |
| Extra large : effets utilisés par piste | Oui | aussi en Extra wide (les deux pages du manuel le disent) |
| Clic sur un effet de la liste = l'ouvrir | Oui | |
| Clic droit sur un emplacement vide = ajouter | Oui | sélecteur d'effets de LMMS (le clic gauche aussi) |
| Clic droit sur un effet : monter / descendre, remplacer | Partiel | monter, descendre, supprimer ; pas de « remplacer » |
| Réordonner : `Alt+←/→` | Oui | existait dans LMMS (non signalé dans le rapport v1.0) |
| Réordonner : `Shift+molette` sur la piste | Oui | sauf sur le fader et le potard d'envoi (ils gardent leur molette) |
| Menu Layout : Move left / right (`Shift+←/→`) | Oui | aussi dans le menu Mixer |
| Menu de la fenêtre (R3) | Oui | barre de titre du panneau (mode panneaux), en haut à gauche (fenêtre classique) |
| Vue gardée | Oui | réglage utilisateur `ui/mixerlayout` |

## 5. Portes de qualité

| Porte | Résultat |
|---|---|
| Build | OK, 0 erreur, 0 avertissement hors bibliothèques importées |
| Tests unitaires | 10/10 (nouveaux : `ChannelGroupTest`, `StepPropertiesTest`) |
| Thème | `build_theme.py --check` à jour, `lint_theme.py` 0 FAIL (les 5 avertissements déjà présents) |
| Audio | démos boom bap et trap rendues 2 fois : **identiques à fl-v1.0.0 octet par octet** (fl-v1.0.0 compilée à part) ; fl-v1.0.0 contre elle-même diffère de 196 octets sur un rendu, la variation connue du moteur |
| Scénarios écran | 11 scénarios, 59 captures, toutes regardées (dont `fixes`, `graph_editor`, `mixer`) |
| Mode classique | `docking=0` + thème `default` : démarre, mixer (menu en haut à gauche), Pattern Editor (bouton Graph Editor) |
| Persistance | vue du mixer retrouvée au démarrage ; valeurs par pas retrouvées après enregistrement (test) |

## 6. Fichiers principaux ajoutés

| Fichier | Rôle |
|---|---|
| `StepProperties` | valeurs par pas (lecture, écriture, textes), sans interface |
| `GraphGesture` | gestes du manuel sur les valeurs (tracer, tout suit, rampe, défaut) |
| `GraphBars` | dessin des barres, souris, barre d'aide |
| `GraphEditor` | panneau sous la piste : onglets, suit la piste et le pattern |
| `ChannelMenu` | menu du canal au clic droit |
| `MixerLayout` | les 8 vues (données) et leur réglage |
| `MixerChannelViewFL` | vues et `Shift+molette` sur une piste du mixer |
| `MixerFxList` | effets listés sous une piste |
| `MixerMenuButton` | menu Mixer |

## 7. Écarts et questions

Écarts : voir `doc/fork/ROADMAP.md`, section « Écarts fl-v1.1.0 ».

Décisions de Pucci en fin de session (2026-12-14) : fusionner dans `flstudio` avec le tag
`fl-v1.1.0` ; garder le menu du canal au clic droit ; prévoir un chantier moteur pour Release,
Mod X, Mod Y et Rep (section « Suite » du ROADMAP).
