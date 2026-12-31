r"""Disassemble every routine of one game module separately, in address order (a jump table inside one routine does
not stop the disassembly of the next), compact: address low 5 digits + instruction (+ symbol comment).
  python tools/moddis.py "D:\MOX\OTHERS\HAROLD.C" > work/harold_dis.txt      (WITHOUT -I: capstone)"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from wtry import addresses, ROOT  # noqa: E402


def main():
    mod = sys.argv[1]
    where = addresses(mod.split('\\')[-1])
    rows = []
    for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8'):
        f = l.rstrip('\n').split('\t')
        if f[4].upper() == mod.upper() and f[2] == 'code' and f[1] in where:
            rows.append((where[f[1]][0], where[f[1]][1], f[1], f[3]))
    for ad, n, name, kind in sorted(rows):
        print('==== %s%s %#x %d' % (name, ' (static)' if kind == '1' else '', ad, n))
        out = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'disflat.py'), hex(ad), str(n)],
                             capture_output=True, text=True, cwd=ROOT).stdout
        for l in out.splitlines():
            p = l.split(None, 2)
            if len(p) == 3:
                print(p[0][-5:], ' '.join(p[2].split()))


if __name__ == '__main__':
    main()
