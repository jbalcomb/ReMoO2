"""Remaining (not yet recovered) GAME modules with their code and data bytes, smallest code first (pick targets).
  python -I tools/remaining.py [| sort -k2 -n -r]   (second column = data bytes)"""
import collections, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import wdbg
g = wdbg.Dbg(os.path.join('..', 'game', 'official_131', 'ORION2.EXE'))
done = set(l.strip().upper() for l in open('src/RECOVERED.txt') if l.strip() and not l.startswith('#'))
code = collections.Counter(); data = collections.Counter()
for seg, off, n, mod in g.addrs():
    nm = g.modules[mod]['name']
    (code if seg == 1 else data)[nm] += n
rows = []
for m in g.modules:
    nm = m['name']
    if '\\MOX\\' in nm.upper() and nm.upper() not in done:
        rows.append((code[nm], data[nm], nm))
rows.sort()
for c, d, nm in rows:
    print('%7d %7d  %s' % (c, d, nm))
