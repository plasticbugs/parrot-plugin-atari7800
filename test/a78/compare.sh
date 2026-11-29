#!/bin/sh
# test/a78/compare.sh GAME.a78 OUTDIR [FRAMES] [SCRIPT] -- MAME 0.288 and the board
# model, frame by frame: CPU, cycles, RAM, Maria's state and every 60th picture.
# A7800_BIOS: the folder with MAME's a7800.zip and "7800 BIOS (U).rom" (or set
# A7800_BIOS_ROM to the 4 KB BIOS).
set -e
here=$(cd "$(dirname "$0")" && pwd)
kit=$(cd "$here/../.." && pwd)
game=$1; out=$2; frames=${3:-1800}; script=$4
bios=${A7800_BIOS_ROM:-$A7800_BIOS/7800 BIOS (U).rom}
mkdir -p "$out"
host=${A78HOST:-/tmp/a78host}
[ -x "$host" ] || "$here/build.sh" "$host" >/dev/null
"$here/mame-dump.sh" "$game" "$out" -frames "$frames" ${script:+-script "$script"} >/dev/null
"$host" -cart "$game" -bios "$bios" -frames "$frames" -dump "$out/model.dump" -pix "$out/model.pix" -pixevery 60 \
    -nofix ${script:+-script "$script"} 2>"$out/model.log"
python3 "$kit/tools/mame-compare/compare.py" "$here/a7800.desc" "$out/mame.dump" "$out/model.dump" \
    "$out/mame.pix" "$out/model.pix"
