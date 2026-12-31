import collections, sys
sys.path.insert(0, 'tools')
from wtry import addresses
done = set(l.strip().upper() for l in open('src/RECOVERED.txt') if l.strip() and not l.startswith('#'))
parked = set(l.split('\t')[0].upper() for l in open('trials/PARKED.txt') if l.strip() and not l.startswith('#'))
owner = {}
for l in open('work/flat/names.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if f[2] == 'code':
        owner[f[1]] = f[4]
sm = collections.Counter(); smn = collections.Counter(); md = collections.Counter(); tot = collections.Counter(); n = collections.Counter()
for fn, (a, sz) in addresses().items():
    m = owner.get(fn, '')
    if 'MOX' not in m.upper() or 'WLIBS' in m.upper() or m.upper() in done:
        continue
    tot[m] += sz; n[m] += 1
    if sz <= 200: sm[m] += sz; smn[m] += 1
    elif sz <= 500: md[m] += sz
rows = sorted(tot, key=lambda m: -(sm[m] + md[m] * 0.5))
for m in rows[:30]:
    print('%6d small(%3d)  %6d mid  %6d total %3d routines %s %s' % (sm[m], smn[m], md[m], tot[m], n[m], m, 'PARKED' if m.upper() in parked else ''))
