# Guide HJKL (fl-v0.5.0)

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
| `Ctrl+Shift+B` | Navigateur (arbre de gauche) |
| `Ctrl+Alt+L` | Disposition suivante (HJKL, FL classique, Compose, Mix) |
| `Ctrl+Alt+flèches` | Envoyer le panneau actif à gauche / droite / haut / bas de la Playlist |
| `Ctrl+Shift+L` | Remettre la disposition en ordre |
| `Ctrl+,` | Settings |
| `F1` | Astuces |
| `F11` | Plein écran |

Note GNOME : `Ctrl+Super` (cahier des charges) est pris par le bureau, d'où `Ctrl+Alt`.

## Outils (Piano Roll)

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
