#!/usr/bin/env python3
"""Quality gate for a templated theme (palette.ini + style.css.in).

Usage:
    python3 data/themes/lint_theme.py data/themes/flstudio
    python3 data/themes/lint_theme.py data/themes/flstudio --verbose

Checks (FAIL = must fix, exit code 1; WARN = review):
  contrast   FAIL  text roles readable on their surfaces (WCAG ratios), for
                   palette.ini AND every palettes/*.ini
  hue-grad   FAIL  qlineargradient mixing two different saturated hues
                   (glow/candy look); tone shifts inside one hue are fine
  stray      WARN  color literal in a chrome rule instead of a {{token}}
                   (content widgets like scopes or plugin graphs are exempt)
  grid       WARN  spacing/size value off the 2 px grid (1 px hairlines ok)
  fonts      WARN  more than 4 distinct font sizes, or bold (> 600) weights
  unused     WARN  palette color that no template uses
  cvd        FAIL/WARN  pairs that must stay apart are simulated for protanopia,
                   deuteranopia, tritanopia (Machado 2009); FAIL when color is the
                   only cue (selected notes), WARN when position also helps (meters)
A line containing the comment /* lint-ok: <reason> */ is skipped (justified exception).
Rules come from the fork's UI method: doc/fork/UI-METHOD.md.
"""

import colorsys
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_theme import read_palette, TOKEN_RE  # noqa: E402

# Inside the linter, {{name}} is masked as @@name@@ so CSS braces stay parsable.
MASK_RE = re.compile(r"@@([a-z][a-z0-9_]*)(:rgb)?@@")

# Rules whose colors are content (data views, plugin art), not chrome.
CONTENT_SELECTORS = re.compile(
    r"Oscilloscope|VectorView|Compressor|EnvelopeGraph|LfoGraph|AutomationEditor|"
    r"Graph\b|Visualization|Analyzer|SaControls|Waveform|Vibed|Sid|Kicker|"
    r"Xpressive|Monstro|Nes|Bitinvader|Organic|Watsyn|Opl2|PeakController|Eq|"
    r"Dynamics|SlicerT|Granular|Lomm|Dispersion|Patman|Triple|Lb302|Sfxr|"
    r"#btn-mute|#btn-solo")

# Neutral overlays are fine anywhere (shading, hairlines).
NEUTRAL_OVERLAY = re.compile(
    r"rgba?\(\s*(0\s*,\s*0\s*,\s*0|255\s*,\s*255\s*,\s*255)\b|#(000|fff)(000|fff)?\b",
    re.I)
COLOR_RE = re.compile(r"#[0-9a-fA-F]{6}\b|#[0-9a-fA-F]{3}\b|rgba?\([^)]*\)")
SIZE_PROPS = re.compile(
    r"\b(padding|margin|spacing|border-radius|(min-|max-)?(height|width))[a-z-]*\s*:\s*([^;]*)")
CONTRAST_PAIRS = [  # (foreground, background, minimum ratio)
    ("text", "bg", 4.5), ("text", "bg_dark", 4.5), ("text", "bg_light", 4.5),
    ("text", "bg_editor", 4.5), ("text_dim", "bg", 3.0), ("text_dim", "bg_dark", 3.0),
    ("lcd_on", "lcd_bg", 4.5), ("accent", "bg_dark", 2.0),
    # graphics must stand out from their background (WCAG 1.4.11: 3:1)
    ("accent_glow", "grid_light", 3.0), ("accent_glow", "grid_dark", 3.0),
    ("note_selected", "grid_light", 3.0), ("note_selected", "grid_dark", 3.0),
    ("record", "bg", 3.0), ("record", "bg_dark", 3.0),
]


