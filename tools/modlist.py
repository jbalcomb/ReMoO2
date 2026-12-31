"""list one module's routines with sizes: python -I tools/modlist.py MODULE [max_size]"""
import sys
mod = sys.argv[1].upper(); lim = int(sys.argv[2]) if len(sys.argv) > 2 else 99999
r = []
for l in open('work/flat/names.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if f[2] == 'code' and f[4].upper().endswith('\\' + mod + '.C'):
        r.append((int(f[0], 16), f[1], f[3]))
r.sort()
for k, (a, n, st) in enumerate(r):
    sz = r[k + 1][0] - a if k + 1 < len(r) else -1
    if sz <= lim:
        print('%x %4d %s %s' % (a, sz, st, n))
