"""Side-by-side line tables (line, code offset) of one module: original ORION2.EXE vs a relinked EXE.
  python -I tools/linediff.py work/standin/standin_dbg.exe "F:\\WLIBS\\fonts\\paragrph.c"   (exact line records; engine_brief LINES can miss some) """
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402
from wlocals import blocks  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def entries(exe, mod):
    g = wdbg.Dbg(exe)
    m = next(x for x in g.modules if x['name'].lower() == mod.lower())
    out = []
    for b in blocks(g, m['lines']):
        # each block: per-segment runs of (u32 offset? u16 line) pairs after a small header - decode 6-byte
        # (line u16, offset u32) records the way the raw dumps show them: "0x26 00 | 0xe6 01 00 00"
        p = 0
        while p + 6 <= len(b):
            line, off = struct.unpack_from('<HI', b, p)
            out.append((line, off))
            p += 6
    return out


def main():
    a = entries(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'), sys.argv[2])
    b = entries(sys.argv[1], sys.argv[2])
    import difflib
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag != 'equal':
            print(tag, 'orig', [(l, hex(o)) for l, o in a[i1:i2]], 'ours', [(l, hex(o)) for l, o in b[j1:j2]])


if __name__ == '__main__':
    main()
