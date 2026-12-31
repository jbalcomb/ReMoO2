"""Try a function definition at every other top-level position of a C file and rank the positions by the wtry
score of the named functions (Watcom's choices can depend on what was compiled before a routine).
  python -I tools/moveblock.py SRC.c MOVED_FUNC FUNC[,FUNC..] [-keep]      (default options: game modules)"""
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
OPTS = '-oaxs -3r -zq -bt=dos'
DEF = r'\n(?:(?:static )?(?:unsigned )?(?:short|char|void|int|long|struct \w+)[ *]*)\w+\([^;{]*\)\n\{\n'


def score(src, funcs):
    out = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'wtry.py'), src, '-O' + OPTS],
                         capture_output=True, text=True, cwd=ROOT).stdout
    total = 0
    for f in funcs:
        line = [l for l in out.splitlines() if l.strip().startswith(f + ' ')]
        if not line:
            return None
        rest = line[0].strip()[len(f):].strip()
        total += 0 if rest.startswith('SAME') else int(rest.split()[0])
    return total


def main():
    src, moved, funcs = sys.argv[1], sys.argv[2], sys.argv[3].split(',')
    original = open(src, 'rb').read()
    text = original.decode('latin-1').replace('\r\n', '\n')
    m = re.search(r'\n(?:(?:static )?(?:unsigned )?(?:short|char|void|int|long|struct \w+)[ *]*)%s\([^;{]*\)\n\{\n.*?\n\}\n'
                  % re.escape(moved), text, re.S)
    blk = m.group(0)[1:]
    rest = text[:m.start() + 1] + text[m.end():]
    starts = [s.start() + 1 for s in re.finditer(DEF, rest)]
    results = []
    try:
        for pos in starts + [len(rest)]:
            variant = rest[:pos] + blk + '\n' + rest[pos:]
            open(src, 'w', newline='\n', encoding='latin-1').write(variant)
            n = score(src, funcs)
            nxt = re.match(r'[^\n(]*?(\w+)\(', rest[pos:pos + 200])
            results.append((n if n is not None else 10 ** 9, nxt.group(1) if nxt else 'END', variant))
    finally:
        open(src, 'wb').write(original)
    results.sort(key=lambda r: r[0])
    for n, before, v in results[:8]:
        print('%6s  before %s' % (n, before))
    if '-keep' in sys.argv:
        open(src, 'w', newline='\n', encoding='latin-1').write(results[0][2])
        print('kept')


if __name__ == '__main__':
    main()
