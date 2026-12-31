#!/bin/bash
# cmp.sh "STEPS" "ARGS" [MONTAGE NAMES] [START.GAM]: the original and ours side by side, same start save, seed and steps (drive.py)
cd "$(dirname "$0")"; O=../../../game/official_131; G=${4:-$O/save10.gam}; rm -f shots/orig-*.png shots/ours-*.png
one() { w=$1 n=$2; cp "$G" $w/save10.gam; cp $O/mox.set $O/hof.m2 $w/
  sed "s#^ORION2.EXE.*#ORION2.EXE $4#" tmpl.conf | sed "s#@DIR@#$PWD/$w#" > $w.conf
  Xvfb :$n -screen 0 1024x800x24 -nolisten tcp > /dev/null 2>&1 & X=$!; sleep 1
  DISPLAY=:$n SDL_AUDIODRIVER=dummy ${DOSBOX_X:-dosbox-x} -conf $w.conf -nomenu -fastlaunch > $w.log 2>&1 & D=$!
  timeout 100 python3 -I drive.py $n "$3" $w; kill -0 $D 2>/dev/null || echo "$w: the game ended early"; kill $D 2>/dev/null; sleep .5; kill $X; wait 2>/dev/null; }
cp "${EXE:-../hybrid_all.exe}" ours/ORION2.EXE     # EXE=orig/ORION2.EXE: control run, the original against itself
one orig 91 "$1" "$2" & one ours 92 "$1" "$2" & wait
for f in shots/orig-*.png; do n=${f#shots/orig-}; cmp -s $f shots/ours-$n && echo -n "$n same  " || echo -n "$n DIFF  "; done; echo
sha256sum "$G" orig/save10.gam ours/save10.gam | cut -c1-16 | tr "\n" " "
if cmp -s "$G" orig/save10.gam; then echo "NO TEST: the original never saved"; elif cmp orig/save10.gam ours/save10.gam; then echo "SAVES IDENTICAL"; fi
set -- $3; [ -n "$2" ] && ffmpeg -loglevel error -y -i shots/orig-$1.png -i shots/orig-$2.png -i shots/ours-$1.png -i shots/ours-$2.png -filter_complex "[0][1]hstack[x];[2][3]hstack[y];[x][y]vstack" shots/m.png
