#!/bin/sh
# Register-tie batch for one source file: for each named routine, a declaration / opening-assignment order search
# (tools/declspec.py + varsearch -greedy -keep) and then the redundant-store search (tools/refsearch.py -keep);
# both keep only improvements (varsearch -keep writes the best variant, refsearch -keep only an exact one).
#   sh tools/tiebatch.sh SRC.c FUNC [FUNC ...] > work/tiebatch.log     (WOPTS="-oaxse -3r -zq -bt=dos" for -oe modules)
cd "$(dirname "$0")/.."
src=$1; shift
for f in "$@"; do
    echo "=== $f"
    python -I tools/declspec.py "$src" "$f" > work/tiebatch_spec.py 2>/dev/null &&
        python -I tools/varsearch.py "$src" work/tiebatch_spec.py -greedy -keep -n 1 -iso 2>&1 | grep -E "^ +[0-9]+ " | head -1
    python -I tools/refsearch.py "$src" "$f" -keep -iso 2>&1 | grep -E "kept|^ +[0-9]+ " | head -2
done
python -I tools/wtry.py "$src" -O"${WOPTS:--oaxs -3r -zq -bt=dos}" | grep -v SAME
