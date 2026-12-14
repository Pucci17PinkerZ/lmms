# Guide des touches (fl-v1.1.0)

Ce qui change à l'écran, et les touches. Tout se modifie dans **Settings > Keyboard shortcuts**.

## L'écran (disposition HJKL)

```text
+-----------------------------------------------------------------------+
| File | Edit | View | Settings | Tools | Help              [1][2][3][4] |
+---------------+-----------------------------------+-------------------+
| Browser       |                                   | Pattern | Piano   |
|  > Instruments|        Playlist (Song Editor)     |  Roll | Automation|
|  v Samples    |                                   |                   |
|    > drums    |                                   |                   |
|  > Presets    +-----------------------------------+-------------------+
|  > Home       | Mixer                                                 |
+---------------+-------------------------------------------------------+
```

- Glisser un onglet pour déplacer un panneau ; le lâcher hors de la fenêtre le rend flottant.
- Fermer un onglet le cache seulement : les touches ci-dessous le font revenir.
- La disposition est gardée à la fermeture de LMMS.

## Touches

| Touche | Action |
|---|---|
| `Ctrl+Tab` | Palette de commandes (chercher et lancer n'importe quelle action) |
| `Alt+1` `Alt+2` `Alt+3` `Alt+4` | Pattern Editor, Piano Roll, Mixer, Song Editor (visible : cache ; caché : montre) |
| `F5` `F6` `F7` `F9` | Playlist, Pattern Editor, Piano Roll, Mixer (touches FL) |
| `Ctrl+1` ... `Ctrl+7` | Fenêtres LMMS (comme avant) |
| `Alt+F8` | Navigateur (arbre de gauche) |
| `Ctrl+F` | Chercher dans le navigateur |
| `Ctrl+Alt+L` | Disposition suivante (HJKL, FL classique, Compose, Mix) |
| `Ctrl+Alt+flèches` | Envoyer le panneau actif à gauche / droite / haut / bas de la Playlist |
| `Ctrl+Shift+H` | Remettre la disposition en ordre (ancienne touche `Ctrl+Shift+L` gardée) |
| `Ctrl+,` | Settings |
| `F1` | Astuces |
| `F11` | Plein écran |
| `Ctrl+T` | Clavier = piano (allumé) / lettres = outils (éteint) |
| `F4` | Nouveau pattern vide (avec son nom) |
| `F2` | Renommer le pattern ; `F2` encore = couleur suivante (dans le Mixer : renommer le canal) |
| `Alt+C` | Cloner le pattern |
| `F8` | Ajouter un instrument (liste sous la souris) |
| `Ctrl+K` | Graph Editor (valeurs par pas) sous la piste choisie du Pattern Editor ; encore = fermer |
| `F12` | Fermer toutes les fenêtres (la Playlist reste) |
| `Alt+F12` | Fermer les fenêtres de plugins |

Note GNOME : `Ctrl+Super` (cahier des charges) est pris par le bureau, d'où `Ctrl+Alt`.

## Lettres-outils (clavier = piano éteint, `Ctrl+T`)

Dans la Playlist et le Piano Roll, comme FL : `P` dessin, `B` pinceau, `D` gomme,
`T` muet (Playlist), `C` ciseaux, `E` sélection, `Z` zoom, `Y` lecture.
Gomme et Muet : cliquer un clip, ou glisser sur plusieurs. Clic milieu + clic droit
ensemble : menu des outils sous la souris. Mixer : `Ctrl+clic` sur Muet = solo.

## Gestes (potards, faders)

Glisser ; `Ctrl` ou `Shift` = fin ; `Alt+clic` ou clic du milieu = défaut ; clic droit = menu ;
`Ctrl+glisser` = lier / automatiser ; double-clic = taper une valeur. La hint bar les rappelle.

## Pattern Editor : sélection et groupes

`Ctrl+clic` sur un nom = sélectionner (barre verte), `Shift+clic` = plage. Bouton **Selection** :
cloner, supprimer, monter / descendre (`Alt+haut/bas`), colorer, grouper. Liste **Group** ou
`PgUp` / `PgDn` : n'afficher qu'un groupe.

**Clic droit sur un nom** : menu du canal (Piano roll, Graph editor, Rename, Fill each 2 / 4 / 8 steps).
Double-clic : renommer.

## Pattern Editor : Graph Editor (`Ctrl+K`)

Sous la piste choisie (cliquer un autre nom : il le suit). Onglets **Note**, **Velocity**, **Pan**,
**Fine pitch** (± 100 cents), **Shift** (retard dans le pas). Glisser = régler ; `Ctrl+glisser` = toutes
les barres suivent ; clic droit glissé = rampe ; `Alt+clic` ou `Alt+glisser` = valeur par défaut ;
molette = le plus petit pas. `Ctrl+Z` annule le geste entier.

## Mixer : vues et déplacements

Menu **Mixer** (icône ≡ dans la barre de titre du panneau Mixer) > **Layout** : Compact, Wide, Extra wide, Extra large, et
leurs vues **Alt** (noms sous les faders). En Extra wide / Extra large, les effets de chaque piste sont
listés dessous : clic = ouvrir, clic droit = monter / descendre / supprimer, « + » = ajouter.
Déplacer la piste choisie : `Alt+←/→`, `Shift+←/→`, ou `Shift+molette` sur la piste (pas sur le fader :
il garde sa molette).

## Outils (Piano Roll, touches LMMS)

| Touche | Outil |
|---|---|
| `Shift+D` | Dessin |
| `Shift+E` | Gomme |
| `Shift+S` | Sélection |
| `Shift+K` | Ciseaux (couper des notes) |
| `Shift+T` | Pitch bend |
| `Shift+J` | Strum |

La colonne d'outils à gauche du Piano Roll et de la Playlist montre l'outil actif.

## Pattern Editor

- **+** sous les pistes : ajouter un instrument (ou une piste sample / automation).
- **−** : retirer une piste (confirmation, comme le menu de piste).
- Pastille à côté du nom du pattern : sa couleur (12 couleurs rapides, autre, aucune).
  Chaque nouveau pattern prend la couleur suivante.

## Settings

- **Theme** : palettes du thème `flstudio` (couleurs tout de suite, icônes au prochain démarrage).
- **Interface size** : taille globale (au prochain démarrage) et texte par zone (tout de suite).
- **Knobs and faders** : Thème / Plat / Arc fin / Vintage, et Thème / Plat / Console.
- **Layout** : les 4 dispositions, et le mode classique (sans panneaux) au redémarrage.
