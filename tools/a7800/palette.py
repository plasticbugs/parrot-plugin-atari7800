#!/usr/bin/env python3
# palette.py -- the 7800's NTSC palette from MAME 0.288's a7800.cpp (a7800_colors,
# "25.7 phase shift"), as C for src/a78pal.inc:
#
#   tools/a7800/palette.py $MAME_SRC/src/mame/atari/a7800.cpp src/a78pal.inc
import re
import sys

src = open(sys.argv[1]).read()
start = src.index("PALETTE - 25.7 PHASE SHIFT")
end = src.index("static constexpr rgb_t a7800_colors")
defs = {}
for m in re.finditer(r"#define (NTSC_\w+) \\\n((?:.*\\\n)*.*\n)", src[start:end]):
    defs[m.group(1)] = [tuple(int(x, 16) for x in t) for t in re.findall(r"rgb_t\(0x(\w+),0x(\w+),0x(\w+)", m.group(2))]
order = re.search(r"a7800_colors\[256\] =\s*\{([^}]*)\}", src).group(1).split(",")
order = [o.strip() for o in order if o.strip()]
rgb = []
for name in order:
    assert len(defs[name]) == 16, name
    rgb += defs[name]
assert len(rgb) == 256
out = ["// license:BSD-3-Clause",
       "// copyright-holders:Dan Boris, Mike Saarna, Robert Tuccitto",
       "// The 7800's NTSC palette, MAME 0.288's a7800_colors (a7800.cpp, \"25.7 phase shift\"),",
       "// 0xRRGGBB. Made by tools/a7800/palette.py: don't edit.",
       "static const uint32_t a78_palette[256] = {"]
for i in range(0, 256, 8):
    out.append("    " + ", ".join("0x%02x%02x%02x" % c for c in rgb[i:i + 8]) + ",")
out.append("};")
open(sys.argv[2], "w").write("\n".join(out) + "\n")
