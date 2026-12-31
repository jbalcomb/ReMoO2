"""Dump one module's data pieces (from work/flat/modules.tsv) symbol by symbol: address, size to the next name,
static flag and the bytes (text when printable). A reading aid for writing a game module's global definitions.
  python -I tools/moddata.py COLONY.C [-all]      (-all: also BSS-like all-zero symbols, printed without bytes)"""
import os
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
B = 0x10000


def main():
    want = sys.argv[1].upper()
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'modules.tsv'),
                                                      encoding='utf-8')]
    pieces = [(int(r[0], 16), int(r[1])) for r in rows if want in r[2].upper()][1:]
    names = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'),
                                                      encoding='utf-8')]
    syms = sorted((int(r[0], 16), r[1], r[3]) for r in names if r[2] == 'data')
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    for lo, size in pieces:
        hi = lo + size
        print('== piece %#x .. %#x (%d bytes)' % (lo, hi, size))
        inside = [s for s in syms if lo <= s[0] < hi]
        starts = [lo] + [a for a, n, st in inside]
        if inside and inside[0][0] == lo:
            starts = starts[1:]
        cuts = sorted(set(starts + [hi]))
        label = {a: (n, st) for a, n, st in inside}
        for a, b in zip(cuts, cuts[1:]):
            n, st = label.get(a, ('(unnamed)', ''))
            data = img[a - B:b - B] if a - B + (b - a) <= len(img) else b''
            zero = not any(data)
            if zero and '-all' not in sys.argv and len(data) > 0:
                print('  %06x %5d %-34s%s zero' % (a, b - a, n, ' static' if st == '1' else ''))
                continue
            text = data.decode('latin-1')
            shown = ('"%s"' % text.replace('\x00', '\\0')) if all(32 <= c < 127 or c == 0 for c in data) and \
                data[-1:] == b'\x00' else data[:64].hex(' ')
            print('  %06x %5d %-34s%s %s' % (a, b - a, n, ' static' if st == '1' else '', shown))


if __name__ == '__main__':
    main()
