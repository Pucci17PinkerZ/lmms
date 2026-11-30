"""Ready-made instruments (only plugins built on the VPS: sampler, TripleOscillator, LB302, Kicker)."""

from .mmp import Instrument, attrs, envelope, filtered_envelope

# TripleOscillator wave types
SINE, TRIANGLE, SAW, SQUARE, MOOG_SAW, EXPO, NOISE = range(7)


def sample(name, path, vol=100, pan=0):
    """Play a factory sample, e.g. 'drums/kick_hiphop01.ogg'."""
    xml = f"<audiofileprocessor{attrs({'src': 'factorysample:' + path, 'amp': 100, 'sframe': 0, 'eframe': 1, 'lframe': 0, 'looped': 0, 'reversed': 0, 'stutter': 0, 'interp': 1})}/>"
    return Instrument(name, "audiofileprocessor", xml, vol, pan)


def triple_osc(name, oscs, vol=100, pan=0, env_xml=None):
    """oscs = list of up to 3 dicts: wave, vol, coarse (semitones), detune (cents L/R)."""
    a = {}
    for i in range(3):
        o = oscs[i] if i < len(oscs) else {"vol": 0}
        a[f"wavetype{i}"] = o.get("wave", SINE)
        a[f"vol{i}"] = o.get("vol", 33)
        a[f"coarse{i}"] = o.get("coarse", 0)
        a[f"finel{i}"] = -o.get("detune", 0)
        a[f"finer{i}"] = o.get("detune", 0)
        a[f"pan{i}"] = 0
        a[f"phoffset{i}"] = 0
        a[f"stphdetun{i}"] = 0
        a[f"userwavefile{i}"] = ""
    for i in (1, 2, 3):
        a[f"modalgo{i}"] = 2          # 2 = mix (no modulation)
        a[f"useWaveTable{i}"] = 1
    return Instrument(name, "tripleoscillator", f"<tripleoscillator{attrs(a)}/>", vol, pan,
                      env_xml or envelope())


def sub_bass(name="Sub Bass", vol=90):
    """Sine + soft triangle an octave up: deep 808-like bass."""
    return triple_osc(name, [{"wave": SINE, "vol": 70}, {"wave": TRIANGLE, "vol": 15, "coarse": 12}],
                      vol, env_xml=envelope(att=0.0, dec=0.6, sustain=0.7, rel=0.15, amount=1))


def warm_keys(name="Keys", vol=55):
    """Two detuned saws through a lowpass filter: warm electric-piano/pad keys."""
    return triple_osc(name, [{"wave": SAW, "vol": 30, "detune": 6}, {"wave": SAW, "vol": 30, "detune": -6},
                             {"wave": SINE, "vol": 25, "coarse": -12}],
                      vol, env_xml=filtered_envelope(cutoff=1800, resonance=0.3, att=0.02, dec=0.8,
                                                     sustain=0.5, rel=0.4, amount=1))


def soft_lead(name="Lead", vol=50):
    """Square + sine, short attack: a soft lead for melodies."""
    return triple_osc(name, [{"wave": SQUARE, "vol": 25}, {"wave": SINE, "vol": 40, "coarse": 12}],
                      vol, env_xml=filtered_envelope(cutoff=3500, resonance=0.2, att=0.01, dec=0.3,
                                                     sustain=0.6, rel=0.25, amount=1))
