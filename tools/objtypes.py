r"""TYPES records of a compiled engine object (Watcom 10.0a -d2), without a link: one line per record (index, hex,
printable tail), as tools/modtypes.py shows them for the linked EXE. For quick TYPES experiments.
  python -I tools/objtypes.py work/try/net.obj [FIRST LAST | -inc]   (-inc: the include list)"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf32  # noqa: E402


def records(obj):
    m = next(omf32.modules(open(obj, 'rb').read()))
    out = []
    for i, s in enumerate(m.segs):
        if not s or s[0] != '$$TYPES':
            continue
        b = bytes(m.data[i])
        p = 0
        while p < len(b) and b[p] > 1:      # the include table follows the records (a length < 2 = its header)
            out.append(b[p + 1:p + b[p]])
            p += b[p]
    return out


def includes(obj):
    """The include list after the type records (source + headers, as the compiler spelled them)."""
    m = next(omf32.modules(open(obj, 'rb').read()))
    b = b''.join(bytes(m.data[i]) for i, s in enumerate(m.segs) if s and s[0] == '$$TYPES')
    return re.findall(r'[\x21-\x7e]*\\[\x20-\x7e]+?\.[ch]', b.decode('latin-1'))


def main():
    if sys.argv[2:3] == ['-inc']:
        print(includes(sys.argv[1]))
        return
    recs = records(sys.argv[1])
    a, z = (int(sys.argv[2]), int(sys.argv[3])) if len(sys.argv) > 3 else (0, len(recs) - 1)
    for k, r in enumerate(recs[a:z + 1], a):
        print('%3d  %-34s %s' % (k, ' '.join('%02x' % x for x in r[:11]),
                                 ''.join(chr(x) if 32 <= x < 127 else '.' for x in r)))


if __name__ == '__main__':
    main()
