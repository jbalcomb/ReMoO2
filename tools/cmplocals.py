r"""Compare one module's LOCALS debug records (routine records, locals, blocks) between the original ORION2.EXE and
a relinked EXE: decoded rows that differ and the first raw byte difference. A routine record's type index tells
K&R `f()` (72 rr 00) from `f(void)`. Run from moo2/:  python -I tools/cmplocals.py "F:\WLIBS\x\y.c" work/standin/standin_dbg.exe"""
import sys
import os
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
import wdbg  # noqa
from wlocals import locals_of, Types, blocks  # noqa


def get(exe, name):
    g = wdbg.Dbg(exe)
    m = next(x for x in g.modules if x['name'].lower() == name.lower())
    ty = Types(blocks(g, m['types']))
    raw = b''.join(blocks(g, m['locals']))
    return locals_of(g, m, ty, with_blocks=True), raw


a, ra = get(os.path.join('..', 'game', 'official_131', 'ORION2.EXE'), sys.argv[1])
b, rb = get(sys.argv[2], sys.argv[1])
print('raw locals bytes', len(ra), len(rb))
for x, y in zip(a, b):
    if x != y:
        print('O', x)
        print('U', y)
print('rows', len(a), len(b))
for i in range(min(len(ra), len(rb))):
    if ra[i] != rb[i]:
        print('first raw diff at', i, ra[max(0, i - 16):i + 16].hex(), rb[max(0, i - 16):i + 16].hex())
        break
