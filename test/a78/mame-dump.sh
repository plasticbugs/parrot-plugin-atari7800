#!/bin/sh
# test/a78/mame-dump.sh GAME.a78 OUTDIR [-frames N] [-script FILE] [-pixevery N] [-debug] [-wav FILE]
# MAME's side of a compare for one cart: the kit's tools/mame-compare/dump.lua
# with test/a78/a7800.desc, run the way the kit's mame-dump.sh runs it
# (headless, a fresh rompath, no mame.ini), with -cart, which that script
# has no way to pass. A7800_BIOS: the folder with MAME's a7800.zip.
set -e
here=$(cd "$(dirname "$0")" && pwd)
kit=$(cd "$here/../.." && pwd)
die() { echo "mame-dump.sh: $*" >&2; exit 2; }
[ $# -ge 2 ] || die "usage: mame-dump.sh GAME.a78 OUTDIR [-frames N] [-script FILE] [-pixevery N] [-debug] [-wav FILE]"
cart=$1; out=$2; shift 2
[ -f "$cart" ] || die "no cart $cart"
bios=${A7800_BIOS:?A7800_BIOS: the folder with MAME\'s a7800.zip}
[ -f "$bios/a7800.zip" ] || die "no a7800.zip in $bios"
frames=1800; script=; pixevery=60; debug=; wav=
while [ $# -gt 0 ]; do
    case $1 in
    -frames) frames=$2; shift 2 ;;
    -script) script=$2; shift 2 ;;
    -pixevery) pixevery=$2; shift 2 ;;
    -debug) debug=1; shift ;;
    -wav) wav=$2; shift 2 ;;
    *) die "what is $1?" ;;
    esac
done
secs=$(awk -v f="$frames" 'BEGIN { printf "%d", f / 60 + 30.999 }')
mkdir -p "$out"
out=$(cd "$out" && pwd)
cart=$(cd "$(dirname "$cart")" && pwd)/$(basename "$cart")
[ -z "$script" ] || script=$(cd "$(dirname "$script")" && pwd)/$(basename "$script")
rm -f "$out/mame.dump" "$out/mame.pix" "$out/mame.rot" "$out/mame.taps" "$out/mame.done"
rp=$(mktemp -d "${TMPDIR:-/tmp}/a78-compare.XXXXXX")
trap 'rm -rf "$rp"' EXIT
cp "$bios/a7800.zip" "$rp/"
mkdir "$rp/cfg" "$rp/nvram" "$rp/snap"
status=0
MC_DESC="$here/a7800.desc" MC_OUT="$out" MC_FRAMES="$frames" MC_SCRIPT="$script" MC_PIXEVERY="$pixevery" \
SDL_VIDEODRIVER=dummy mame a7800 -cart "$cart" -noreadconfig -rompath "$rp" ${debug:+-debug -debugger none} \
    -video none -videodriver dummy -window -nomaximize -sound none \
    -nothrottle -frameskip 0 -skip_gameinfo -seconds_to_run "$secs" \
    -cfg_directory "$rp/cfg" -nvram_directory "$rp/nvram" -snapshot_directory "$rp/snap" \
    -autoboot_delay 0 -autoboot_script "$kit/tools/mame-compare/dump.lua" ${wav:+-wavwrite "$wav"} >"$out/mame.log" 2>&1 || status=$?
if [ ! -f "$out/mame.done" ]; then
    echo "mame-dump.sh: MAME stopped before frame $frames (status $status); the end of $out/mame.log:" >&2
    tail -n 20 "$out/mame.log" >&2
    exit 1
fi
cat "$out/mame.done"
