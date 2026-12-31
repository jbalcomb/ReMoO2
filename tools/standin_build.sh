#!/bin/bash
# Assemble the stand-in modules (tools/standin.py) with Watcom 10.6 WASM and link them with WLINK -> work/standin/standin.exe
# and standin_dbg.exe (with the debug block). Fails closed: old outputs are deleted first, only the objects named
# in link.lnk are assembled, and any WASM / patch / WLINK failure or timeout exits nonzero.
set -uo pipefail
cd "$(dirname "$0")/../work/standin" || exit 1
WAT="$(cd ../../../toolchain/watcom106 && pwd)"
RUN=()                                      # Windows: run the tools directly; Linux: through Wine (tools/winhost.py)
if [ "$(uname -s)" = Linux ]; then
  export WATCOM="Z:${WAT//\//\\}" WINEPREFIX="${MOO2_WINEPREFIX:-$(cd ../../../wineprefix && pwd)}" WINEDEBUG=-all
  RUN=(wine)
  [ -x ../../../.venv/bin/python ] && PATH="$(cd ../../../.venv/bin && pwd):$PATH"
else
  export WATCOM="$(cygpath -w "$WAT")"
fi
rm -f standin.exe standin_dbg.exe standin.map standin_dbg.map link.log link_dbg.log ./*.obj || exit 1
cp -f "$WAT/BINW/WSTUB.EXE" wstub.exe || exit 1
objs=$(sed -n 's/^file \(order\.obj\|m[0-9]*\.obj\|e[0-9]*\.obj\)\r\?$/\1/p' link.lnk) && [ -n "$objs" ] || { echo "no stand-ins in link.lnk"; exit 1; }
fail=0
for o in $objs; do   # the declared link inputs only
  f="${o%.obj}.asm"
  "${RUN[@]}" "$WAT/BINNT/WASM.EXE" -q "$f" < /dev/null > "${f%.asm}.wlog" 2>&1 && [ -s "$o" ] \
    || { fail=$((fail+1)); echo "WASM failed: $f"; head -3 "${f%.asm}.wlog"; }
done
echo "assembled, $fail failures"
[ $fail -eq 0 ] || exit 1
python -I ../../tools/standin_patch.py || { echo "standin_patch.py failed"; exit 1; }
awk 'BEGIN{d=0} /^name /{print "name standin_dbg.exe"; next} /^op map=/{print "op map=standin_dbg.map"; next} /^file /&&!/order\.obj/&&!d{print "debug all"; d=1} {print}' link.lnk > link_dbg.lnk || exit 1   # DEBUG applies to the files after it (order.obj stays before it: no debug module)
for l in link link_dbg; do
  timeout 300 "${RUN[@]}" "$WAT/BINNT/WLINK.EXE" @$l.lnk < /dev/null > $l.log 2>&1; rc=$?
  tail -2 $l.log
  # Warning(1038) "DEBUG directive appears after object files" is intended: order.obj sits before `debug all`
  if [ $rc -ne 0 ] || grep -iE 'error|warning' $l.log | grep -qv 'Warning(1038)'; then
    echo "WLINK failed ($l, status $rc)"; exit 1; fi
done
[ -s standin.exe ] && [ -s standin_dbg.exe ] || { echo "WLINK produced no output"; exit 1; }
