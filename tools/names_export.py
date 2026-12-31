"""Original names from the Watcom debug info -> work/flat/names.tsv for Ghidra (tools/ghidra/ApplyDebugNames.java).
Columns: address (hex, flat image)  C name  kind (code / data)  static (0/1)  module (source path)  linker name.
Watcom register-convention names: code 'Name_' -> C 'Name', data '_name' -> C 'name' (the linker name is kept)."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
BASE = {1: 0x10000, 2: 0x170000}                      # LE object bases (tools/le_info.py)


def c_name(sym):
    n = sym['name']
    if sym['kind'] & 4 and n.endswith('_'):
        return n[:-1]
    if sym['kind'] & 2 and n.startswith('_') and len(n) > 1:
        return n[1:]
    return n


def main():
    exe = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE')
    g = wdbg.Dbg(exe)
    rows = []
    for s in g.globals:
        va = BASE[s['seg']] + s['off']
        rows.append((va, c_name(s), 'code' if s['kind'] & 4 else 'data', 1 if s['kind'] & 1 else 0,
                     g.modules[s['mod']]['name'], s['name']))
    rows.sort()
    out = os.path.join(ROOT, 'work', 'flat', 'names.tsv')
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        for r in rows:
            f.write('%08x\t%s\t%s\t%d\t%s\t%s\n' % r)
    mods = os.path.join(ROOT, 'work', 'flat', 'modules.tsv')       # code ranges per module, for plate comments
    with open(mods, 'w', encoding='utf-8', newline='\n') as f:
        for seg, off, size, mod in g.addrs():
            f.write('%08x\t%d\t%s\n' % (BASE[seg] + off, size, g.modules[mod]['name']))
    dup = len(rows) - len({r[1] for r in rows})
    print('%d names (%d code, %d data), %d duplicate C names (statics in several modules) -> %s' % (
        len(rows), sum(1 for r in rows if r[2] == 'code'), sum(1 for r in rows if r[2] == 'data'), dup, out))


if __name__ == '__main__':
    main()
