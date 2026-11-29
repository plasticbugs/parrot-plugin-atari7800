#!/usr/bin/env python3
# license:BSD-3-Clause
# copyright-holders:Olivier Galibert, Parrot Cart contributors
#
# m6502gen.py -- the NMOS 6502 as MAME 0.288 runs it, as C.
#
#   tools/a7800/m6502gen.py $MAME_SRC/src/devices/cpu/m6502 src
#
# Reads MAME's own description of the chip, om6502.lst (each opcode's bus
# cycles, one line a cycle) and dm6502.lst (which opcode is which), and
# writes the C that src/a78board.c and src/m6502part.c include. It does
# what MAME's m6502make.py does for the C++ core: each opcode twice, a
# "full" version that runs from the start (m6502full.inc) and a "partial"
# one that picks up where a timeslice stopped (m6502part.inc), and after
# every bus cycle the count of cycles left is checked, so the CPU stops on
# the same cycle MAME's does.
import re
import sys


def load_opcodes(fname):
    ops = []
    for line in open(fname):
        if line.startswith("#"):
            continue
        line = line.rstrip()
        if not line:
            continue
        if line[0] in " \t":
            if line == "\tprefetch();":
                ops[-1][1].extend(["\tprefetch_start();", "\tm_IR = read_sync(m_PC);", "\tprefetch_end();"])
            elif line == "\tprefetch_noirq();":
                ops[-1][1].extend(["\tprefetch_start();", "\tm_IR = read_sync(m_PC);", "\tprefetch_end_noirq();"])
            else:
                ops[-1][1].append(line)
        else:
            ops.append((line.strip(), []))
    return ops


def load_disp(fname):
    states = []
    for line in open(fname):
        if line.startswith("#"):
            continue
        states += line.split()
    return states


def to_c(line):
    s = line
    s = re.sub(r"\bstandard_irq_callback\([^;]*\);", "(void)0;", s)
    s = re.sub(r"\bdebugger_wait_hook\(\);", "", s)
    s = re.sub(r"\b(u?int(?:8|16|32)_t)\(", r"(\1)(", s)
    s = re.sub(r"\bread_pc\(\)", "M_RDPC()", s)
    s = re.sub(r"\bread_sync\(", "M_RDOP(", s)
    s = re.sub(r"\bread_arg\(", "M_RDARG(", s)
    s = re.sub(r"\bread_9\(", "M_RD(", s)
    s = re.sub(r"\bread\(", "M_RD(", s)
    s = re.sub(r"\bwrite_9\(", "M_WR(", s)
    s = re.sub(r"\bwrite\(", "M_WR(", s)
    s = re.sub(r"\bm_icount\b", "C.icount", s)
    s = re.sub(r"\bm_([A-Za-z0-9_]+)", r"C.\1", s)
    return s


def kind(line):
    if "eat-all-cycles" in line:
        return "EAT"
    if "read" in line or "write" in line:
        return "MEM"
    return "NONE"


def emit_full(out, name, body):
    # full: from the instruction's start
    out.append("static M6502_HOT void %s_full(void)\n{" % name)
    sub = 1
    for ins in body:
        k = kind(ins)
        if k == "EAT":
            out.append("\tC.icount = 0;\n\tC.inst_substate = %d;\n\treturn;" % sub)
            sub += 1
        elif k == "MEM":
            out.append(to_c(ins))
            out.append("\tif(--C.icount <= 0) { C.inst_substate = %d; return; }" % (sub + 1))
            sub += 2
        else:
            out.append(to_c(ins))
    out.append("}\n")


def emit_partial(out, name, body):
    # partial: from where the last timeslice stopped
    out.append("static M6502_HOT void %s_partial(void)\n{\n\tswitch(C.inst_substate) {\ncase 0:" % name)
    sub = 1
    for ins in body:
        k = kind(ins)
        if k == "EAT":
            out.append("\tC.icount = 0;\n\tC.inst_substate = %d;\n\treturn;\n\tcase %d:;" % (sub, sub))
            sub += 1
        elif k == "MEM":
            out.append("\t/* fallthrough */\ncase %d:" % sub)
            out.append(to_c(ins))
            out.append("\tif(--C.icount <= 0) { C.inst_substate = %d; return; }" % (sub + 1))
            out.append("\t/* fallthrough */\ncase %d:;" % (sub + 1))
            sub += 2
        else:
            out.append(to_c(ins))
    out.append("\tbreak;\n\t}\n\tC.inst_substate = 0;\n}\n")


HEAD = [
    "// license:BSD-3-Clause",
    "// copyright-holders:Olivier Galibert",
    "//",
    "// The NMOS 6502's opcodes, a bus cycle a line, made by tools/a7800/m6502gen.py",
    "// from MAME 0.288's src/devices/cpu/m6502/om6502.lst and dm6502.lst",
    "// (\"Verified with visual6502\"). Don't edit: run the script again.",
    "",
]


def write(outname, ops, states, emit, kind):
    need = set(states)
    out = list(HEAD)
    done = set()
    for n, body in ops:
        if n in need and n not in done:
            emit(out, n, body)
            done.add(n)
    # the table: opcode 0x00-0xff, then the reset state
    out.append("static void (*const m6502_%s[257])(void) = {" % kind)
    out.append(",\n".join("\t%s_%s" % (s, kind) for s in states))
    out.append("};")
    open(outname, "w").write("\n".join(out) + "\n")


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: m6502gen.py MAME_SRC/src/devices/cpu/m6502 OUTDIR")
    d, outdir = sys.argv[1], sys.argv[2]
    ops = load_opcodes(d + "/om6502.lst")
    states = load_disp(d + "/dm6502.lst")
    have = {n for n, _ in ops}
    missing = set(states) - have
    if missing:
        sys.exit("m6502gen.py: no microcode for " + " ".join(sorted(missing)))
    assert len(states) == 257, len(states)
    write(outdir + "/m6502full.inc", ops, states, emit_full, "full")
    write(outdir + "/m6502part.inc", ops, states, emit_partial, "partial")


main()
