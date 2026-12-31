MASTER OF ORION II - TOOLS (one line each; usage in each file's header). Python: run with -I (isolated) except
disflat.py / infer_returns.py (they need capstone from the user site-packages).

GATES
  check.sh          the identity check: toolchain + work/flat hashes, compile src/, stand-ins, link, compare LE +
                    debug block + whole file; fails closed. Last line "FULL EXE: IDENTICAL ..." = pass (exit 0).
  controls.sh       negative controls of check.sh (17), as a gate, in a disposable sibling clone (~3 min).
  toolchain_watcom106.sha256   every file of toolchain/watcom106 BINNT BINW H LIB386 (check.sh: exact inventory).
  progress.py       modules / bytes recovered per group (printed by check.sh after a pass).
  flat.sha256       the derived work/flat files (re-record only after a deliberate change to a work/flat tool).

BUILD (check.sh runs these in order)
  build_src.py      compile src/ (= src/RECOVERED.txt) with wcc386; THEADR + debug COMENT normalization only.
  standin.py        stand-in WASM sources from the original's bytes for every module not in src/; link.lnk.
  standin_patch.py  patch the linked stand-in objects (module names, symbol names, statics, debug segments).
  omf_patch.py      the OMF patch used by both.
  standin_build.sh  WASM + standin_patch + WLINK (plain and with debug info).
  link_compare.py   LE part vs the original, section by section (exit 1 on a difference).
  debug_compare.py  Watcom debug block vs the original, class by class (exit 1 on a difference).

DECOMPILING
  engine_brief.py   everything to write one engine module, in one call (capstone, no -I).
  modcompare.py     one module's LOCALS / TYPES / LINES vs the original (engine modules).
  modtypes.py       one module's type records side by side.
  disflat.py        disassemble a function / range of the flat image with original names.
  wtry.py           compile one C file, compare each function with the game's bytes (SAME / n bytes differ, -v).
  omf32.py          minimal OMF reader (code, fixups, publics incl. statics) for wtry / libmatch.
  bssplan.py        declaration plan that makes Watcom lay out _BSS in the original order (OQ6).
  gen_moxc.py       generates src/MOX/MOX.C (all game globals) from the image.
  savefmt.py        SAVEn.GAM layout from Save_Game (analysis/SAVE_FORMAT.txt; capstone, no -I).
  fieldscan.py      struct-field census of the game code (analysis/fields/; capstone, no -I).
  gen_structs.py    draft record layouts from the census (src/MOX/MOXSTRUC.H).
  infer_returns.py  byte / short return candidates checked at every call site (-> analysis/return_type_review.tsv).

DERIVED DATA (work/flat, regenerable)
  le_info.py        LE census (stub chain, header, objects, pages, fixups, debug pointer).
  le_flat.py        flat image with every fixup applied + JSON map (ORION2_FLAT.bin at 0x10000).
  wdbg.py           Watcom debug info: modules, globals, address map.
  names_export.py   names.tsv: every original name (address, kind, static, module, linker name).
  wlocals.py        engine routines' locals / parameters / module variables (locals.tsv) and types (types/*.h).
  wlines.py         line numbers (lines.tsv).
  export_types.py   types.json for Ghidra.

GLOBALS LAYOUT (engine modules)
  globorder.py      a module's globals in debug-list order, original vs a relinked EXE, hash runs marked.
  objglob.py        the same from a freshly compiled OBJECT ($$SYMBOLS MODULE386 records) - no link,
                    seconds per try: plan the symbol-handle buffers with it (video.c, 73 globals).
  handleprobe.py    handles already used after a draft's includes (free slots of the first buffer).

LINK MODEL RESEARCH
  wlink_relocs.py   WLINK's 512-byte fixup blocks: simulate / invert the page lists.
  seg_names.py      real segment names from the library modules' OBJ segments.
  data_runs.py      the data object's layout as runs of one segment.
  libmatch.py       library modules vs a Watcom .LIB (pinned 10.6: 142 of 142).

GHIDRA
  ghidra_run.sh     headless import / scripts; ghidra/*.java (SetupMoo2, ApplyLocals, ApplyTypes, ApplyReturns,
                    ExportAll).
