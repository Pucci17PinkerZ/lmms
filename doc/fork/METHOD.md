# Méthode de travail du fork (à partir de fl-v1.0.0)

But : chaque fonction est **logique pour un humain**, **cohérente** avec le reste, **vérifiée**
avant d'être annoncée. La référence est le manuel FL Studio (`doc/fork/FL-REFERENCE.md`,
copie texte `~/fl-manual/txt/`).

## 1. Le cycle d'une fonction (7 étapes, toujours dans cet ordre)

1. **Lire** la page du manuel concernée (règle R1–R13). Noter en 3 lignes : ce que fait FL,
   le geste, la touche.
2. **Comparer** avec LMMS : ce qui existe déjà, ce qui manque, ce qui gênerait
   (conflit de touche, format de projet, moteur audio).
3. **Spécifier** dans le ROADMAP : une phrase « l'utilisateur fait X, il voit Y ».
   Si un choix est vraiment à Pucci : une question (boîte à choix, une à la fois).
4. **Coder** petit : un fichier par classe, commentaires courts en anglais, pas de
   changement du moteur audio, comportement LMMS intact quand l'option est coupée.
5. **Vérifier** (voir §2). Pas de « ça devrait marcher » : capture ou test.
6. **Relire** le diff avec la checklist (§3) avant le commit.
7. **Documenter** : CHANGELOG, guide des touches, Astuces si la fonction est visible.

## 2. Les portes de qualité (toutes doivent passer)

| Porte | Commande / preuve |
|---|---|
| Build sans erreur | `cmake --build build -j12` |
| Tests unitaires | `QT_QPA_PLATFORM=offscreen ctest` dans `build/tests` : tous (14 en fl-v1.2) |
| Audio inchangé | `lmms render` des démos = rendu de la version précédente, octet par octet (référence : build de l'ancien tag dans un dossier à part) |
| Thème | `build_theme.py --check` + `lint_theme.py` : 0 FAIL, pas de nouvel avertissement |
| Scénario écran | `tools/ui/scenario.sh` : chaque fonction a un scénario xdotool + capture (`LMMS_UI_DISPLAY=n` : autre écran virtuel ; `LMMS_UI_GDB=1` : sous gdb ; `LMMS_UI_PRELOAD=lib.so` : bibliothèque préchargée, p. ex. un traceur de plantage) |
| Mode classique | `ui/docking=0` + thème `default` : démarre et s'affiche |
| Persistance | quitter / relancer : réglages et disposition retrouvés |

## 3. Checklist de relecture (chaque commit)

- Règle R du manuel respectée ? Même geste qu'ailleurs (clic droit, Alt, Ctrl, Shift) ?
- La hint bar ou une infobulle explique la fonction ?
- Action enregistrée dans `ShortcutManager` (donc dans `Ctrl+Tab` et Settings) ?
- Une touche qui affiche cache aussi ?
- Couleurs depuis la palette ; rien en dur sauf exception commentée ?
- Pointeurs gardés (`QPointer`) quand un objet peut disparaître ; pas de travail lourd
  dans un `paintEvent` ; pas de sondage plus rapide que 150 ms.
- Ancien projet `.mmp` toujours ouvert pareil ; nouveau champ optionnel au chargement.
- Commit au nom de Pucci seul, message en français court.

## 4. Organisation d'une grosse version

- Le plan est écrit d'abord (ROADMAP, une ligne par étape), puis exécuté sans demander
  d'accord à chaque petite étape. On s'arrête seulement pour un vrai choix ou une action
  risquée (sudo, suppression, action sur le PC).
- Un commit par lot cohérent ; build + tests à chaque lot.
- À la fin : relecture complète du diff de la version, captures de tous les scénarios,
  CHANGELOG, tag, push, installation sur le PC avec accord.
- Ce qui n'est pas fait est écrit clairement (section « Écarts »), jamais caché.
