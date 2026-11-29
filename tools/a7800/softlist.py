#!/usr/bin/env python3
# softlist.py -- the cart types in MAME 0.288's software list for the 7800
# (hash/a7800.xml, CC0-1.0), by each ROM's CRC-32, as C for src/a78cart.c:
#
#   tools/a7800/softlist.py $MAME_SRC/hash/a7800.xml src/a78list.inc
#
# MAME picks an .a78 file's type from its header, and some headers are wrong.
# The list's type wins where a cart's ROM is in it.
import sys
import xml.etree.ElementTree as ET

SLOTS = {
    "a78_rom": "A78_TYPE0", "a78_pokey": "A78_TYPE1", "a78_sg": "A78_TYPE2",
    "a78_sg_pokey": "A78_TYPE3", "a78_sg_ram": "A78_TYPE6", "a78_mram": "A78_TYPE8",
    "a78_sg9": "A78_TYPEA", "a78_abs": "A78_ABSOLUTE", "a78_act": "A78_ACTIVISION",
}
root = ET.parse(sys.argv[1]).getroot()
rows = {}
for sw in root.findall("software"):
    for part in sw.findall("part"):
        slot = "a78_rom"
        for f in part.findall("feature"):
            if f.get("name") == "slot":
                slot = f.get("value")
        if slot not in SLOTS:
            continue
        for da in part.findall("dataarea"):
            if da.get("name") != "rom":
                continue
            roms = [r for r in da.findall("rom") if r.get("crc")]
            if len(roms) == 1:
                rows[int(roms[0].get("crc"), 16)] = (SLOTS[slot], sw.get("name"))
out = ["// Made by tools/a7800/softlist.py from MAME 0.288's hash/a7800.xml (CC0-1.0): each",
       "// cart's type by its ROM's CRC-32. Don't edit: run the script again.",
       "static const struct { uint32_t crc; uint8_t type; } a78_list[] = {"]
for crc in sorted(rows):
    out.append("    {0x%08x, %s},   // %s" % (crc, rows[crc][0], rows[crc][1]))
out.append("};")
open(sys.argv[2], "w").write("\n".join(out) + "\n")
