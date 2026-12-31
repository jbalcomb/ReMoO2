#!/bin/bash
# legs.sh START.GAM N : N legs of about 16 turns each (autosave every 8), original and ours side by side; each leg starts from the
# original's last save; stops at the first difference and keeps both saves (leg_diff_orig.gam, leg_diff_ours.gam)
cd "$(dirname "$0")"; cp "$1" leg_cur.gam
for l in $(seq 1 $2); do
  ./cmp.sh "$(cat ${STEPS:-steps_hire.txt})" "q /skipintro /seed=$((5+l))" "" $PWD/leg_cur.gam > leg.out 2>&1
  python3 - $l <<'P' || exit 1
import struct, sys, shutil
a, b, c = (open(n, 'rb').read() for n in ('orig/save10.gam', 'ours/save10.gam', 'leg_cur.gam'))
M = 0x3211e                 # turn messages, 18 bytes each; type 0x14 (artifacts found) sets only bytes 0-4, the rest is stack garbage
noise = lambda i: M <= i < 0x32826 and (i - M) % 18 > 4 and a[i - (i - M) % 18] == b[i - (i - M) % 18] == 0x14
d = [i for i in range(len(a)) if a[i] != b[i] and not noise(i)]; t = lambda v: struct.unpack_from('<H', v, 0x29)[0]
print('leg', sys.argv[1], 'date', t(c), '->', t(a), t(b), 'SAME' if not d else '%d bytes differ: %s' % (len(d), ' '.join('%x:%02x/%02x' % (i, a[i], b[i]) for i in d[:12])), flush=True)
if t(a) != t(b): print('  different dates: timing, compare again'); 
if d: shutil.copy('orig/save10.gam', 'leg_diff_orig.gam'); shutil.copy('ours/save10.gam', 'leg_diff_ours.gam'); sys.exit(1)
if a == c: print('  no save: a dialog is waiting'); sys.exit(1)
shutil.copy('orig/save10.gam', 'leg_cur.gam'); shutil.copy('orig/save10.gam', 'leg_%d.gam' % t(a))
P
done
