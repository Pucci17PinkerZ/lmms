"""Write LMMS project files (.mmp) from plain Python data.

Time units (LMMS ticks): 1 bar = 192, 1 beat = 48, 1 sixteenth = 12.
Keys: LMMS key = MIDI note - 12. So A4 (440 Hz) = 57, C4 = 48, C3 = 36.
"""

from xml.sax.saxutils import quoteattr

BAR = 192
BEAT = 48
STEP = 12          # one sixteenth
DEFAULT_KEY = 57   # key that plays a sample at its natural pitch

NOTE_NAMES = {"C": 0, "C#": 1, "Db": 1, "D": 2, "D#": 3, "Eb": 3, "E": 4,
              "F": 5, "F#": 6, "Gb": 6, "G": 7, "G#": 8, "Ab": 8, "A": 9,
              "A#": 10, "Bb": 10, "B": 11}


def key(name):
    """'A3' -> LMMS key number (45). 'C#4' -> 49."""
    letters = name.rstrip("-0123456789")
    octave = int(name[len(letters):])
    return octave * 12 + NOTE_NAMES[letters]


def attrs(d):
    """Dict -> ' a="1" b="2"' (sorted for stable output)."""
    return "".join(f" {k}={quoteattr(str(v))}" for k, v in sorted(d.items()))


def envelope(att=0.0, dec=0.5, sustain=1.0, rel=0.1, amount=0):
    """Volume envelope block. amount=0 means the envelope is off."""
    base = {"pdel": 0, "att": att, "hold": 0, "dec": dec, "sustain": sustain,
            "rel": rel, "amt": amount, "lspd": 0.1, "lpdel": 0, "latt": 0,
            "lamt": 0, "x100": 0, "lshp": 0, "ctlenvamt": 0, "userwavefile": ""}
    off = dict(base, amt=0)
    return (f'<eldata fres="0.5" ftype="0" fcut="14000" fwet="0">'
            f"<elvol{attrs(base)}/><elcut{attrs(off)}/><elres{attrs(off)}/>"
            f"</eldata>")


def filtered_envelope(cutoff, resonance=0.5, ftype=0, **env):
    """Same as envelope() but with the instrument filter on (ftype 0 = lowpass)."""
    return envelope(**env).replace(
        '<eldata fres="0.5" ftype="0" fcut="14000" fwet="0">',
        f'<eldata fres="{resonance}" ftype="{ftype}" fcut="{cutoff}" fwet="1">')


class Note:
    def __init__(self, pos, length, key_num, vol=100, pan=0):
        self.pos, self.length, self.key, self.vol, self.pan = pos, length, key_num, vol, pan

    def xml(self):
        return f"<note{attrs({'pos': self.pos, 'len': self.length, 'key': self.key, 'vol': self.vol, 'pan': self.pan})}/>"


class Clip:
    """A block of notes on a melodic track, placed at `pos` in the song.
    Note positions are relative to the clip start (0 = first tick of the clip)."""

    def __init__(self, pos, length, notes, name=""):
        self.pos, self.length, self.notes, self.name = pos, length, notes, name

    def xml(self):
        head = attrs({"pos": self.pos, "len": self.length, "name": self.name,
                      "muted": 0, "type": 1, "steps": 16})
        return f"<pattern{head}>" + "".join(n.xml() for n in self.notes) + "</pattern>"


