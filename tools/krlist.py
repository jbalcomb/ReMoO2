r"""List a module's routines whose debug type is K&R `f()` (no parameter types) - in the original EXE or a relinked
one - so the definitions can be written `f()` instead of `f(void)` in one pass (fields.c, 10/28).
  python -I tools/krlist.py "F:\WLIBS\fields\fields.c" [EXE]"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402
from wlocals import locals_of, Types, blocks  # noqa: E402


def main():
    mod = sys.argv[1]
    exe = sys.argv[2] if len(sys.argv) > 2 else os.path.join('..', 'game', 'official_131', 'ORION2.EXE')
    g = wdbg.Dbg(exe)
    m = next(x for x in g.modules if x['name'].lower() == mod.lower())
    rows = locals_of(g, m, Types(blocks(g, m["types"])))
    kr = [r[3] for r in rows if r[0] == 'rtn' and r[4].endswith('()')]
    print('%d K&R routines: %s' % (len(kr), ' '.join(kr)))


if __name__ == '__main__':
    main()
