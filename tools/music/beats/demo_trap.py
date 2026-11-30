"""Demo beat: trap, 140 BPM (half-time feel), F minor, 8 bars.

Run:  python3 tools/music/beats/demo_trap.py   (from the lmms repo root)
Out:  tools/music/out/demo_trap.mmp
"""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from mmpgen.mmp import BAR, BEAT, STEP, DEFAULT_KEY, Clip, Note, Song, envelope, key  # noqa: E402
from mmpgen import instruments as ins                                                 # noqa: E402

BARS = 8
song = Song(bpm=140, master_vol=50)

# ---- Drums in the beat pattern (16 steps = 1 bar) ------------------------
kick = ins.sample("Kick", "drums/kick_hard01.ogg", vol=55)
kick.steps = [(0, 115), (10, 95)]

clap = ins.sample("Clap", "drums/clap01.ogg", vol=45)
clap.steps = [(8, 115)]          # half-time: clap on beat 3

open_hat = ins.sample("Open Hat", "drums/hihat_opened01.ogg", vol=20, pan=-10)
open_hat.steps = [(14, 70)]

song.drums = [kick, clap, open_hat]
song.beat_clips = [(0, BARS * BAR)]

# ---- Hi-hats as notes: 1/8 groove + 1/32 rolls (trap signature) --------
hats = ins.sample("Hats", "drums/hihat_closed01.ogg", vol=28, pan=12)
notes = []
for bar in range(BARS):
    base = bar * BAR
    for eighth in range(8):
        pos = base + eighth * 2 * STEP
        roll = (bar % 2 == 1 and eighth == 6) or (bar % 4 == 3 and eighth == 3)
        if roll:  # 4 x 1/32 notes, growing velocity
            for i in range(4):
                notes.append(Note(pos + i * (STEP // 2), STEP // 2, DEFAULT_KEY, 55 + i * 15))
        else:
            notes.append(Note(pos, STEP, DEFAULT_KEY, 100 if eighth % 2 == 0 else 70))
hats.clips = [Clip(0, BARS * BAR, notes, "Hats")]

# ---- 808: long sub notes on the kick ------------------------------------
sub = ins.triple_osc("808", [{"wave": ins.SINE, "vol": 80}, {"wave": ins.TRIANGLE, "vol": 10, "coarse": 12}],
                     vol=45, env_xml=envelope(att=0.0, dec=1.2, sustain=0.6, rel=0.3, amount=1))
roots = ["F1", "C#1", "A#0", "C1"]    # Fm | Db | Bbm | C
notes = []
for bar in range(BARS):
    r = key(roots[bar % 4])
    notes += [Note(bar * BAR, STEP * 9, r, 115), Note(bar * BAR + 10 * STEP, STEP * 6, r, 100)]
sub.clips = [Clip(0, BARS * BAR, notes, "808")]

# ---- Dark pad chords -----------------------------------------------------
pad = ins.warm_keys("Pad", vol=28)
chords = [["F3", "G#3", "C4"], ["C#3", "F3", "G#3", "C4"], ["A#2", "C#3", "F3"], ["C3", "E3", "G3", "A#3"]]
notes = [Note(bar * BAR, BAR - STEP, key(n), 75) for bar in range(BARS) for n in chords[bar % 4]]
pad.clips = [Clip(0, BARS * BAR, notes, "Pad")]

# ---- Bell melody (F minor), bars 1-8, same 2-bar motif with an answer ---
bell = ins.soft_lead("Bell", vol=50)
motif = [(0, 2, "C5"), (3, 2, "G#4"), (6, 2, "F4"), (8, 4, "G4"), (14, 2, "G#4"),
         (16, 2, "C5"), (19, 2, "C#5"), (22, 2, "C5"), (24, 6, "A#4")]
answer = [(0, 2, "C5"), (3, 2, "G#4"), (6, 2, "F4"), (8, 4, "G4"), (14, 2, "E4"),
          (16, 8, "F4")]
notes = []
for block in range(4):           # 4 x 2 bars
    phrase = answer if block % 2 == 1 else motif
    notes += [Note(block * 2 * BAR + s * STEP, l * STEP, key(n), 90) for s, l, n in phrase]
bell.clips = [Clip(0, BARS * BAR, notes, "Bell")]

song.tracks = [hats, sub, pad, bell]

out = Path(__file__).resolve().parent.parent / "out" / "demo_trap.mmp"
song.save(out)
print(f"wrote {out}")