# Color vision deficiency simulation (Machado, Oliveira, Fernandes 2009, severity 1).
CVD_MATRICES = {
    "protan": ((0.152286, 1.052583, -0.204868), (0.114503, 0.786281, 0.099216), (-0.003882, -0.048116, 1.051998)),
    "deutan": ((0.367322, 0.860646, -0.227968), (0.280085, 0.672501, 0.047413), (-0.011820, 0.042940, 0.968881)),
    "tritan": ((1.255528, -0.076749, -0.178779), (-0.078411, 0.930809, 0.147602), (0.004733, 0.691367, 0.303900)),
}
# (color a, color b, level if too close, why they must differ)
CVD_PAIRS = [
    ("note_selected", "accent_glow", "FAIL", "selected vs normal notes (color is the only cue)"),
    ("record", "accent", "FAIL", "recording vs normal playhead/loop"),
    ("clip_pattern", "accent", "WARN", "beat clips vs melody clips (names also help)"),
    ("clip_automation", "clip_pattern", "WARN", "automation vs beat clips"),
    ("meter_ok", "meter_clip", "WARN", "meter zones (position also helps)"),
]
CVD_MIN_DE = 20.0   # CIE76 distance below which two colors look alike


def _lin(v):
    v /= 255
    return v / 12.92 if v <= 0.04045 else ((v + 0.055) / 1.055) ** 2.4


