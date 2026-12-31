"""The data object's layout as runs: a new run starts wherever the module order (link order) restarts, i.e. at a
new segment. For each run: the Watcom library modules in it and the segment (name/class) of the same size in
their real .OBJ - which names the run's segment.   python -I tools/data_runs.py"""
import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import libmatch  # noqa: E402
import omf32  # noqa: E402
import wdbg  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
W = os.path.join(ROOT, '..', 'toolchain', 'watcom106', 'LIB386')


def runs(g):
    code_order = []
    for s, o, sz, m in sorted(g.addrs(), key=lambda x: (x[0], x[1])):
        if s == 1 and m not in code_order:
            code_order.append(m)
    rank = {m: k for k, m in enumerate(code_order)}
    out = []
    prev = None
    for o, sz, m in sorted((o, sz, m) for s, o, sz, m in g.addrs() if s == 2):
        r = rank.get(m, -1)
        if prev is None or r < prev:
            out.append([])
        out[-1].append((o, sz, m))
        prev = r
    return out


def main():
    g = wdbg.Dbg(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'))
    lib = {}
    for f in (os.path.join('DOS', 'CLIB3R.LIB'), 'MATH387R.LIB', 'MATH3R.LIB', 'PLIB3R.LIB'):
        for m in omf32.modules(open(os.path.join(W, f), 'rb').read()):
            lib.setdefault(libmatch.stem(m.name), m)
    for k, run in enumerate(runs(g)):
        segs = collections.Counter()
        others = []
        for o, sz, m in run:
            nm = g.modules[m]['name']
            lm = lib.get(libmatch.stem(nm))
            if lm:
                cand = [s[0] + '/' + s[2] for s in lm.segs[1:] if s and s[1] == sz]
                segs.update(cand[:1] or ['?%d' % sz])
            elif len(others) < 3:
                others.append(nm.replace('\\', '/').rsplit('/', 1)[-1])
        print('run %2d %06x %7d bytes %3d modules | lib segments %s | others e.g. %s' % (
            k, run[0][0], run[-1][0] + run[-1][1] - run[0][0], len(run), dict(segs.most_common(3)), others))


if __name__ == '__main__':
    main()
