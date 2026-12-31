"""bisfn.py START.GAM REF.GAM STEPSFILE TRIAL FUNC... - each routine of a draft alone in the original program (autosave every turn): which one
makes the save differ. Up to 8 side by side. Run in work/play."""
import subprocess, sys, re, os
from concurrent.futures import ThreadPoolExecutor as TP
pat = re.compile(rb'\xb0\x04\x80\x3d....\x02\x74', re.S); start, ref, steps, t = sys.argv[1:5]; F = sys.argv[5:13]; d = os.getcwd(); ok = []
for i, f in enumerate(F):
    r = subprocess.run([sys.executable, '-I', 'tools/hybrid.py', 'work/play/bis%d.exe' % i, t + ':' + f], cwd='../../', capture_output=True, text=True)
    if r.returncode: print(f, 'cannot be swapped alone:', (r.stderr.strip() or '?').splitlines()[-1][:120]); continue
    x = open('bis%d.exe' % i, 'rb').read(); x, n = pat.subn(lambda q: b'\xb0\x01' + q[0][2:], x); open('bis%d.exe' % i, 'wb').write(x); ok.append(i)
with TP(8) as ex:
    for i, r in zip(ok, ex.map(lambda i: subprocess.run(['./probe.sh', 'bis%d' % i, str(101 + i), 'bis%d.exe' % i, os.path.abspath(ref), steps],
            env=dict(os.environ, START=os.path.abspath(start)), capture_output=True, text=True).stdout.strip(), ok)): print('%-32s %s' % (F[i], r[:110]))
