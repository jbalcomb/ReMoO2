#!/bin/bash
# The identity check. From scratch every run (work/obj, work/standin deleted): verify the toolchain's hashes,
# compile src/ (build_src.py: must equal src/RECOVERED.txt), regenerate the stand-ins for the rest (standin.py:
# each compiled object linked once instead of its stand-in), assemble + patch + link (standin_build.sh), compare
# the LE part, the debug block and the whole file with the original. Fails closed: any failing stage or difference
# prints CHECK FAILED and exits 1; success is the last line "FULL EXE: IDENTICAL ..." with exit 0.
set -uo pipefail
cd "$(dirname "$0")/.." || exit 1
fail() { echo "CHECK FAILED: $1"; exit 1; }
LINUX=0; [ "$(uname -s)" = Linux ] && LINUX=1    # Linux: Watcom through Wine (tools/winhost.py), python from ../.venv
[ $LINUX = 1 ] && [ -x ../.venv/bin/python ] && PATH="$(cd ../.venv/bin && pwd):$PATH"
for v in watcom106 watcom100a; do              # 10.6: game modules, WASM, WLINK; 10.0a: engine modules
  (R=$(pwd); cd ../toolchain/$v && sha256sum -c --quiet --strict "$R/tools/toolchain_$v.sha256") \
    || fail "toolchain hashes (tools/toolchain_$v.sha256)"
  diff <(cd ../toolchain/$v && find BINB BINNT BINW H LIB386 -type f 2>/dev/null | LC_ALL=C sort) \
       <(sed 's/^[0-9a-f]* [ *]//' tools/toolchain_$v.sha256) > /dev/null || fail "toolchain $v has files not in the list"
done
if [ $LINUX = 1 ]; then   # the Wine prefix's c:\watcom and E: F: L: mappings (python tools/winhost.py setup)
  python -I tools/winhost.py check || fail "Wine prefix not ready (python tools/winhost.py setup)"
else
[ "$(cd /c/watcom 2>/dev/null && pwd -P)" = "$(cd ../toolchain/watcom100a && pwd -P)" ] \
  || fail "c:\\watcom must be a junction to toolchain/watcom100a (cmd /c mklink /J C:\\watcom <path>)"
fi
[ -d work/flat ] || fail "work/flat missing (rebuild: le_flat.py, names_export.py, wlocals.py, wlines.py, export_types.py)"
(cd work/flat && sha256sum -c --quiet --strict ../../tools/flat.sha256) || fail "work/flat differs from tools/flat.sha256"
diff <(cd work/flat && find . -type f | LC_ALL=C sort) <(sed 's/^[0-9a-f]* [ *]//' tools/flat.sha256) > /dev/null \
  || fail "work/flat has files not in tools/flat.sha256"
rm -rf work/obj work/standin && [ ! -e work/obj ] && [ ! -e work/standin ] || fail "could not clear work/obj, work/standin"
python -I tools/build_src.py > work/build_src.log 2>&1 || { cat work/build_src.log; fail "build_src.py"; }
tail -1 work/build_src.log
python -I tools/standin.py > work/standin.log 2>&1 || { tail -5 work/standin.log; fail "standin.py"; }
grep -E '^compiled modules' work/standin.log
tools/standin_build.sh > work/standin_build.log 2>&1 || { tail -8 work/standin_build.log; fail "standin_build.sh"; }
python -I tools/link_compare.py work/standin/standin.exe > work/link_compare.log 2>&1; rc=$?
tail -1 work/link_compare.log; [ $rc -eq 0 ] || fail "LE file differs"
python -I tools/debug_compare.py work/standin/standin_dbg.exe > work/debug_compare.log 2>&1; rc=$?
tail -1 work/debug_compare.log; [ $rc -eq 0 ] || fail "debug block differs"
python -I - <<'EOF' || fail "full EXE differs"
import hashlib, json, sys
EXPECTED = '4e11be14217b4aafa1839f333bf5eba037f98b0c44e9e4752c96c464c260419f'   # official 1.31 ORION2.EXE
o = open('../game/official_131/ORION2.EXE', 'rb').read()
if len(o) != 2612010 or hashlib.sha256(o).hexdigest() != EXPECTED:
    sys.exit('reference ORION2.EXE is not the official 1.31 file')
n = open('work/standin/standin_dbg.exe', 'rb').read()
declared = [l.strip() for l in open('src/RECOVERED.txt') if l.strip() and not l.startswith('#')]
import os
if os.path.exists('src/LIBRARY.txt'):                  # modules linked from the toolchain libraries
    declared += [l.split('\t')[0] for l in open('src/LIBRARY.txt') if l.strip() and not l.startswith('#')]
linked = [l.split(None, 1)[1].strip() for l in open('work/standin/link_dbg.lnk') if l.startswith('file ')]
comp = json.load(open('work/obj/compiled.json'))
want = sorted('..\\obj\\' + v['obj'].replace('/', '\\').split('\\')[-1] for v in comp.values())
if sorted(comp) != sorted(declared) or sorted(f for f in linked if f.startswith('..')) != want:
    sys.exit('linked compiled objects != src/RECOVERED.txt')
for m, v in comp.items():                              # the objects linked are the ones compiled in this run
    if hashlib.sha256(open(v['obj'], 'rb').read()).hexdigest() != v['obj_sha256']:
        sys.exit('%s: object changed after compilation' % m)
if o[:0x26654] + n != o:
    print('FULL EXE: DIFFERS'); sys.exit(1)
print('FULL EXE: IDENTICAL (sha256 %s), %d declared modules linked (src/RECOVERED.txt + src/LIBRARY.txt)' % (hashlib.sha256(o).hexdigest()[:16], len(declared)))
EOF
python -I tools/progress.py || true   # report only (after a pass)
