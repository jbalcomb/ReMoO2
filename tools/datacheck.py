"""Compare a compiled game module's _DATA / _BSS / CONST layout with the original: each symbol's offset in its
segment (from the object's PUBDEF / LPUBDEF records) against the game address minus the piece start, plus the
initialized bytes of _DATA / CONST (fixup bytes masked). Run tools/wtry.py on the file first (it writes the object).
  python -I tools/datacheck.py work/colony.c COLONY.C"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf32  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
B = 0x10000


def main():
    src, want = sys.argv[1], sys.argv[2].upper()
    obj = os.path.join(ROOT, 'work', 'try', os.path.splitext(os.path.basename(src))[0] + '.obj')
    m = next(omf32.modules(open(obj, 'rb').read()))
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'modules.tsv'),
                                                      encoding='utf-8')]
    pieces = [(int(r[0], 16), int(r[1])) for r in rows if want in r[2].upper()][1:]
    names = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'),
                                                      encoding='utf-8')]
    game = {}
    for r in names:
        a = int(r[0], 16)
        for lo, size in pieces:
            if lo <= a < lo + size and r[2] == 'data':
                game[r[1]] = (lo, a - lo)
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    segname = {i: s[0] for i, s in enumerate(m.segs) if s}
    ours = {}
    for n, seg, off in m.publics:
        if segname.get(seg) in ('_DATA', '_BSS', 'CONST', 'CONST2'):
            ours[n[1:] if n.startswith('_') else n] = (segname[seg], off)
    bad = 0
    for name, (lo, goff) in sorted(game.items(), key=lambda kv: kv[1]):
        o = ours.get(name)
        mark = '' if o and o[1] == goff else '   <-- %s' % ('missing' if not o else 'ours %s+%#x' % o)
        bad += bool(mark)
        print('  %#x +%#05x %-34s%s' % (lo, goff, name, mark))
    for segn in ('_DATA', 'CONST'):
        idx = next((i for i, s in segname.items() if s == segn), None)
        if idx is None:
            continue
        data, mask = bytes(m.data[idx]), m.mask[idx]
        # the game piece holding our symbols of this segment; else the old guess (CONST = the small piece)
        held = [game[n][0] for n, (sg, off) in ours.items() if sg == segn and n in game]
        lo, size = next(((a, s) for a, s in pieces if a in held), (None, 0)) if held else \
            next(((a, s) for a, s in pieces if (segn == 'CONST') == (s < 64)), (None, 0))
        if lo is None:
            continue
        g = img[lo - B:lo - B + size]
        diffs = [i for i in range(min(len(data), size)) if not mask[i] and data[i] != g[i]]
        print('%s: ours %d bytes, game %d; %d differing bytes%s' % (segn, len(data), size, len(diffs),
                                                                    ' first at +%#x' % diffs[0] if diffs else ''))
    print('%d symbols placed differently' % bad)


if __name__ == '__main__':
    main()
