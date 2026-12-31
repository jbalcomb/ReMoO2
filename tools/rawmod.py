r"""Byte-compare one module's demand-loaded debug blocks (types, locals, lines) between the original ORION2.EXE and a
relinked EXE: prints the first differing offset per class with both sides' bytes around it.
  python -I tools/rawmod.py "F:\WLIBS\smack\smckplay.c" [work/standin/standin_dbg.exe]"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402
from wlocals import blocks  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def raw(exe, mod):
    g = wdbg.Dbg(exe)
    m = next(m for m in g.modules if m['name'].lower() == mod.lower())
    return {k: b''.join(blocks(g, m[k])) for k in ('types', 'locals', 'lines') if k in m}


def main():
    mod = sys.argv[1]
    a = raw(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'), mod)
    b = raw(sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, 'work', 'standin', 'standin_dbg.exe'), mod)
    for k in a:
        x, y = a[k], b.get(k, b'')
        if x == y:
            print('%-6s SAME (%d bytes)' % (k, len(x)))
            continue
        i = next((i for i in range(min(len(x), len(y))) if x[i] != y[i]), min(len(x), len(y)))
        print('%-6s DIFF (%d vs %d bytes), first at %d' % (k, len(x), len(y), i))
        print('   orig', x[max(0, i - 16):i + 32].hex(' '))
        print('   ours', y[max(0, i - 16):i + 32].hex(' '))


if __name__ == '__main__':
    main()
