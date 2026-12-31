#!/bin/bash
# Ghidra headless for the flattened ORION2.EXE (Ghidra 12.1.4 + JDK from the shared kit claudeprojects/tools/rea).
#   tools/ghidra_run.sh import   -> new project work/ghidra_proj, import work/flat/ORION2_FLAT.bin at 0x10000,
#                                   SetupMoo2 (blocks, __watcall, debug names), ApplyLocals (WLIBS routines /
#                                   variables from tools/wlocals.py), then full auto-analysis
#   tools/ghidra_run.sh export   -> re/current/ (decompiled.c, functions.tsv, strings.tsv) from the analysed project
cd "$(dirname "$0")/.." || exit 1
T="${MOO2_REA:-$(cd ../.. && pwd)/tools/rea}"
if [ -d "$T/jdk-21.0.12.1+1" ]; then export JAVA_HOME="$T/jdk-21.0.12.1+1" PATH="$T/jdk-21.0.12.1+1/bin:$PATH"; fi
if [ "$(uname -s)" = Linux ]; then          # Linux: the shell launcher, plain paths, system Java (>= 21) unless the kit has one
  W(){ echo "$1"; }
  H="$T/ghidra_12.1.4_PUBLIC/support/analyzeHeadless"
  RUNH(){ eval "\"$H\" $1"; }
else
  W(){ cygpath -w "$1"; }
  H="$(W $T/ghidra_12.1.4_PUBLIC/support/analyzeHeadless.bat)"
  RUNH(){ cmd //c "$H $1"; }
fi
mkdir -p work/ghidra_proj work/logs re/current
case "$1" in
  import)
    RET=""; [ -s work/flat/returns.tsv ] && RET="-postScript ApplyReturns.java $(W $PWD/work/flat/returns.tsv)"   # from tools/infer_returns.py (needs a previous export)
    RUNH "$(W $PWD/work/ghidra_proj) moo2 -import $(W $PWD/work/flat/ORION2_FLAT.bin) -overwrite -loader BinaryLoader -loader-baseAddr 0x10000 -processor x86:LE:32:default -cspec gcc -scriptPath $(W $PWD/tools/ghidra) -preScript SetupMoo2.java $(W $PWD/work/flat/names.tsv) $(W $PWD/work/flat/modules.tsv) -preScript ApplyLocals.java $(W $PWD/work/flat/locals.tsv) -preScript ApplyTypes.java $(W $PWD/work/flat/types.json) $RET" > work/logs/import.log 2>&1 ;;
  export)
    RUNH "$(W $PWD/work/ghidra_proj) moo2 -process ORION2_FLAT.bin -noanalysis -scriptPath $(W $PWD/tools/ghidra) -postScript ExportAll.java $(W $PWD/re/current)" > work/logs/export.log 2>&1 ;;
esac
grep -E "SetupMoo2|ApplyLocals|ApplyTypes|ApplyReturns|functions:|ERROR|Exception|REPORT" work/logs/*.log | tail -15
