"""Try every order of a function's declaration block, scored by wtry's 'bytes differ' (and size).
  python work/perm.py FILE FUNC OPTS [--keep]
The block = the lines after the function's opening brace up to the first blank line."""
import itertools
import re
import subprocess
import sys

path, func, opts = sys.argv[1], sys.argv[2], sys.argv[3]
keep = '--keep' in sys.argv
src = open(path, newline='').read()
m = re.search(r'\n[^\n]*\b' + re.escape(func) + r'\([^\n]*\)\n\{\n', src)
assert m, func
start = m.end()
end = src.index('\n\n', start) + 1
decls = src[start:end].splitlines(True)
pat = None
for a in sys.argv[4:]:
    if a.startswith('--only='):
        pat = a[7:]
idx = [i for i, d in enumerate(decls) if pat is None or re.search(pat, d)]
assert len(idx) <= 6, '%d lines = too many orders; narrow with --only=REGEX' % len(idx)


def score(text):
    open(path, 'w', newline='').write(text)
    r = subprocess.run([sys.executable, '-I', 'tools/wtry.py', path, '-O' + opts], capture_output=True, text=True)
    for l in r.stdout.splitlines():
        if l.split()[:1] == [func]:
            if 'SAME' in l:
                return 0, l.strip()
            n = re.search(r'(\d+) bytes differ \(ours (\d+), game (\d+)', l)
            return abs(int(n.group(2)) - int(n.group(3))) * 1000 + int(n.group(1)), l.strip()
    return 99999, r.stdout[-300:]


best = None
for p in itertools.permutations([decls[i] for i in idx]):
    d = list(decls)
    for i, x in zip(idx, p):
        d[i] = x
    t = src[:start] + ''.join(d) + src[end:]
    s, line = score(t)
    if best is None or s < best[0]:
        best = (s, t, line)
        print(s, line, flush=True)
    if s == 0:
        break
open(path, 'w', newline='').write(best[1] if keep else src)
print('best', best[0], best[2])
