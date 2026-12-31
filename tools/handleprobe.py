"""How many symbol handles of the current 25-handle buffer are used after a module's includes (PLAYBOOK SYMBOL
HANDLES). Compiles the draft's leading #include / #pragma lines in the module's src directory, followed by k
`extern int` fillers and a run of ints with ascending hashes; the first k where the run splits gives the count.
  python -I tools/handleprobe.py trials/t42_fields.draft src/WLIBS/fields
Then: free slots in the first buffer = 25 - used; plan the globals' buffers and check with tools/objglob.py."""
import os
import sys

sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
from bssplan import hashpjw  # noqa: E402
import objglob  # noqa: E402
import wtry  # noqa: E402


def main():
    draft, srcdir = sys.argv[1], sys.argv[2]
    head = []
    for l in open(draft, encoding='latin-1'):
        if l.startswith('#include') or l.startswith('#pragma') or l.startswith('#define') or not l.strip():
            head.append(l)
        elif l.startswith('/*') or l.startswith('   '):
            continue
        else:
            break
    names, h, i = [], -1, 0
    while True:
        n = 'q%d' % i
        i += 1
        if h < hashpjw(n) < 236:
            names.append(n)
            h = hashpjw(n)
            if h > 230:
                break
    wtry.WAT = os.path.abspath(os.path.join(wtry.ROOT, '..', 'toolchain', 'watcom100a'))
    src = os.path.join(srcdir, 'handleprobe_tmp.c')
    try:
        for k in range(0, 26):
            open(src, 'w', encoding='latin-1').write(''.join(head) + ''.join('extern int filler%d;\n' % j for j in range(k)) +
                                                     ''.join('int %s;\n' % n for n in names))
            obj = wtry.compile_c(src, '-d2 -5r -zq -bt=dos', os.path.join(wtry.ROOT, 'work', 'try'), in_srcdir=True)
            o = [n for n in objglob.obj_order(obj) if n in names]
            if o[0] != names[0]:
                used = 25 - k - names.index(o[0])
                print('%d handles used after the includes -> %d free in the first buffer' % (used, 25 - used))
                return
        print('no split found (probe run too short)')
    finally:
        if os.path.exists(src):
            os.remove(src)


if __name__ == '__main__':
    main()
