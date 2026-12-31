"""bisect.py TRIAL REF.GAM STEPSFILE FUNCS.txt [ROUNDS]: which routine of TRIAL changes the save. Splits FUNCS.txt in 4, plays each quarter
alone (only those routines ours), prints the result, writes the first failing quarter back to FUNCS.txt."""
import subprocess, sys
from concurrent.futures import ThreadPoolExecutor
t, ref, steps, lst = sys.argv[1:5]; n = int(sys.argv[5]) if len(sys.argv) > 5 else 2
for rd in range(n):
    F = open(lst).read().split()
    if len(F) < 2: break
    k = min(4, len(F)); q = [F[i::k] for i in range(k)]
    for i, g in enumerate(q):
        r = subprocess.run(['python3', '-I', '../../tools/hybrid.py', 'b%d.exe' % i, t + ':' + ','.join(g)], capture_output=True, text=True)
        assert r.returncode == 0, r.stderr[-500:]
    with ThreadPoolExecutor(4) as ex:
        R = list(ex.map(lambda i: subprocess.run(['./probe.sh', 'b%d' % i, str(95 + i), 'b%d.exe' % i, ref, steps], capture_output=True, text=True).stdout.strip(), range(k)))
    for g, r in zip(q, R): print(len(g), r, ' '.join(g) if len(g) < 9 else '', flush=True)
    bad = [g for g, r in zip(q, R) if 'bytes' in r]
    if not bad: print('no quarter alone fails: needs a combination'); break
    open(lst, 'w').write(' '.join(bad[0])); print('->', len(bad[0]), flush=True)