class Instrument:
    """An instrument track. `plugin_xml` is the inner plugin element."""

    def __init__(self, name, plugin, plugin_xml, vol=100, pan=0, env_xml=None, mixch=0):
        self.name, self.plugin, self.plugin_xml = name, plugin, plugin_xml
        self.vol, self.pan, self.mixch = vol, pan, mixch
        self.env_xml = env_xml or envelope()
        self.clips = []
        self.steps = None   # list of (step index, velocity) when used in the beat pattern

    def body(self):
        it = attrs({"vol": self.vol, "pan": self.pan, "basenote": DEFAULT_KEY,
                    "pitch": 0, "pitchrange": 1, "usemasterpitch": 1, "mixch": self.mixch})
        return (f"<instrumenttrack{it}>"
                f'<instrument name="{self.plugin}">{self.plugin_xml}</instrument>'
                f"{self.env_xml}"
                '<chordcreator chord="0" chordrange="1" chord-enabled="0"/>'
                '<arpeggiator arp-enabled="0" arp="0" arprange="1" arptime="100" arpgate="100" arpdir="0" arpmode="0"/>'
                '<fxchain numofeffects="0" enabled="0"/>'
                "</instrumenttrack>")

    def song_track_xml(self):
        clips = "".join(c.xml() for c in self.clips)
        return f'<track type="0" name={quoteattr(self.name)} muted="0" solo="0">{self.body()}{clips}</track>'

    def beat_track_xml(self, steps_total):
        notes = "".join(
            Note(i * STEP, -192, DEFAULT_KEY, vel).xml() for i, vel in (self.steps or []))
        pat = (f'<pattern pos="0" len="{steps_total * STEP}" steps="{steps_total}" '
               f'muted="0" type="0" name={quoteattr(self.name)}>{notes}</pattern>')
        return f'<track type="0" name={quoteattr(self.name)} muted="0" solo="0">{self.body()}{pat}</track>'


class Song:
    def __init__(self, bpm=90, beat_steps=16, master_vol=100):
        self.bpm = bpm
        self.master_vol = master_vol    # master volume in % (lower it if the mix clips)
        self.beat_steps = beat_steps    # steps in the drum pattern (16 = 1 bar)
        self.tracks = []                # melodic instruments
        self.drums = []                 # instruments of the beat pattern
        self.beat_clips = []            # (pos, length) where the beat plays

    def assign_mixer(self):
        """Give every instrument its own mixer channel (1, 2, 3...), like FL."""
        for num, inst in enumerate(self.drums + self.tracks, 1):
            inst.mixch = num

    def mixer_xml(self):
        chans = ['<mixerchannel num="0" name="Master" volume="1" muted="0" soloed="0">'
                 '<fxchain numofeffects="0" enabled="0"/></mixerchannel>']
        for inst in self.drums + self.tracks:
            if inst.mixch:
                chans.append(f'<mixerchannel num="{inst.mixch}" name={quoteattr(inst.name)} volume="1" '
                             'muted="0" soloed="0"><fxchain numofeffects="0" enabled="0"/>'
                             '<send channel="0" amount="1"/></mixerchannel>')
        return '<mixer visible="0">' + "".join(chans) + "</mixer>"

    def xml(self):
        self.assign_mixer()
        song_tracks = "".join(t.song_track_xml() for t in self.tracks)
        beat = ""
        if self.drums:
            inner = "".join(d.beat_track_xml(self.beat_steps) for d in self.drums)
            clips = "".join(
                f'<bbtco pos="{p}" len="{l}" muted="0" name="Beat" usestyle="1"/>'
                for p, l in self.beat_clips)
            beat = ('<track type="1" name="Beat" muted="0" solo="0"><bbtrack>'
                    '<trackcontainer type="bbtrackcontainer" visible="0" x="610" y="5" width="640" height="400">'
                    f"{inner}</trackcontainer></bbtrack>{clips}</track>")
        return ('<?xml version="1.0"?>\n<!DOCTYPE lmms-project>\n'
                '<lmms-project version="1.0" creator="LMMS" creatorversion="1.2.0" type="song">'
                f'<head bpm="{self.bpm}" timesig_numerator="4" timesig_denominator="4" mastervol="{self.master_vol}" masterpitch="0"/>'
                '<song><trackcontainer type="song" visible="1" x="5" y="5" width="600" height="300">'
                f"{beat}{song_tracks}</trackcontainer>"
                f"{self.mixer_xml()}"
                '<timeline lp0pos="0" lp1pos="768" lpstate="0"/>'
                "</song></lmms-project>\n")

    def save(self, path):
        with open(path, "w") as f:
            f.write(self.xml())
