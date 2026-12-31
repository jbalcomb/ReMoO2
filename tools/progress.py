"""Recovery progress per executable: modules recovered as C (src/RECOVERED.txt) against all modules of the debug
address map, and their bytes (code object + data object, the address map's ranges, BSS included) - in total and
split into game (D:\\MOX, L:\\MOX), engine (WLIBS) and the rest (Watcom C library, Miles, Smacker, Greenleaf, asm).
  python -I tools/progress.py"""
import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def group(name):
    u = name.upper()
    if 'WLIBS' in u:
        return 'engine'
    if '\\MOX\\' in u:
        return 'game'
    return 'other'


def main():
    g = wdbg.Dbg(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'))
    done = set(l.strip().upper() for l in open(os.path.join(ROOT, 'src', 'RECOVERED.txt'))
               if l.strip() and not l.startswith('#'))
    size = collections.Counter()
    for seg, off, n, mod in g.addrs():
        size[g.modules[mod]['name']] += n
    rows = []
    for grp in ('game', 'engine', 'other', None):
        mods = [m['name'] for m in g.modules if grp is None or group(m['name']) == grp]
        dm = [m for m in mods if m.upper() in done]
        tb, db = sum(size[m] for m in mods), sum(size[m] for m in dm)
        rows.append((grp or 'ALL', len(dm), len(mods), db, tb))
    print('ORION2.EXE 1.31 progress (bytes = code + data incl. BSS, from the debug address map):')
    for grp, nd, nm, db, tb in rows:
        print('  %-6s modules %3d / %3d   bytes %9s / %9s = %6.2f%%' % (grp, nd, nm, '{:,}'.format(db),
                                                                    '{:,}'.format(tb), 100.0 * db / tb if tb else 0))
    # routine level: recovered game modules count whole, parked drafts their identical routines
    # (work/routines.tsv from tools/routines.py); code bytes only. One routine = one address in one module: static
    # names repeat across modules (Update_Fields), and one address can carry two names (Govt_Anim / Govt_Anims).
    rows, ends = [], {}
    for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8'):
        f = l.rstrip('\n').split('\t')
        if f[2] == 'code':
            rows.append((int(f[0], 16), f[1], f[4].upper()))
    adr = sorted(set(r[0] for r in rows))
    nxt = dict(zip(adr, adr[1:]))
    mods = [(int(f[0], 16), int(f[1])) for f in (l.split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'modules.tsv'), encoding='utf-8'))]
    end = lambda a: min([o + n for o, n in mods if o <= a < o + n] or [nxt.get(a, a)])
    names, sizes = collections.defaultdict(set), {}
    for a, fn, m in rows:
        if group(m) == 'game':
            names[m, a].add(fn)
            sizes[m, a] = min(nxt.get(a, a), end(a)) - a
    tsv, park = os.path.join(ROOT, 'work', 'routines.tsv'), {}
    if os.path.exists(tsv):
        for l in open(tsv):
            f = l.rstrip('\n').split('\t')
            park[f[0].upper()] = (int(f[3]), set((f[6] if len(f) > 6 else '').split()))
    n = len(names); b = sum(sizes.values())
    nd = ps = bd = pb = 0
    for (m, a), ns in names.items():
        if m in done:
            nd += 1; bd += sizes[m, a]
        elif m in park and not ns & park[m][1]:
            ps += 1; pb += sizes[m, a]
    for m, (tot, _) in park.items():     # a routine the draft does not have must not pass as identical
        have = sum(1 for k in names if k[0] == m)
        if m not in done and tot < have:
            print('  note: %s draft has %d of %d routines' % (m, tot, have)); ps -= have - tot
    print('  game routines identical: %d + %d parked = %d / %d   code bytes %s / %s = %.2f%%' % (
        nd, ps, nd + ps, n, '{:,}'.format(bd + pb), '{:,}'.format(b), 100.0 * (bd + pb) / b))


if __name__ == '__main__':
    main()
