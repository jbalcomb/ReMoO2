"""Routine-level progress of parked game drafts (trials/PARKED.txt): each draft is copied to its src path, compiled
and compared by tools/wtry.py (game options), then removed again - check.sh refuses unlisted src files. A module
counts in progress.py only when the whole EXE stays identical; this counts the routines already identical inside the
drafts that are not there yet. Results -> work/routines.tsv (module, draft, same, total, same bytes, total bytes,
differing routines).
  python -I tools/routines.py [MODULE-substring ...]   (default: all parked drafts)"""
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from wtry import addresses  # noqa: E402

OPTS = '-O-oaxs -3r -zq -bt=dos'
TSV = os.path.join(ROOT, 'work', 'routines.tsv')


def src_path(mod):
    return os.path.join(ROOT, 'src', mod[3:].replace('\\', os.sep))   # D:\MOX\OTHERS\X.C -> src\MOX\OTHERS\X.C


def measure(mod, draft, opts=OPTS):
    dst = src_path(mod)
    if os.path.exists(dst):
        raise SystemExit('%s exists - recovered or WIP left in src; not touching it' % dst)
    shutil.copyfile(os.path.join(ROOT, 'trials', draft), dst)
    try:
        r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'wtry.py'), dst, opts],
                           capture_output=True, text=True, cwd=ROOT)
    finally:
        os.remove(dst)
    where = addresses(os.path.basename(dst))
    same, diff = [], []
    for l in r.stdout.splitlines():
        m = re.match(r'  (\S+)\s+(SAME|\d+ bytes differ)', l)
        if m:
            (same if m.group(2) == 'SAME' else diff).append(m.group(1))
    if not same and not diff:
        return None, r.stdout + r.stderr
    sb = sum(where[n][1] for n in same if n in where)
    tb = sb + sum(where[n][1] for n in diff if n in where)
    return (len(same), len(same) + len(diff), sb, tb, diff), ''


def main():
    want = [a.upper() for a in sys.argv[1:]]
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'trials', 'PARKED.txt'))
            if l.strip() and not l.startswith('#')]
    old = {}
    if os.path.exists(TSV):
        for l in open(TSV):
            f = l.rstrip('\n').split('\t')
            old[f[0]] = f
    for row in rows:
        mod, draft = row[0], row[1]
        opts = '-O' + row[2] if len(row) > 2 else OPTS
        if want and not any(w in mod.upper() for w in want):
            continue
        res, err = measure(mod, draft, opts)
        if res is None:
            print('%-28s %s: no result\n%s' % (mod, draft, err[-600:]))
            continue
        s, t, sb, tb, diff = res
        old[mod] = [mod, draft, str(s), str(t), str(sb), str(tb), ' '.join(diff)]
        print('%-28s %3d / %3d routines  %6d / %6d bytes  %s' % (mod, s, t, sb, tb, ' '.join(diff)))
    live = set(r[0] for r in rows)
    with open(TSV, 'w') as f:
        for mod in sorted(old):
            if mod in live:
                f.write('\t'.join(old[mod]) + '\n')


if __name__ == '__main__':
    main()
