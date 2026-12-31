#!/bin/bash
# probe.sh NAME DISPLAY EXE REF.GAM STEPSFILE : plays STEPSFILE with EXE in its own folder (links to the data), lists the save bytes that differ from REF
cd "$(dirname "$0")"; w=p_$1 n=$2; O=$(cd ../../../game/official_131 && pwd); rm -rf $w; mkdir $w
for f in $O/*; do ln -s "$f" $w/; done; for f in save10.gam mox.set hof.m2 ORION2.EXE; do rm -f $w/$f; done
cp ${START:-$O/save10.gam} $w/save10.gam; cp $O/mox.set $O/hof.m2 $w/; cp "$3" $w/ORION2.EXE
sed "s#^ORION2.EXE.*#ORION2.EXE q /skipintro /seed=${SEED:-5}#; s#@DIR@#$PWD/$w#" tmpl.conf > $w.conf
Xvfb :$n -screen 0 1024x800x24 -nolisten tcp > /dev/null 2>&1 & X=$!; sleep 1
DISPLAY=:$n SDL_AUDIODRIVER=dummy ${DOSBOX_X:-dosbox-x} -conf $w.conf -nomenu -fastlaunch > $w.log 2>&1 & D=$!
timeout 100 python3 -I drive.py $n "$(cat $5) =end" $w; kill $D 2>/dev/null; sleep .5; kill $X; wait 2>/dev/null
python3 - $1 $w/save10.gam $4 ${START:-$O/save10.gam} <<'P'
import sys; n,a,b,s=sys.argv[1:]; a,b,s=(open(x,'rb').read() for x in (a,b,s)); D=[i for i in range(len(b)) if a[i:i+1]!=b[i:i+1]]
print('%-14s'%n,'NO TEST (never saved)' if a==s else 'SAME' if not D else '%d bytes: %s'%(len(D),' '.join('%x:%02x/%02x'%(i,b[i],a[i]) for i in D[:14])))
P
