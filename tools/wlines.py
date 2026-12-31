"""Watcom debug info, LINES class: source line -> code address for every module that has line numbers.
Each line_segment's `segment` field is an offset into the address info class (an addr_dbg_info entry = one
contiguous code range of one module); code offsets count from that range's start.
  python -I tools/wlines.py [EXE]  -> work/flat/lines.tsv (address, line, module)"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402
import wlocals  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
BASE = {1: 0x10000, 2: 0x170000}


def range_starts(g):
    """{offset of an addr_dbg_info entry within the address info class: start address of its range}."""
    out = {}
    p, end = g.sec + g.addr_off, g.sec + g.sec_size
    while p < end:
        off, seg, cnt = struct.unpack_from('<IHH', g.d, p)
        q = p + 8
        a = BASE.get(seg, 0) + off
        for _ in range(cnt & 0x7fff):
            size, mod = struct.unpack_from('<IH', g.d, q)
            out[q - (g.sec + g.addr_off)] = a
            out[p - (g.sec + g.addr_off)] = out.get(p - (g.sec + g.addr_off), a)   # the block header itself
            a += size
            q += 6
        p = q
    return out


def lines_of(g, m, starts):
    rows = []
    for b in wlocals.blocks(g, m['lines']):
        p = 0
        while p + 6 <= len(b):
            segoff, count = struct.unpack_from('<IH', b, p)
            p += 6
            base = starts.get(segoff)
            for _ in range(count):
                line, coff = struct.unpack_from('<HI', b, p)
                p += 6
                rows.append((None if base is None else base + coff, line, segoff))
    return rows


def main():
    exe = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE')
    g = wdbg.Dbg(exe)
    starts = range_starts(g)
    n = unresolved = 0
    with open(os.path.join(ROOT, 'work', 'flat', 'lines.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('address\tline\tmodule\n')
        for m in g.modules:
            if not m['lines'][1]:
                continue
            for a, line, segoff in lines_of(g, m, starts):
                if a is None:
                    unresolved += 1
                    continue
                f.write('%08x\t%d\t%s\n' % (a, line, m['name']))
                n += 1
    print('%d line entries (%d with an unresolved segment) -> work/flat/lines.tsv' % (n, unresolved))


if __name__ == '__main__':
    main()
