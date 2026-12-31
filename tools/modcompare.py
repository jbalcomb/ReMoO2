"""Compare one module's demand-loaded debug classes (LOCALS, TYPES, LINES) between the original ORION2.EXE and a
relinked EXE, block by block, raw bytes (engine modules carry all three; game modules none).
  python -I tools/modcompare.py work/standin/standin_dbg.exe "F:\\WLIBS\\special\\random.c" [-v]"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402
from wlocals import blocks  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def main():
    exe, mod = sys.argv[1], sys.argv[2]
    verbose = '-v' in sys.argv
    a = wdbg.Dbg(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'))
    b = wdbg.Dbg(exe)
    ma = next(m for m in a.modules if m['name'].lower() == mod.lower())
    mb = next(m for m in b.modules if m['name'].lower() == mod.lower())
    same_all = True
    for cls in ('locals', 'types', 'lines'):
        ba, bb = blocks(a, ma[cls]), blocks(b, mb[cls])
        same = ba == bb
        same_all &= same
        print('%-7s %s (%d vs %d blocks, %d vs %d bytes)' % (cls, 'SAME' if same else 'DIFF', len(ba), len(bb),
                                                             sum(map(len, ba)), sum(map(len, bb))))
        if not same and verbose:
            for k in range(max(len(ba), len(bb))):
                xa = ba[k] if k < len(ba) else b''
                xb = bb[k] if k < len(bb) else b''
                if xa != xb:
                    i = next((j for j in range(min(len(xa), len(xb))) if xa[j] != xb[j]), min(len(xa), len(xb)))
                    print('  block %d first difference at +%#x' % (k, i))
                    print('    orig %s' % xa[max(0, i - 8):i + 24].hex(' '))
                    print('    ours %s' % xb[max(0, i - 8):i + 24].hex(' '))
                    break
    return 0 if same_all else 1


if __name__ == '__main__':
    sys.exit(main())
