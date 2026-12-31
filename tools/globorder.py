r"""Print one module's globals in debug-list order, original and relinked side by side, with each name's
hashpjw % 241 and a mark where the hash run restarts (= a new symbol-handle buffer; equal hashes may share one).
The debug list and _BSS both follow the handle buffers (PLAYBOOK, OQ6): use it to see which buffer split moved.
Run from moo2/:  python -I tools/globorder.py "F:\WLIBS\x\y.c" [work/standin/standin_dbg.exe]"""
import sys
import os
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
import wdbg  # noqa
from wlocals import locals_of, Types, blocks  # noqa
from bssplan import hashpjw  # noqa


def order(exe, name):
    g = wdbg.Dbg(exe)
    m = next(x for x in g.modules if x['name'].lower() == name.lower())
    ty = Types(blocks(g, m['types']))
    return [r[3] for r in locals_of(g, m, ty, with_blocks=True) if r[0] == 'var']


def runs(names):
    out, prev = [], -1
    for n in names:
        h = hashpjw(n)
        out.append('%s%-24s %3d' % ('|' if h < prev else ' ', n, h))
        prev = h
    return out


if __name__ == '__main__':
    a = runs(order(os.path.join('..', 'game', 'official_131', 'ORION2.EXE'), sys.argv[1]))
    b = runs(order(sys.argv[2] if len(sys.argv) > 2 else 'work/standin/standin_dbg.exe', sys.argv[1]))
    print('%-30s   %s' % ('original', 'ours'))
    for i in range(max(len(a), len(b))):
        x, y = a[i] if i < len(a) else '', b[i] if i < len(b) else ''
        print('%-30s %s %s' % (x, '  ' if x == y else '!=', y))
