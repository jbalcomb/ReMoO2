"""bis.py START.GAM REF.GAM "STEPS" [DRAFTS...] - which draft makes the save differ: builds one test program per group of drafts (autosave every
turn), plays them side by side, 8 groups at a time, until single drafts remain. Run in work/play."""
import subprocess, sys, re, os
from concurrent.futures import ThreadPoolExecutor as TP
start, ref, steps = sys.argv[1:4]; L = sys.argv[4:] or [l.strip() for l in open('drafts.txt') if l.strip()]; open('bis.steps', 'w').write(steps)
pat = re.compile(rb'\xb0\x04\x80\x3d....\x02\x74', re.S); H = '../../'
def build(i, g):
    subprocess.run([sys.executable, '-I', 'tools/hybrid.py', 'work/play/bis%d.exe' % i] + g, cwd=H, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=True)
    b = open('bis%d.exe' % i, 'rb').read(); b, n = pat.subn(lambda q: b'\xb0\x01' + q[0][2:], b); assert n == 1; open('bis%d.exe' % i, 'wb').write(b)
def play(i):
    return subprocess.run(['./probe.sh', 'bis%d' % i, str(101 + i), 'bis%d.exe' % i, ref, 'bis.steps'], env=dict(os.environ, START=start), capture_output=True, text=True).stdout.strip()
while len(L) > 1:
    k = min(8, len(L)); G = [L[i::k] for i in range(k)]
    for i, g in enumerate(G): build(i, g)
    with TP(k) as ex: r = list(ex.map(play, range(k)))
    for g, x in zip(G, r): print(len(g), x[:110], ' '.join(g)[:60], flush=True)
    bad = [g for g, x in zip(G, r) if 'SAME' not in x]
    if len(bad) != 1 and k < 8 or not bad: print('groups that differ:', bad); break
    L = sum(bad, [])
    if len(bad) == k: print('all differ'); break
print('RESULT', L)
