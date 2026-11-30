"""Demo beat: boom bap, 90 BPM, A minor, 8 bars.

Run:  python3 tools/music/beats/demo_boombap.py   (from the lmms repo root)
Out:  tools/music/out/demo_boombap.mmp
"""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from mmpgen.mmp import BAR, BEAT, STEP, Clip, Note, Song, key  # noqa: E402
from mmpgen import instruments as ins                           # noqa: E402

BARS = 8
song = Song(bpm=90, master_vol=50)

# ---- Drums (16-step pattern, repeated every bar) -------------------------
kick = ins.sample("Kick", "drums/kick_hiphop01.ogg", vol=55)
kick.steps = [(0, 110), (7, 80), (10, 100)]

snare = ins.sample("Snare", "drums/snare_hiphop01.ogg", vol=50)
snare.steps = [(4, 110), (12, 115)]

hat = ins.sample("Hat", "drums/hihat_closed02.ogg", vol=30, pan=15)
hat.steps = [(i, 90 if i % 4 == 0 else 60) for i in range(0, 16, 2)] + [(15, 40)]

open_hat = ins.sample("Open Hat", "drums/hihat_opened02.ogg", vol=25, pan=15)
open_hat.steps = [(14, 70)]

song.drums = [kick, snare, hat, open_hat]
song.beat_clips = [(0, BARS * BAR)]   # one long clip: the 1-bar pattern repeats

# ---- Harmony: Am9 | Fmaj7 | Dm9 | E7 (i - VI - iv - V) -------------------
chords = [
    ["A3", "C4", "E4", "G4", "B4"],   # Am9
    ["F3", "A3", "C4", "E4"],         # Fmaj7
    ["D3", "F3", "A3", "C4", "E4"],   # Dm9
    ["E3", "G#3", "B3", "D4"],        # E7
]
roots = ["A1", "F1", "D1", "E1"]

keys = ins.warm_keys(vol=35)
notes = []
for bar in range(BARS):
    chord = chords[bar % 4]
    # Chord hit on beat 1, then a softer re-hit on the "and" of 3 (swing feel).
    for pos, length, vel in ((0, BEAT * 2 + STEP * 2, 85), (BEAT * 2 + STEP * 2, BEAT + STEP * 2, 60)):
        for name in chord:
            notes.append(Note(bar * BAR + pos, length, key(name), vel))
keys.clips = [Clip(0, BARS * BAR, notes, "Chords")]

# ---- Bass: follows the kick (steps 0, 7, 10) ---------------------------
bass = ins.sub_bass(vol=42)
notes = []
for bar in range(BARS):
    root = key(roots[bar % 4])
    notes += [Note(bar * BAR + 0, STEP * 6, root, 110),
              Note(bar * BAR + 7 * STEP, STEP * 3, root, 85),
              Note(bar * BAR + 10 * STEP, STEP * 5, root + 12 if bar % 4 == 3 else root, 95)]
bass.clips = [Clip(0, BARS * BAR, notes, "Bass")]

# ---- Melody: bars 5-8, A minor pentatonic ------------------------------
lead = ins.soft_lead(vol=40)
phrase = [  # (step in the 4-bar phrase, length in steps, note)
    (0, 3, "E5"), (3, 3, "D5"), (6, 2, "C5"), (8, 6, "A4"),
    (16, 3, "C5"), (19, 3, "D5"), (22, 2, "E5"), (24, 8, "G5"),
    (32, 3, "A5"), (35, 3, "G5"), (38, 2, "E5"), (40, 6, "D5"),
    (48, 4, "E5"), (52, 4, "G#4"), (56, 8, "B4"),
]
start = 4 * BAR
# Note positions are relative to the clip start.
lead.clips = [Clip(start, 4 * BAR, [Note(s * STEP, l * STEP, key(n), 90) for s, l, n in phrase],
                   "Melody")]

song.tracks = [keys, bass, lead]

out = Path(__file__).resolve().parent.parent / "out" / "demo_boombap.mmp"
song.save(out)
print(f"wrote {out}")
