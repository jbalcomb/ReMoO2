"""Write one module's slice of the Ghidra decompile (re/current/decompiled.c) to work/<stem>_decomp.c, using the
module's code range from work/flat/modules.tsv. A reading aid only: Ghidra inlines small callees and drops
arguments, so draft from tools/rdis.py listings and use this for structure.
  python -I tools/moddecomp.py COLONY.C        (any unique substring of the module path)"""
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def main():
    want = sys.argv[1].upper()
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'modules.tsv'),
                                                      encoding='utf-8')]
    hits = [r for r in rows if want in r[2].upper()]
    if not hits:
        sys.exit('no module matches %s' % want)
    start, size, path = hits[0]                     # the first piece of a module is its code
    lo, hi = int(start, 16), int(start, 16) + int(size)
    text = open(os.path.join(ROOT, 're', 'current', 'decompiled.c'), encoding='utf-8', errors='replace').read()
    parts = re.split(r'(?m)^(?=// ==== [0-9a-f]{8} )', text)
    out = [p for p in parts if (m := re.match(r'// ==== ([0-9a-f]{8}) ', p)) and lo <= int(m.group(1), 16) < hi]
    stem = os.path.splitext(os.path.basename(path.replace('\\', '/')))[0].lower()
    dest = os.path.join(ROOT, 'work', stem + '_decomp.c')
    open(dest, 'w', encoding='utf-8').write(''.join(out))
    print('%s: %d routines (%#x-%#x) -> %s' % (path, len(out), lo, hi, dest))


if __name__ == '__main__':
    main()
