"""Print the game's and our disassembly of functions side by side (full listing, not a diff).
  python tools/gameasm.py FILE.c FUNC [FUNC ...]   (run WITHOUT -I; needs work/try/<stem>.obj from tools/wtry.py)"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf32  # noqa: E402
from wtry import addresses, ROOT, B  # noqa: E402
from asmdiff import norm  # noqa: E402


def main():
    src = sys.argv[1]
    stem = os.path.splitext(os.path.basename(src))[0]
    obj = os.path.join(ROOT, 'work', 'try', stem + '.obj')
    mod = next(omf32.modules(open(obj, 'rb').read()))
    cs = mod.code_segs()
    pubs = sorted((o, n) for n, s, o in mod.publics if s in cs)
    code = bytes(mod.data[cs[0]])
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    where = addresses(os.path.basename(src))
    for fn in sys.argv[2:]:
        k = next(i for i, (o, n) in enumerate(pubs) if n.rstrip('_') == fn)
        off = pubs[k][0]
        end = pubs[k + 1][0] if k + 1 < len(pubs) else len(code)
        a, size = where[fn]
        ours = norm(code[off:end], 0)
        game = norm(img[a - B:a - B + size], 0)
        print('== %s  (ours %d, game %d)' % (fn, end - off, size))
        for i in range(max(len(ours), len(game))):
            o = ours[i] if i < len(ours) else ''
            g = game[i] if i < len(game) else ''
            print('  %-34s %s %s' % (o, ' ' if o == g else '|', g))


if __name__ == '__main__':
    main()
