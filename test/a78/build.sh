#!/bin/sh
# test/a78/build.sh [OUT] -- the board model for the Mac (test/a78/host.c), /tmp/a78host by default
set -e
here=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:-/tmp/a78host}
cc -std=c11 -O2 -g -DA78_TRACE=1 -Wall -Wextra -Wno-unused-parameter -Wno-unused-function \
    -I"$here/src" -I"$here/lib" -I"$here/tools/mame-compare" -I"$here/sdk/firmware/revc/midihello" -I"$here/sdk/firmware/revc/sdk" \
    "$here/test/a78/host.c" "$here/src/a78board.c" "$here/src/m6502part.c" "$here/src/a78cart.c" \
    "$here/src/a78cv.c" "$here/src/a78snd.c" "$here/lib/scalen/scalen.c" "$here/lib/arcade/arcscreen.c" \
    "$here/lib/arcade/arclist.c" -lm -o "$out"
echo "$out"
