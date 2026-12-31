"""List one module's raw debug TYPES records (index, kind, payload, printable text) for the original ORION2.EXE
and optionally a relinked EXE side by side - to see which typedefs / scalars / procedure types differ.
  python -I tools/modtypes.py "F:\\WLIBS\\special\\random.c" [work/standin/standin_dbg.exe]"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402
from wlocals import blocks  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def records(exe, mod):
    g = wdbg.Dbg(exe)
    m = next(m for m in g.modules if m['name'].lower() == mod.lower())
    out = []
    for b in blocks(g, m['types']):
        p = 0
        while p < len(b) and b[p] > 1:      # the include table follows the records (a length < 2 = its header)
            r = b[p:p + b[p]]
            out.append('%02x %-28s %s' % (r[1], r[2:].hex(' ')[:28],
                                          bytes(c for c in r[2:] if 32 <= c < 127).decode()))
            p += b[p]
    return out


def includes(exe, mod):
    """The include list the compiler appends after the type records (absolute paths of the source + headers)."""
    g = wdbg.Dbg(exe)
    m = next(m for m in g.modules if m['name'].lower() == mod.lower())
    b = b''.join(blocks(g, m['types']))
    n = int.from_bytes(b[2:6], 'little') if len(b) > 6 else 0
    cnt = int.from_bytes(b[n + 2:n + 4], 'little') if len(b) > n + 4 else 0
    names = [x.decode('latin-1') for x in b[n + 4 + 2 * cnt:].split(bytes(1)) if x]   # count, offsets, names
    if names and not re.match(r'[A-Za-z]:\\|\\', names[0]):   # a longer table (smckplay.c: radmal.i holds code)
        m = re.search(rb'[A-Za-z]:\\', b[n:])
        names = [x.decode('latin-1') for x in b[n + m.start():].split(bytes(1)) if x] if m else names
    return names


def main():
    mod = sys.argv[1]
    print('includes (original):', includes(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'), mod))
    if len(sys.argv) > 2:
        print('includes (ours):    ', includes(sys.argv[2], mod))
    a = records(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'), mod)
    b = records(sys.argv[2], mod) if len(sys.argv) > 2 else []
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else ''
        y = b[i] if i < len(b) else ''
        print('%3d %s %-60s | %s' % (i, ' ' if x == y else '*', x, y))


if __name__ == '__main__':
    main()
