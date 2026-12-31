"""savediff.py A.GAM B.GAM [MAX] - two saves compared by content: table, entry, offset inside the entry, both values.
The layout is read from Save_Game in trials/t125_filedef.c (the fwrite calls), so it cannot go stale."""
import os, re, sys
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
s = open(os.path.join(R, 'trials', 't125_filedef.c'), encoding='latin-1').read(); s = s[s.index('void Save_Game('):]
L = []; o = 0
for m in re.finditer(r'fwrite\((.+?), (\d+), (\d+), f\)', s): L.append((o, m[1].lstrip('&'), int(m[2]), int(m[3]))); o += int(m[2]) * int(m[3])
a, b = (open(p, 'rb').read() for p in sys.argv[1:3]); n = int(sys.argv[3]) if len(sys.argv) > 3 else 60
print('date', *(int.from_bytes(v[0x29:0x2d], 'little') for v in (a, b))); d = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]; print(len(d), 'bytes differ'); last = None; k = 0
for i in d:
    t = [x for x in L if x[0] <= i][-1]; e, f = divmod(i - t[0], t[2])
    if t[3] == 1: e, f = 0, i - t[0]
    if last and last[:2] == (t[1], e) and f == last[2] + 1: last = (t[1], e, f); print(' %02x/%02x' % (a[i], b[i]), end=''); continue
    k += 1
    if k > n: break
    last = (t[1], e, f); print('\n%-24s %4d  +0x%03x  %02x/%02x' % (t[1], e, f, a[i], b[i]), end='')
print()
