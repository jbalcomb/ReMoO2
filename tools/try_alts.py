"""Try alternative texts for one snippet, scored per named function by wtry.
  python work/try_alts.py FILE OPTS SPEC.py   (SPEC: OLD = '...'; ALTS = ['...', ...]; FUNCS = [...]) [--keep N]"""
import re
import subprocess
import sys

path, opts, spec = sys.argv[1], sys.argv[2], sys.argv[3]
keep = int(sys.argv[sys.argv.index('--keep') + 1]) if '--keep' in sys.argv else None
g = {}
exec(open(spec).read(), g)
src = open(path, newline='', encoding='latin-1').read()
assert g['OLD'] in src, 'OLD not found'
for k, alt in enumerate(g['ALTS']):
    t = src.replace(g['OLD'], alt, 1)
    open(path, 'w', newline='', encoding='latin-1').write(t)
    r = subprocess.run([sys.executable, '-I', 'tools/wtry.py', path, '-O' + opts], capture_output=True, text=True)
    res = []
    for l in r.stdout.splitlines():
        if l.split()[:1] and l.split()[0] in g['FUNCS']:
            res.append(re.sub(r'\s+', ' ', l.strip()))
    if not res:
        res = [r.stdout[-200:]]
    print(k, ' | '.join(res))
open(path, 'w', newline='', encoding='latin-1').write(src.replace(g['OLD'], g['ALTS'][keep], 1) if keep is not None else src)