def _lab(rgb_lin):
    r, g, b = rgb_lin
    x = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.95047
    y = 0.2126 * r + 0.7152 * g + 0.0722 * b
    z = (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.08883
    f = lambda t: t ** (1 / 3) if t > 0.008856 else 7.787 * t + 16 / 116
    fx, fy, fz = f(x), f(y), f(z)
    return 116 * fy - 16, 500 * (fx - fy), 200 * (fy - fz)


def cvd_distance(a, b, kind=None):
    """CIE76 distance between two hex colors, optionally as seen with a CVD."""
    def sim(h):
        lin = [_lin(int(h[i:i + 2], 16)) for i in (1, 3, 5)]
        if kind:
            m = CVD_MATRICES[kind]
            lin = [min(1, max(0, sum(m[r][c] * lin[c] for c in range(3)))) for r in range(3)]
        return _lab(lin)
    la, lb = sim(a), sim(b)
    return sum((x - y) ** 2 for x, y in zip(la, lb)) ** 0.5


def luminance(hex_color):
    def chan(v):
        v /= 255
        return v / 12.92 if v <= 0.03928 else ((v + 0.055) / 1.055) ** 2.4
    r, g, b = (int(hex_color[i:i + 2], 16) for i in (1, 3, 5))
    return 0.2126 * chan(r) + 0.7152 * chan(g) + 0.0722 * chan(b)


def contrast(a, b):
    la, lb = sorted((luminance(a), luminance(b)), reverse=True)
    return (la + 0.05) / (lb + 0.05)


def parse_color(text, colors):
    """'#57a64a' / 'rgb(1, 2, 3)' / '@@accent@@' -> (h, s, l) or None."""
    m = MASK_RE.fullmatch(text.strip())
    if m and m.group(1) in colors:
        text = colors[m.group(1)]
    text = MASK_RE.sub(lambda t: colors.get(t.group(1), "0, 0, 0").lstrip("#")
                        if t.group(2) else colors.get(t.group(1), "#000000"), text)
    if text.startswith("#") and len(text) == 7:
        r, g, b = (int(text[i:i + 2], 16) for i in (1, 3, 5))
    else:
        nums = re.findall(r"\d+", text)
        if len(nums) < 3:
            return None
        r, g, b = (int(n) for n in nums[:3])
    h, l, s = colorsys.rgb_to_hls(r / 255, g / 255, b / 255)
    return h * 360, s, l


def rules(css):
    """Yield (selector, body, first line number) for each top-level rule."""
    for m in re.finditer(r"([^{}]+)\{([^{}]*)\}", css):
        line = css.count("\n", 0, m.start(2)) + 1
        yield m.group(1).strip(), m.group(2), line


def lint(theme, verbose):
    fails, warns = [], []
    palette = read_palette(theme / "palette.ini")
    template = (theme / "style.css.in").read_text()
    masked = TOKEN_RE.sub(lambda m: f"@@{m.group(1)}{m.group(2) or ''}@@", template)
    css_no_comments = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), masked, flags=re.S)

    # contrast, for every palette
    palettes = [theme / "palette.ini"] + sorted((theme / "palettes").glob("*.ini"))
    for pfile in palettes:
        cols = read_palette(pfile)
        for fg, bg, need in CONTRAST_PAIRS:
            if fg in cols and bg in cols:
                ratio = contrast(cols[fg], cols[bg])
                if ratio < need:
                    fails.append(f"contrast  {pfile.name}: {fg} on {bg} = {ratio:.2f} (< {need})")

    # color vision deficiency, for every palette
    for pfile in palettes:
        cols = read_palette(pfile)
        for a, b, level, why in CVD_PAIRS:
            if a not in cols or b not in cols:
                if pfile.name == "palette.ini":
                    warns.append(f"cvd       palette.ini has no '{a}' or '{b}': check skipped (renamed?)")
                continue
            for kind in CVD_MATRICES:
                d = cvd_distance(cols[a], cols[b], kind)
                if d < CVD_MIN_DE:
                    msg = f"cvd       {pfile.name}: {a} vs {b} look alike for {kind} (dE {d:.0f} < {CVD_MIN_DE:.0f}): {why}"
                    (fails if level == "FAIL" else warns).append(msg)

    used = set()
    for tpl in theme.glob("*.in"):
        used |= {m.group(1) for m in TOKEN_RE.finditer(tpl.read_text())}

    skip_lines = {i for i, l in enumerate(masked.splitlines(), 1) if "lint-ok" in l}
    font_sizes = set()
    for selector, body, line0 in rules(css_no_comments):
        content = bool(CONTENT_SELECTORS.search(selector))
        for offset, decl in enumerate(body.split("\n")):
            line = line0 + offset
            if line in skip_lines:
                continue
            # hue gradients
            if "qlineargradient" in decl or "qradialgradient" in decl:
                stops = re.findall(r"stop\s*:\s*[\d.]+\s+((?:@@[^@]+@@)|#[0-9a-fA-F]{6}|rgba?\([^)]*\))", decl)
                hues = [parse_color(s, palette) for s in stops]
                sat = [h for h in hues if h and h[1] > 0.3 and 0.15 < h[2] < 0.85]
                if len(sat) >= 2:
                    spread = max(abs(a[0] - b[0]) % 360 for a in sat for b in sat)
                    spread = min(spread, 360 - spread)
                    if spread > 30 and not content:
                        fails.append(f"hue-grad  style.css.in:{line} hue spread {spread:.0f} deg: {decl.strip()[:70]}")
            # stray colors
            if not content:
                for lit in COLOR_RE.findall(decl):
                    if MASK_RE.search(lit) or NEUTRAL_OVERLAY.match(lit):
                        continue
                    warns.append(f"stray     style.css.in:{line} {lit} in '{selector[:40]}'")
            # grid
            sm = SIZE_PROPS.search(decl)
            if sm:
                for px in re.findall(r"(-?\d+(?:\.\d+)?)px", sm.group(4)):
                    v = abs(float(px))
                    if v not in (0, 1) and v % 2:
                        warns.append(f"grid      style.css.in:{line} {px}px off the 2 px grid ('{selector[:40]}')")
            # fonts
            fm = re.search(r"font-size\s*:\s*([\d.]+)(px|pt)", decl)
            if fm:
                font_sizes.add(fm.group(1) + fm.group(2))
            if re.search(r"font-weight\s*:\s*(bold|[789]00)", decl):
                warns.append(f"fonts     style.css.in:{line} bold weight (use 600 max)")

    if len(font_sizes) > 4:
        warns.append(f"fonts     {len(font_sizes)} font sizes: {', '.join(sorted(font_sizes))} (aim for <= 4)")
    for name in sorted(set(palette) - used):
        warns.append(f"unused    palette color '{name}' is not used by any template")

    for f in fails:
        print("FAIL", f)
    shown = warns if verbose else warns[:25]
    for w in shown:
        print("WARN", w)
    if len(shown) < len(warns):
        print(f"... {len(warns) - len(shown)} more warnings (--verbose)")
    print(f"\n{len(fails)} FAIL, {len(warns)} WARN")
    return 1 if fails else 0


def main():
    args = [a for a in sys.argv[1:] if a != "--verbose"]
    if len(args) != 1:
        sys.exit(__doc__)
    sys.exit(lint(Path(args[0]), "--verbose" in sys.argv))


if __name__ == "__main__":
    main()
