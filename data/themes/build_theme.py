#!/usr/bin/env python3
"""Build a theme's files from palette.ini + templates (*.in).

Every "<file>.in" in the theme folder becomes "<file>"
(style.css.in -> style.css, fader_knob.svg.in -> fader_knob.svg).

Usage:
    python3 data/themes/build_theme.py data/themes/flstudio
    python3 data/themes/build_theme.py data/themes/flstudio --check

    python3 data/themes/build_theme.py data/themes/flstudio --palette palettes/midnight.ini

--check only tells if the generated files are up to date (exit code 1 if not).
--palette FILE uses another palette (path relative to the theme folder);
  every color of palette.ini must exist in it.
"""

import re
import sys
from pathlib import Path

HEADER = (
    "/* GENERATED FILE - do not edit.\n"
    " * Edit palette.ini (colors) or style.css.in (rules), then run:\n"
    " *   python3 data/themes/build_theme.py data/themes/{name}\n"
    " */\n"
)

LINE_RE = re.compile(r"^([a-z][a-z0-9_]*)\s*=\s*(#[0-9a-fA-F]{6})\s*(#.*)?$")
TOKEN_RE = re.compile(r"\{\{([a-z][a-z0-9_]*)(:rgb)?\}\}")


def read_palette(path):
    """Read 'name = #rrggbb' lines into a dict."""
    colors = {}
    for num, raw in enumerate(path.read_text().splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        match = LINE_RE.match(line)
        if not match:
            sys.exit(f"{path}:{num}: bad line: {raw}")
        name, value = match.group(1), match.group(2).lower()
        if name in colors:
            sys.exit(f"{path}:{num}: '{name}' defined twice")
        colors[name] = value
    return colors


def to_rgb(hex_color):
    """'#57a64a' -> '87, 166, 74'."""
    return ", ".join(str(int(hex_color[i:i + 2], 16)) for i in (1, 3, 5))


def render(template, colors, template_path):
    """Replace every {{name}} / {{name:rgb}} with its color."""
    unknown = set()

    def replace(match):
        name, as_rgb = match.group(1), match.group(2)
        if name not in colors:
            unknown.add(name)
            return match.group(0)
        return to_rgb(colors[name]) if as_rgb else colors[name]

    out = TOKEN_RE.sub(replace, template)
    if unknown:
        sys.exit(f"{template_path}: unknown colors: {', '.join(sorted(unknown))}")
    return out


def main():
    argv = sys.argv[1:]
    check = "--check" in argv
    palette_name = "palette.ini"
    if "--palette" in argv:
        i = argv.index("--palette")
        if i + 1 >= len(argv):
            sys.exit(__doc__)
        palette_name = argv[i + 1]
        del argv[i:i + 2]
    args = [a for a in argv if a != "--check"]
    if len(args) != 1:
        sys.exit(__doc__)
    theme = Path(args[0])
    colors = read_palette(theme / palette_name)
    if palette_name != "palette.ini":
        missing = set(read_palette(theme / "palette.ini")) - set(colors)
        if missing:
            sys.exit(f"{palette_name}: missing colors: {', '.join(sorted(missing))}")
    stale = []
    for template_path in sorted(theme.glob("*.in")):
        target = template_path.with_suffix("")
        out = render(template_path.read_text(), colors, template_path)
        if target.suffix == ".css":
            out = HEADER.format(name=theme.name) + out
        if check:
            if not target.exists() or target.read_text() != out:
                stale.append(target.name)
            continue
        target.write_text(out)
        print(f"wrote {target}")
    if stale:
        sys.exit(f"out of date: {', '.join(stale)} (run without --check)")
    if check:
        print("all generated files are up to date")


if __name__ == "__main__":
    main()
