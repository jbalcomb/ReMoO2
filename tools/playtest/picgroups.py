"""picgroups.py START.GAM "STEPS" [DRAFTS...] - which draft makes a picture differ: picbis.py over 8 groups of drafts, again on the groups that differ,
until single drafts remain (each pass about 1 minute). Run in work/play."""
import subprocess, sys
start, steps = sys.argv[1:3]; L = sys.argv[3:] or [l.strip() for l in open('drafts.txt') if l.strip()]
import os; L = [t for t in L if os.path.exists('../../trials/' + t)]
while True:
    k = min(8, len(L)); G = ['+'.join(L[i::k]) for i in range(k)]
    r = subprocess.run([sys.executable, 'picbis.py', start, steps] + G, capture_output=True, text=True).stdout.splitlines()
    r = [l for l in r if not l.startswith('orig ')]; bad = [g for g, l in zip(G, r) if 'all pictures same' not in l]
    for g, l in zip(G, r): print(g.count('+') + 1, l[47:170], g[:50] if 'all pictures same' not in l else '', flush=True)
    N = sum((g.split('+') for g in bad), [])
    if len(L) <= 8 or len(N) in (0, len(L)): break
    L = N
print('RESULT', N)
