#!/bin/sh
# One module's debug-level check after tools/check.sh reports "debug block differs": line records, TYPES records
# and LOCALS records of MODULE in the relinked EXE against the original (all three in one go).
#   tools/modcheck.sh 'F:\WLIBS\x\y.c'
cd "$(dirname "$0")/.." || exit 1
M="$1"
EXE=work/standin/standin_dbg.exe
echo "== lines";  python -I tools/linediff.py "$EXE" "$M" 2>&1 | grep -v "932, '0x"
echo "== types";  python -I tools/modtypes.py "$M" "$EXE" 2>&1 | awk -F'|' 'NR>2 {a=$1; b=$2; sub(/^ *[0-9]+ [* ] /,"",a); gsub(/ +$/,"",a); gsub(/^ +| +$/,"",b); if (a!=b) print}'
echo "== locals"; python -I tools/cmplocals.py "$M" "$EXE"
