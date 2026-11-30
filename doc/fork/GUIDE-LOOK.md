# Changer le look du fork en 3 minutes

Tout le look du thème `flstudio` part d'**un seul fichier** :
`lmms/data/themes/flstudio/palette.ini` (environ 25 couleurs nommées).

## 1. Changer une couleur

1. Ouvre `palette.ini`, change une valeur. Exemple, accent orange :
   ```
   accent      = #ff7a1a
   ```
2. Régénère :
   ```bash
   cd ~/fl-studio-fork/lmms
   python3 data/themes/build_theme.py data/themes/flstudio
   ```
3. Relance LMMS. Pas besoin de recompiler.

## 2. Essayer une palette entière

Des palettes toutes prêtes sont dans `data/themes/flstudio/palettes/` :

| Fichier | Look |
|---|---|
| `fl-default.ini` | anthracite + vert FL (copie de palette.ini) |
| `midnight.ini` | bleu nuit + accent menthe |

```bash
python3 data/themes/build_theme.py data/themes/flstudio --palette palettes/midnight.ini
# revenir au look FL :
python3 data/themes/build_theme.py data/themes/flstudio
```

Pour créer la tienne : copie `palettes/fl-default.ini` en `palettes/ma-palette.ini`,
change les couleurs, lance avec `--palette palettes/ma-palette.ini`. Pour l'adopter
pour de bon : copie-la sur `palette.ini`.

## 3. Ce que chaque couleur pilote

| Nom | Où ça se voit |
|---|---|
| `bg`, `bg_light`, `bg_dark`, `bg_editor` | fonds des fenêtres, barre du haut, menus |
| `bevel_light`, `bevel_dark` | relief 1 px (arête claire / sombre) |
| `text`, `text_dim` | textes |
| `accent`, `accent_glow`, `tab_selected` | sélection, steps, notes, arcs des knobs, onglet actif |
| `lcd_on`, `lcd_bg` | chiffres des afficheurs LCD |
| `meter_ok/warn/clip` | vu-mètres |
| `grid_dark`, `grid_light`, `grid_bar` | grille playlist + piano roll |
| `note_selected` | notes sélectionnées (piano roll) |
| `clip_pattern`, `clip_automation`, `clip_sample` | clips de la playlist |
| `record` | playhead en enregistrement, ligne de coupe |
| `key_white`, `key_white_shade` | touches blanches du piano roll |

## 4. Vérifier son thème

```bash
python3 data/themes/lint_theme.py data/themes/flstudio
```
Il signale les textes peu lisibles (contraste), les couleurs écrites en dur, les
tailles hors grille. 0 FAIL = OK. Méthode complète : `doc/fork/UI-METHOD.md`.

## 5. Aller plus loin

- **Règles** (tailles, bordures, quelle couleur va où) : `style.css.in`.
  Une couleur s'écrit `{{nom}}`, ou `rgba({{nom:rgb}}, 120)` pour la transparence.
- **Ne jamais éditer** `style.css`, `fader_knob.svg`, `main_slider.svg` : ils sont
  regénérés (en-tête "GENERATED FILE").
- **Grille** : `qproperty-barsPerShade` (style.css.in, bloc TrackContentWidget) =
  nombre de mesures par bande d'alternance (1 = une mesure sur deux).
- **Disposition** : réglages en tête de `src/gui/FlLayout.cpp` (recompiler).
- **LCD** : épaisseur/marges dans `buildSevenSeg()` de `src/gui/widgets/LcdWidget.cpp`
  (recompiler).

## Limites connues

- Les **steps** du Pattern Editor (`step_btn_*.png`), les icônes et la jauge CPU
  sont des PNG : ils ne suivent pas la palette (ils restent verts / rouges).

## Raccourcis FL ajoutés

| Touche | Action |
|---|---|
| F5 | Playlist (Song Editor). Dans le navigateur de fichiers : rafraîchir |
| F6 | Pattern Editor (channel rack) |
| F7 | Piano Roll |
| F9 | Mixer |
| Ctrl+Shift+L | Ranger les fenêtres façon FL |
