# Méthode UI du fork (adaptée de unslop, pour une DAW native Qt)

Sources étudiées (2026-11-30) et ce qu'on en garde :

| Source | Verdict | Gardé |
|---|---|---|
| [heydamir/unslop](https://github.com/heydamir/unslop) (CC BY 4.0) | **la base** | audit -> direction -> passes ordonnées -> checklist -> "template check", 3 rendus max |
| [Leonxlnx/taste-skill](https://github.com/Leonxlnx/taste-skill) (MIT) | sites marketing | l'idée d'un **gate automatique** qui bloque tant qu'il reste des FAIL |
| [Anthropic, frontend-design](https://claude.com/blog/improving-frontend-design-through-skills) | web | le diagnostic "convergence vers les défauts" ; PAS les dégradés d'ambiance ni les graisses extrêmes (mauvais pour un outil dense) |
| qt-styling (l3digitalnet), samber/deslop | illisible / 403 | rien |

Méthode inspirée de unslop par Damir Sokolovsky (CC BY 4.0), réécrite pour Qt.

### Boucle 2 : autres types de sources (2026-11-30)

| Source | Type | Gardé |
|---|---|---|
| Mycroft, Reiss, Stockman, *ICMEM 2015* / *SMC 2016* | étude HCI (mixage) | une valeur se lit mieux en longueur/position qu'en angle : les niveaux restent sur des faders, et toute valeur doit être lisible en texte (hint bar) |
| Okabe-Ito, guides data-viz accessibles, Allen & Heath SQ (mètres éditables) | accessibilité | ne jamais coder une info par la seule couleur ; rouge/vert -> magenta + écart de luminosité ; tester en simulation (protan/deutan/tritan) |
| Manuel FL Studio (Hint Bar, toolbar panels) | produit | **hint bar** : nom + valeur du contrôle survolé, même tooltips coupées -> devient la signature avec le LCD |


## 1. Direction (5 lignes, à relire avant chaque passe)

- **Produit** : DAW pour faire des beats (rap, boom bap, trap), sessions longues.
- **Caractère** : dense, chaud, tactile. (Interdits : clean, modern, sleek, minimal, premium.)
- **Monde** : un studio la nuit, du matériel en rack, une console : graphite, LEDs, afficheurs.
- **Moments** (là où va la couleur) : steps, notes, vu-mètres, playhead, LCD. Le reste (chrome) reste neutre.
- **Signature** : le LCD vert 7 segments, et la hint bar qui parle dans le même vert.

## 2. Les passes (dans cet ordre, chacune sur tout l'écran)

1. **Espacement** : grille 2/4 px (1 px = hairline). Même chose = même taille. Moins
   d'espace dans un groupe qu'entre groupes.
2. **Couleur** : une rampe neutre (bg_dark < bg_editor < bg < bg_light), 2 rôles de
   texte (text, text_dim), **un** accent, rare dans le chrome. Couleurs sémantiques
   seulement si elles ont un sens (record, mute, solo, clip). Pas de dégradé entre deux
   teintes, pas de glow ; le relief vient des marches de surface + hairlines (bevel).
3. **Icônes** : un seul jeu, une taille (16 px), couleur du rôle texte.
4. **Texte** : labels courts, pas de point final, pas de "!".
5. **Typo** : 4 tailles max (9 / 10 / 11 / 12 px), graisse 400-600. Chiffres en LCD.
6. **Disposition** : FL (pattern à gauche, playlist au centre, mixer en bas).
7. **Détails** : rayons 2 px (contrôles), états hover / pressed / checked / focus tous
   définis et dans la palette.
8. **Mouvement** : rien qui boucle sauf ce qui est vivant (vu-mètres, playhead, REC).
9. **Accessibilité** : une info = couleur + autre indice (position, texte, forme).
   Paires critiques testées en daltonisme simulé (lint `cvd`). Une valeur réglable doit
   pouvoir se lire en texte (hint bar), pas seulement par un angle de knob.

## 3. Outils (le "gate")

```bash
python3 data/themes/build_theme.py data/themes/flstudio          # générer
python3 data/themes/build_theme.py data/themes/flstudio --check  # généré à jour ?
python3 data/themes/lint_theme.py data/themes/flstudio           # 0 FAIL obligatoire
tools/ui/shot.sh /tmp/out.png [projet.mmp]                       # capture headless
```

`lint_theme.py` : contraste (toutes les palettes), dégradés bicolores, couleurs en dur
dans le chrome, grille 2 px, nombre de tailles de police, couleurs de palette inutilisées,
daltonisme simulé (protan / deutan / tritan, Machado 2009) sur les paires critiques.
Exception justifiée : commentaire `/* lint-ok: raison */` sur la ligne.

## 4. Checklist de fin (avant commit)

- [ ] lint : 0 FAIL, warnings justifiés ou corrigés
- [ ] `--check` OK, build OK
- [ ] captures : nouveau projet, projet démo, piano roll, mixer, menu, palette midnight
- [ ] rien de changé pour le thème `default` (C++ : comportement par défaut = LMMS)
- [ ] **template check** : si on remplace "LMMS FL" par un autre logiciel et que l'écran
      colle toujours, pousser la direction (monde / signature) plus loin
- [ ] 3 rendus max par passe, puis on livre et on note ce qui reste
