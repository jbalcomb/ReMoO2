"""picbis.py START.GAM "STEPS" SPEC... - pictures instead of saves: plays STEPS (with =NAME picture steps) in the original and in one test program per
SPEC (TRIAL.c, TRIAL.c:FUNC or several joined with +; all.exe = an existing EXE), up to 8 side by side, and lists per program the pictures that
differ from the original's (pixels, box) and whether the game ended early. Run in work/play.
TOUR=name DISP=141 picbis.py ...: other folders and displays, so that several runs can go side by side. ARGS=/skipintro: main menu."""
import os, subprocess, sys, shutil
from concurrent.futures import ThreadPoolExecutor as TP
start, steps, S = os.path.abspath(sys.argv[1]), sys.argv[2], ['orig'] + sys.argv[3:]
W = 640; T = os.environ.get('TOUR', 'pic'); N0 = int(os.environ.get('DISP', '131')); seed = os.environ.get('SEED', '16'); O = '../../../game/official_131'; box = os.environ.get('DOSBOX_X', 'dosbox-x')
def px(p): return subprocess.run(['ffmpeg', '-loglevel', 'error', '-i', p, '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], capture_output=True).stdout
def build(i):
    if S[i] == 'orig': return 'orig/ORION2.EXE'
    if S[i].endswith('.exe'): return S[i]
    r = subprocess.run([sys.executable, '-I', 'tools/hybrid.py', 'work/play/%s%d.exe' % (T, i)] + S[i].split('+'), cwd='../../', capture_output=True, text=True)
    if r.returncode: print(S[i], 'cannot be swapped:', (r.stderr.strip() or '?').splitlines()[-1][:120]); return None
    return '%s%d.exe' % (T, i)
def play(a):
    i, e = a; w = '%s%d' % (T, i); dsp = ':%d' % (N0 + i); os.makedirs(w, exist_ok=True)
    for f in os.listdir('orig'):
        if f.lower() not in ('orion2.exe', 'save10.gam', 'mox.set', 'hof.m2') and not os.path.lexists(w + '/' + f):
            os.symlink(os.path.realpath('orig/' + f), w + '/' + f)
    for a, b in ((start, 'save10.gam'), (O + '/mox.set', 'mox.set'), (O + '/hof.m2', 'hof.m2'), (e, 'ORION2.EXE')): shutil.copy(a, w + '/' + b)
    c = ''.join('ORION2.EXE %s /seed=%s\n' % (os.environ.get('ARGS', 'q /skipintro'), seed) if l.startswith('ORION2.EXE') else l.replace('@DIR@', os.path.abspath(w)) for l in open('tmpl.conf'))
    open(w + '.conf', 'w').write(c)
    X = subprocess.Popen(['Xvfb', dsp, '-screen', '0', '1024x800x24', '-nolisten', 'tcp'], stderr=subprocess.DEVNULL); subprocess.run(['sleep', '1'])
    D = subprocess.Popen([box, '-conf', w + '.conf', '-nomenu', '-fastlaunch'], env=dict(os.environ, DISPLAY=dsp, SDL_AUDIODRIVER='dummy'), stdout=open(w + '.log', 'w'), stderr=subprocess.STDOUT)
    try: subprocess.run([sys.executable, '-I', 'drive.py', dsp[1:], steps, w], timeout=110)
    except subprocess.TimeoutExpired: print(S[i], 'steps cut at 110 s')
    alive = D.poll() is None; D.kill(); D.wait(); X.kill(); X.wait(); return alive
N = [s[1:] for s in steps.split() if s[0] == '=']
for n in N:
    for i in range(9):
        if os.path.exists('shots/%s%d-%s.png' % (T, i, n)): os.remove('shots/%s%d-%s.png' % (T, i, n))
E = [(i, build(i)) for i in range(min(9, len(S)))]; E = [a for a in E if a[1]]
with TP(9) as ex: A = list(ex.map(play, E))
R = {n: px('shots/%s0-%s.png' % (T, n)) for n in N}
for (i, _), alive in list(zip(E, A)):
    out = []
    for n in N:
        a, b = R[n], px('shots/%s%d-%s.png' % (T, i, n))
        d = [k // 3 for k in range(0, len(a), 3) if a[k:k + 3] != b[k:k + 3]]
        if d: out.append('%s:%d px x%d-%d y%d-%d' % (n, len(d), min(k % W for k in d), max(k % W for k in d), d[0] // W, d[-1] // W))
    print('%-46s %s%s' % (S[i][:46], '' if alive else 'ENDED EARLY  ', '; '.join(out) or 'all pictures same'), flush=True)
