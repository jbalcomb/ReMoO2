"""Disassemble a range of the flat image with original names and source-line markers.
  python tools/disflat.py ADDR SIZE  (or a function name)"""
import os
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
B = 0x10000
img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
names = {}
for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8'):
    f = l.split('\t'); names.setdefault(int(f[0], 16), f[1])
sizes = {}
for l in list(open(os.path.join(ROOT, 'work', 'flat', 'locals.tsv'), encoding='utf-8'))[1:]:
    f = l.split('\t')
    if f[0] == 'rtn':
        names.setdefault(int(f[1], 16), f[3]); sizes[f[3]] = (int(f[1], 16), int(f[2]))
code = sorted((a, n) for a, n in names.items())
for k, (a, n) in enumerate(code):                      # other names: size = distance to the next name
    if n not in sizes and k + 1 < len(code):
        sizes[n] = (a, code[k + 1][0] - a)
lines = {}
for l in list(open(os.path.join(ROOT, 'work', 'flat', 'lines.tsv'), encoding='utf-8'))[1:]:
    a, n, m = l.rstrip('\n').split('\t'); lines[int(a, 16)] = n


def dis(start, size, out=sys.stdout):
    """Decode chunk by chunk between source-line records, so the switch jump tables Watcom embeds in the code
    (`jmp dword ptr [reg*4 + table]`, the table right after) cannot desynchronise the rest: a chunk stops at
    such a jmp and its remaining bytes are listed as table dwords."""
    cuts = sorted({start} | {a for a in lines if start < a < start + size}) + [start + size]
    for c0, c1 in zip(cuts, cuts[1:]):
        nxt = _dis(c0, c1 - c0, out)
        if nxt < c1:
            for a in range(nxt, c1, 4):
                out.write('%-6s %08x  %-24s .dd %s\n' % ('', a, img[a - B:min(a + 4, c1) - B].hex(),
                                                        hex(int.from_bytes(img[a - B:min(a + 4, c1) - B], 'little'))))


def _dis(start, size, out):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    end = start
    for i in md.disasm(img[start - B:start - B + size], start):
        end = i.address + i.size
        t = i.op_str
        for tok in t.replace(',', ' ').replace('[', ' ').replace(']', ' ').split():
            try:
                v = int(tok, 16)
            except ValueError:
                continue
            if v in names and v >= B:
                t += '    ; ' + names[v]
        out.write('%-6s %08x  %-24s %s %s\n' % ('L' + lines[i.address] if i.address in lines else '', i.address,
                                               i.bytes.hex(), i.mnemonic, t))
        if i.mnemonic == 'jmp' and '*4 +' in i.op_str:          # a switch: its table follows
            break
    return end


if __name__ == '__main__':
    if sys.argv[1] in sizes:
        a, s = sizes[sys.argv[1]]
    else:
        a, s = int(sys.argv[1], 16), int(sys.argv[2])
    dis(a, s)
