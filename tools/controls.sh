#!/bin/bash
# Negative controls for the identity check (review 1, 2026-10-26) - a TEST GATE: exit 0 only if every control
# gives its expected result. Runs in a disposable clone of HEAD (../moo2_controls, a sibling so ../game and
# ../toolchain resolve; work/flat copied in), so the working tree is never touched; the clone is removed on exit.
#   tools/controls.sh   (~3 min)
set -u
cd "$(dirname "$0")/.." || exit 1
REPO=$(pwd); C="$REPO/../moo2_controls"
rm -rf "$C" && git clone -q "$REPO" "$C" && mkdir -p "$C/work" && cp -r work/flat "$C/work/" || { echo "setup failed"; exit 1; }
trap 'rm -rf "$C"' EXIT
cd "$C" || exit 1
BK=$(mktemp -d) && cp -r src "$BK/" && cp tools/toolchain_watcom106.sha256 "$BK/" || { echo "backup failed"; exit 1; }
bad=0
restore() { rm -rf src && cp -r "$BK/src" src && cp "$BK/toolchain_watcom106.sha256" tools/ || { echo "restore failed"; exit 1; }; }
expect() {  # expected-exit label command...  (prints, counts mismatches)
  local want=$1 label=$2; shift 2
  out=$("$@" 2>&1); rc=$?
  [ $rc -eq "$want" ] && v=ok || { v=UNEXPECTED; bad=$((bad+1)); }
  printf '%-10s %-55s exit=%d  %s\n' "$v" "$label" $rc "$(echo "$out" | tail -1)"
}
mutate() { "$@" || { echo "mutation failed: $*"; exit 1; }; }   # the mutation itself must succeed
changed() { git diff --quiet -- "$1" && { echo "mutation changed nothing: $1"; exit 1; }; return 0; }

mutate sed -i 's|^char AI_Agrees_To_Trade_Agreement|#error NEGATIVE_CONTROL\nchar AI_Agrees_To_Trade_Agreement|' src/MOX/OTHERS/AITRADE.C
changed src/MOX/OTHERS/AITRADE.C; expect 1 "1 #error in AITRADE.C" tools/check.sh; restore
mutate rm src/MOX/OTHERS/CHAT.C; expect 1 "2 CHAT.C removed, still declared" tools/check.sh; restore
mutate sed -i '/CHAT.C/d' src/RECOVERED.txt
changed src/RECOVERED.txt; expect 1 "3 CHAT.C present, not declared" tools/check.sh; restore
mutate rm -rf src/MOX; expect 1 "4 no sources" tools/check.sh; restore
mutate sed -i '0,/return agrees;/s//return 7;/' src/MOX/OTHERS/AITRADE.C
changed src/MOX/OTHERS/AITRADE.C; expect 1 "5 AITRADE return agrees -> return 7" tools/check.sh; restore
mutate sed -i 's/    484, 1, 1, 120, 14,/    483, 1, 1, 120, 14,/' src/MOX/OTHERS/ERICHELP.C
changed src/MOX/OTHERS/ERICHELP.C; expect 1 "6 ERICHELP first table value 484 -> 483" tools/check.sh; restore
mutate sed -i 's/    s->fields_count = fields_count;/    s->fields_count = fields_count + 1;/' src/MOX/FIELDSAV.C
changed src/MOX/FIELDSAV.C; expect 1 "7 FIELDSAV saved fields_count + 1" tools/check.sh; restore
mutate sed -i 's/colony_screen_help_list/colony_screen_help_lisT/g' src/MOX/OTHERS/ERICHELP.C
changed src/MOX/OTHERS/ERICHELP.C; expect 1 "8 ERICHELP static renamed (debug block only)" tools/check.sh; restore
mutate sed -i '1s/^\(.\)/0\1/' tools/toolchain_watcom106.sha256
changed tools/toolchain_watcom106.sha256; expect 1 "9 toolchain hash list altered" tools/check.sh; restore
mutate sed -i '$d' tools/toolchain_watcom106.sha256
changed tools/toolchain_watcom106.sha256; expect 1 "9b toolchain file missing from the list" tools/check.sh; restore
mutate sh -c 'echo x >> work/flat/names.tsv'; expect 1 "9c work/flat altered" tools/check.sh
mutate sed -i '$d' work/flat/names.tsv
expect 0 "baseline" tools/check.sh

W=work/standin
mutate cp $W/m010.asm "$BK/"; mutate sed -i '5i\  bogus_instruction eax' $W/m010.asm
expect 1 "10 invalid instruction inside linked stand-in m010" tools/standin_build.sh; mutate cp "$BK/m010.asm" $W/
mutate cp $W/m002.asm "$BK/"; mutate sed -i '5i\  bogus_instruction eax' $W/m002.asm
expect 0 "11 invalid instruction in EXCLUDED stand-in m002" tools/standin_build.sh; mutate cp "$BK/m002.asm" $W/
mutate mv $W/names.json "$BK/"
expect 1 "12 standin_patch.py input missing" tools/standin_build.sh; mutate mv "$BK/names.json" $W/
mutate cp $W/link.lnk "$BK/"; mutate sh -c "printf 'file ..\\\\obj\\\\NO_SUCH.obj\\r\\n' >> $W/link.lnk"
expect 1 "13 link.lnk names a nonexistent object (WLINK)" tools/standin_build.sh; mutate cp "$BK/link.lnk" $W/
expect 0 "baseline again" tools/check.sh
rm -rf "$BK"
echo "controls: $bad unexpected"
[ $bad -eq 0 ]
