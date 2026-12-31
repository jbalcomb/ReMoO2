#!/bin/bash
# grp.sh START.GAM REF.GAM STEPSFILE "DRAFTS OR TRIAL.c:FUNC,.." ... : each group of drafts in the original program, up to 4 side by side;
# lists the save bytes that differ from REF (SEED=n as in the run that made REF). Run in work/play.
cd "$(dirname "$0")"; s=$1 r=$2 st=$3; shift 3; i=0
for g in "$@"; do i=$((i+1)); (cd ../..; python3 -I tools/hybrid.py work/play/grp$i.exe $g > /dev/null) || echo "build failed: $g"; done
i=0; for g in "$@"; do i=$((i+1)); START=$s ./probe.sh grp$i $((110+i)) grp$i.exe $r $st > grp$i.out 2>&1 & done; wait
i=0; for g in "$@"; do i=$((i+1)); echo "$(tail -1 grp$i.out | cut -c1-110)  ${g:0:90}"; done
