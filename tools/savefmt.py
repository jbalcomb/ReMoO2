"""The SAVEn.GAM layout, derived from Save_Game's code (FILEDEF.C): every fwrite(ptr, size, count, fp) in order,
with the global it writes (original names), size x count and the file offset.
  python tools/savefmt.py > analysis/SAVE_FORMAT.txt     (needs capstone: run without -I)"""
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def main():
    names = {}
    for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8'):
        f = l.split('\t')
        names.setdefault(int(f[0], 16), f[1])
    start = next(a for a, n in names.items() if n == 'Save_Game')
    end = next(a for a, n in names.items() if n == 'Save_Game_Settings')
    dis = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'disflat.py'), hex(start), str(end - start)],
                         capture_output=True, text=True, check=True).stdout.splitlines()
    reg = {}
    rows = []
    for l in dis:
        mm = re.match(r'^\S*\s+[0-9a-f]{8}  [0-9a-f]+\s+(.*)$', l)
        ins = mm.group(1).split(';')[0].strip() if mm else ''
        m = re.match(r'mov (e[abcd]x), (0x[0-9a-f]+|\d+)$', ins)
        if m:
            reg[m.group(1)] = int(m.group(2), 0)
            continue
        m = re.match(r'mov (e[abcd]x), dword ptr \[(0x[0-9a-f]+)\]$', ins)
        if m:
            reg[m.group(1)] = ('*', int(m.group(2), 16))
            continue
        m = re.match(r'lea (e[abcd]x), \[ebp ([+-]) (0x[0-9a-f]+)\]$', ins)
        if m:
            reg[m.group(1)] = ('local', m.group(2) + m.group(3))
            continue
        m = re.match(r'mov (e[abcd]x), (e[abcd]x)$', ins)
        if m and m.group(2) in reg:
            reg[m.group(1)] = reg[m.group(2)]
            continue
        if 'fwrite' in l:
            rows.append((reg.get('eax'), reg.get('edx'), reg.get('ebx')))
    print('SAVEn.GAM layout (Master of Orion II 1.31), derived by tools/savefmt.py from Save_Game (L:\\MOX\\FILEDEF.C);')
    print('Load_Game reads the same items in the same order. Names = original globals; "*name" = the array the')
    print('pointer global points to. Sizes in bytes.')
    print()
    print('%8s  %-34s %6s x %-4s = %7s' % ('offset', 'item', 'size', 'n', 'bytes'))
    off = 0
    for ptr, size, cnt in rows:
        if isinstance(ptr, tuple) and ptr[0] == '*':
            what = '*' + names.get(ptr[1], hex(ptr[1]))
        elif isinstance(ptr, tuple):
            what = '(local %s)' % ptr[1]
        elif isinstance(ptr, int):
            what = names.get(ptr, hex(ptr))
        else:
            what = '(computed)'
        n = size * cnt if isinstance(size, int) and isinstance(cnt, int) else None
        print('%8s  %-34s %6s x %-4s = %7s' % (hex(off), what, size, cnt, n if n is not None else '?'))
        off += n or 0
    print('%8s  end (excluding computed items)' % hex(off))


if __name__ == '__main__':
    main()
