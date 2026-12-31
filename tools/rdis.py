"""Linear capstone listing of named routines (through jump-table dispatches, which moddis / disflat stop at), with
symbol comments for absolute operands and call targets, compact: low 5 address digits + instruction.
  python tools/rdis.py NAME [NAME ...]        (WITHOUT -I: capstone)"""
import bisect
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import protos  # noqa: E402
from wtry import ROOT  # noqa: E402


def main():
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8')]
    syms = sorted((int(r[0], 16), r[1]) for r in rows)
    addrs = [a for a, n in syms]

    def name(v):
        i = bisect.bisect_right(addrs, v) - 1
        if i < 0 or v - addrs[i] > 0x400:
            return None
        a, n = syms[i]
        return n if v == a else '%s+%#x' % (n, v - a)

    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    want = set(sys.argv[1:])
    for a, e, n, m, s in protos.load_routines():
        if n not in want:
            continue
        print('==== %s %#x %d  (%s)' % (n, a, e - a, m))
        for ins in protos.disasm(img, a, e):
            note = []
            for v in re.findall(r'0x[0-9a-f]{5,}', ins.op_str):
                nm = name(int(v, 16))
                if nm:
                    note.append(nm)
            print('%05x %s %s%s' % (ins.address & 0xfffff, ins.mnemonic, ins.op_str,
                                     ('    ; ' + ', '.join(note)) if note else ''))


if __name__ == '__main__':
    main()
