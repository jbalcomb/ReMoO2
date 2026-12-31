"""routine_table.py [OUT.tsv]: every routine of the game modules with its state, measured from the COMMITTED files (default docs/ROUTINES.tsv).
Columns: module, file, routine, state, bytes, differing bytes, length difference (ours - game).
state: linked = its module is built from source in the EXE (src/); exact = identical, module still a draft (trials/); open = not identical yet.
A SAME (rel) of tools/wtry.py counts as exact.  About 5 seconds."""
import os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); os.chdir(ROOT); sys.path.insert(0, 'tools')
from wtry import addresses  # noqa: E402
OUT = sys.argv[1] if len(sys.argv) > 1 else 'docs/ROUTINES.tsv'
git = lambda p: subprocess.run(['git', 'show', 'HEAD:' + p], capture_output=True, check=True).stdout
rows = [l.split('\t') for l in git('trials/PARKED.txt').decode('latin-1').replace('\r', '').split('\n') if l.strip() and l[0] != '#']
TMP = tempfile.mkdtemp(); R = []


def one(r):
    m = r[0].split('\\')[-1].lower(); d = os.path.join(TMP, r[1]); os.makedirs(d + '/obj'); open(d + '/' + m, 'wb').write(git('trials/' + r[1]))
    x = subprocess.run([sys.executable, '-I', 'tools/wtry.py', d + '/' + m, '-O' + (r[2] if len(r) > 2 and r[2] else '-oaxs -3r -zq -bt=dos')], capture_output=True, text=True, env=dict(os.environ, WTRY_OBJDIR=d + '/obj')).stdout
    w = addresses(m); L = []
    for q in re.finditer(r'^  (\S+)\s+(?:(SAME)|(\d+) bytes differ(?: \(ours (\d+), game (\d+)\))?)', x, re.M):
        L.append((r[0], 'trials/' + r[1], q[1], 'exact' if q[2] else 'open', w[q[1]][1] if q[1] in w else 0, 0 if q[2] else int(q[3]), int(q[4]) - int(q[5]) if q[4] else 0))
    if not L: print('no result:', r[1], file=sys.stderr)
    return L


with ThreadPoolExecutor(8) as ex:
    for L in ex.map(one, rows): R += L
DONE = {l.strip().upper() for l in open('src/RECOVERED.txt', encoding='latin-1') if l.strip() and l[0] != '#'}
C = [f for f in (l.rstrip('\n').split('\t') for l in open('work/flat/names.tsv', encoding='utf-8')) if f[2] == 'code']
A = sorted({int(f[0], 16) for f in C}); NEXT = dict(zip(A, A[1:])); seen = set()
for f in C:
    a = int(f[0], 16); m = f[4].upper()
    if m not in DONE or a in seen: continue                                    # an address with two names counts once
    seen.add(a); R.append((f[4], 'src' + f[4][2:].replace('\\', '/') if f[4][:2] == 'D:' else 'src/ (engine)', f[1], 'linked', NEXT.get(a, a) - a, 0, 0))
R.sort(key=lambda r: (r[0], r[2]))
open(OUT, 'w').write('module\tfile\troutine\tstate\tbytes\tdiffering\tlength\n' + ''.join('%s\t%s\t%s\t%s\t%d\t%d\t%+d\n' % r for r in R))
for s in ('linked', 'exact', 'open'): print('%-7s %5d routines %8d bytes' % (s, sum(r[3] == s for r in R), sum(r[4] for r in R if r[3] == s)))
