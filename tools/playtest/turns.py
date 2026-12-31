"""turns.py START.GAM "STEPS" "ARGS" [OUTDIR] - original and hybrid side by side with an autosave EVERY turn (the interval byte in
Do_Autosave is patched from 4 to 1 in test copies); keeps every turn's save as OUTDIR/orig-DATE.gam and ours-DATE.gam and names the
first turn that differs. Run it in the play folder (work/play); savediff.py then shows what differs."""
import os, re, shutil, struct, subprocess, sys, time
start, steps, args = sys.argv[1:4]; out = sys.argv[4] if len(sys.argv) > 4 else 'turns'; shutil.rmtree(out, ignore_errors=True); os.makedirs(out)
pat = re.compile(rb'\xb0\x04\x80\x3d....\x02\x74', re.S); keep = {}
def patched(src):
    b = open(src, 'rb').read(); m = pat.findall(b); assert len(m) == 1, (src, len(m)); return pat.sub(lambda q: b'\xb0\x01' + q[0][2:], b)
orig = open('orig/ORION2.EXE', 'rb').read(); po, pu = patched('orig/ORION2.EXE'), patched(os.environ.get('EXE', '../hybrid_all.exe'))
try:
    open('orig/ORION2.EXE', 'wb').write(po); open('turns_ours.exe', 'wb').write(pu)
    p = subprocess.Popen(['./cmp.sh', steps, args, '', os.path.abspath(start)], env=dict(os.environ, EXE='turns_ours.exe'), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    while p.poll() is None:
        time.sleep(.15)
        for w in ('orig', 'ours'):
            try: b = open(w + '/save10.gam', 'rb').read()
            except OSError: continue
            if len(b) != 208000: continue
            d = struct.unpack_from('<I', b, 0x29)[0]
            if keep.get((w, d)) != b: keep[w, d] = b; open('%s/%s-%d.gam' % (out, w, d), 'wb').write(b)
finally:
    open('orig/ORION2.EXE', 'wb').write(orig)
D = sorted({d for _, d in keep})
for d in D:
    a, b = keep.get(('orig', d)), keep.get(('ours', d))
    print(d, 'only one side' if a is None or b is None else 'SAME' if a == b else '%d bytes differ' % sum(x != y for x, y in zip(a, b)))
