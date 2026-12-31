"""rank modules by bytes in UNDRAFTED small routines (parked drafts subtracted): python -I tools/undrafted.py [max_size]"""
import re, collections, sys
lim = int(sys.argv[1]) if len(sys.argv) > 1 else 120
rows = collections.defaultdict(list)
for l in open('work/flat/names.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if f[2] == 'code':
        rows[f[4].upper()].append((int(f[0], 16), f[1]))
done = set(l.strip().upper() for l in open('src/RECOVERED.txt') if l.strip() and not l.startswith('#'))
parked = {}
for l in open('trials/PARKED.txt'):
    if l.strip() and not l.startswith('#'):
        p = l.rstrip('\r\n').split('\t'); parked[p[0].upper()] = p[1]
out = []
for mod, fs in rows.items():
    if 'MOX' not in mod or 'WLIBS' in mod or mod in done: continue
    fs.sort()
    defined = set()
    if mod in parked:
        src = open('trials/' + parked[mod], encoding='latin-1').read()
        defined = set(re.findall(r'^[a-z][\w \*]*?\b(\w+)\s*\([^;]*?\)\s*\r?\n\{', src, re.M))
    small = []
    for k, (a, n) in enumerate(fs):
        sz = fs[k + 1][0] - a if k + 1 < len(fs) else 9999
        if sz <= lim and n not in defined: small.append((n, sz))
    out.append((sum(s for _, s in small), len(small), mod, 'P' if mod in parked else ''))
for t in sorted(out, reverse=True)[:25]: print(t)
