# Musique — projets LMMS générés en Python

## Ce qu'il y a ici

| Dossier | Contenu |
|---|---|
| `mmpgen/mmp.py` | écrit un projet LMMS (.mmp) : tempo, pistes, notes, pattern de batterie, mixer |
| `mmpgen/instruments.py` | instruments prêts : `sample()` (batterie), `sub_bass()`, `warm_keys()`, `soft_lead()`, `triple_osc()` |
| `beats/demo_boombap.py` | boom bap 90 BPM, La mineur, 8 mesures |
| `beats/demo_trap.py` | trap 140 BPM (half-time), Fa mineur, 8 mesures, rolls de charley |
| `out/` | les .mmp générés (versionnés) + leur rendu .wav (non versionné) |

## Générer + écouter

```bash
cd ~/fl-studio-fork/lmms
python3 tools/music/beats/demo_trap.py    # -> tools/music/out/demo_trap.mmp
./build/lmms render tools/music/out/demo_trap.mmp -f wav -o tools/music/out/demo_trap.wav
```

Séparer les pistes (stems, une piste = un .wav) :
```bash
./build/lmms rendertracks tools/music/out/demo_trap.mmp -f wav -o tools/music/out/stems/
```

## Ouvrir et modifier dans LMMS (sur ton PC)

1. Copie le .mmp sur le PC :
   `scp <vps>:fl-studio-fork/lmms/tools/music/out/demo_trap.mmp ~/  (ou directement depuis le dépôt GitHub : tools/music/out/)`
2. `lmms ~/demo_trap.mmp` (ou Fichier > Ouvrir).
3. Ce que tu vois :
   - **Pattern Editor (F6)** : la batterie en 16 pas (Kick, Clap, Open Hat...).
     Clique un pas pour l'allumer/éteindre.
   - **Playlist (F5)** : les clips (Beat en bleu, mélodies en vert).
     Double-clic sur un clip vert = il s'ouvre dans le **Piano Roll (F7)**.
   - **Mixer (F9)** : chaque instrument a sa piste (1, 2, 3...), comme dans FL.
4. Export : Fichier > Exporter (Ctrl+E) -> WAV.

## Repères pour écrire tes propres beats

- Temps LMMS : 1 mesure = 192 ticks, 1 temps = 48, 1 double-croche (1 step) = 12.
- Notes : `key("A3")`, `key("C#4")`... (La4 = 440 Hz = 57).
- Positions des notes = **relatives au début du clip**.
- Batterie : `instrument.steps = [(step, vélocité), ...]`, 16 steps = 1 mesure,
  puis `song.beat_clips = [(position, longueur)]` (le pattern se répète).
- Niveaux : vise un pic vers -3 dBFS. Si ça sature, baisse `Song(master_vol=...)`
  ou le `vol=` des pistes. Mesure : `rendertracks` puis compare les pistes.

Plugins disponibles dans le build "lean" du VPS : AudioFileProcessor (samples),
TripleOscillator, LB302, Kicker, Monstro, Organic, BitInvader... (pas ZynAddSubFX,
pas de SoundFont, pas de VST). Samples d'usine : `lmms/data/samples/`.
