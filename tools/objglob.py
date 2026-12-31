r"""globorder.py without a link: compile one engine module (Watcom 10.0a, -d2 -5r) and read its globals' debug
order straight from the object's $$SYMBOLS records (MODULE386 = 0x12, in emission order), side by side with the
original EXE's order, hash runs marked as in globorder.py. Seconds per try - for planning a module's
symbol-handle buffers (PLAYBOOK, video.c).
  python -I tools/objglob.py "F:\WLIBS\video\video.c" src/WLIBS/video/video.c [-only-diff]"""
import os
import sys

sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
import omf32  # noqa: E402
import wtry  # noqa: E402
from globorder import order, runs  # noqa: E402


def obj_order(obj):
    m = next(omf32.modules(open(obj, 'rb').read()))
    out = []
    for i, s in enumerate(m.segs):
        if not s or s[0] != '$$SYMBOLS':
            continue
        b = bytes(m.data[i])
        p = 0
        while p < len(b) and b[p]:
            n, k = b[p], b[p + 1]
            if k == 0x12:                                   # MODULE386: name after offset, seg, type index
                r = b[p:p + n]
                q = 8 + (2 if r[8] & 0x80 else 1)
                out.append(r[q:].decode('latin-1'))
            p += n
    return out


def main():
    mod, src = sys.argv[1], sys.argv[2]
    wtry.WAT = os.path.abspath(os.path.join(wtry.ROOT, '..', 'toolchain', 'watcom100a'))
    obj = wtry.compile_c(src, '-d2 -5r -zq -bt=dos', os.path.join(wtry.ROOT, 'work', 'try'), in_srcdir=True)
    a = runs(order(os.path.join('..', 'game', 'official_131', 'ORION2.EXE'), mod))
    b = runs(obj_order(obj))
    print('%-30s   %s' % ('original', 'ours (object)'))
    same = 0
    for i in range(max(len(a), len(b))):
        x, y = a[i] if i < len(a) else '', b[i] if i < len(b) else ''
        same += x == y
        if '-only-diff' not in sys.argv or x != y:
            print('%-30s %s %s' % (x, '  ' if x == y else '!=', y))
    print('%d of %d in place' % (same, len(a)))


if __name__ == '__main__':
    main()
