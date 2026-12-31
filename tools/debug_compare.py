"""Compare the Watcom debug block of a relinked EXE with the original's, class by class: module list, global
symbols (order, names, addresses, kinds), address info, and the raw bytes.
  python -I tools/debug_compare.py work/standin/standin_dbg.exe"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')


def main():
    a = wdbg.Dbg(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'))
    b = wdbg.Dbg(sys.argv[1])
    ma, mb = [m['name'] for m in a.modules], [m['name'] for m in b.modules]
    print('modules: orig %d, ours %d; same list: %s' % (len(ma), len(mb), ma == mb))
    if ma != mb:
        sa, sb = set(ma), set(mb)
        print('  only in orig:', sorted(sa - sb)[:10], ' only in ours:', sorted(sb - sa)[:10])
        k = next((i for i in range(min(len(ma), len(mb))) if ma[i] != mb[i]), None)
        print('  first position that differs:', k, ma[k:k + 3] if k is not None else '', mb[k:k + 3] if k is not None else '')
    ga = [(s['name'], s['seg'], s['off'], s['kind'], ma[s['mod']] if s['mod'] < len(ma) else s['mod']) for s in a.globals]
    gb = [(s['name'], s['seg'], s['off'], s['kind'], mb[s['mod']] if s['mod'] < len(mb) else s['mod']) for s in b.globals]
    print('globals: orig %d, ours %d; same set: %s; same order: %s' % (len(ga), len(gb), set(ga) == set(gb), ga == gb))
    if set(ga) != set(gb):
        print('  only in orig:', sorted(set(ga) - set(gb))[:6])
        print('  only in ours:', sorted(set(gb) - set(ga))[:6])
    elif ga != gb:
        k = next(i for i in range(len(ga)) if ga[i] != gb[i])
        print('  first order difference at %d: orig %s / ours %s' % (k, ga[k], gb[k]))
    raw = lambda d, x, y: d.d[d.sec + x:d.sec + y]
    for label, x, y in (('modules', 'mod_off', 'gbl_off'), ('globals', 'gbl_off', 'addr_off'), ('addrs', 'addr_off', None)):
        ra = raw(a, getattr(a, x), getattr(a, y) if y else a.sec_size)
        rb = raw(b, getattr(b, x), getattr(b, y) if y else b.sec_size)
        print('raw %-8s %s (%d vs %d bytes)' % (label, 'SAME' if ra == rb else 'DIFF', len(ra), len(rb)))
    whole_a = a.d[a.start:]
    whole_b = b.d[b.start:]
    print('WHOLE DEBUG BLOCK: %s' % ('IDENTICAL' if whole_a == whole_b else 'differs (%d vs %d bytes)' % (len(whole_a), len(whole_b))))
    return 0 if whole_a == whole_b else 1


if __name__ == '__main__':
    sys.exit(main())
