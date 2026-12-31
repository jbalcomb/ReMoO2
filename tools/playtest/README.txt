PLAY TEST: does our C behave like the original? The original EXE and the test EXE (tools/hybrid.py) play the same saved game with the
same random seed (/seed=5) and the same keys in DOSBox-X on a hidden screen; the save files must be byte-identical.
The scripts run in work/play (copy them there; tools/hybrid.py needs a passing tools/check.sh, and must not run during one).
  hybrid.py OUT.EXE TRIAL.c[:FUNC,..] ...   build the test EXE
  probe.sh NAME DISPLAY EXE REF.GAM STEPS   play STEPS with EXE, list the save bytes that differ from REF.GAM (REF = made by the original)
  cmp.sh "STEPS" "ARGS" [PICTURES]          both side by side, pictures compared too; EXE=orig/ORION2.EXE = control run
  whichfn.py TRIAL REF STEPS FUNCS.txt      which routine changes the save (splits the list in 4, plays each part)
CONTROL (2026-12-22): the original against itself gives the same save, so any difference is ours.
RESULTS: steps7.txt = 7 turns from the shipped save10.gam. First run: 2 bytes of 208,000 wrong, two real bugs in COLCALC
(Apply_Assimilation, Pass_Out_Imports), both fixed the same evening; then identical with all 93 drafts, 3,196 routines.
NOT COVERED by steps7: combat, diplomacy, ship design, invasion, council, events, multiplayer, late game.
  legs.sh START.GAM N                       N stretches of 16 turns side by side, stops at the first difference (background)
  turns.py START.GAM "STEPS" "ARGS"         autosave EVERY turn in both: names the first turn that differs
  savediff.py A.GAM B.GAM                   the differing bytes as table, entry, offset
  bis.py START REF "STEPS"                  which draft does it (8 test programs side by side, about 1.5 minutes)
  bisfn.py START REF STEPSFILE TRIAL F...   which routine of that draft does it
RESULTS 2026-12-23, turns 3500.0 to 3511.6 (one step of 0.1 is one turn; steps7 and steps9 are 8 turns together): one wrong message flag
(COLCALC Apply_Production, turn 24) and one wrong table size (AIBUILD Assign_Empire_Building, turn 109: computer player 1 did not build
its colony ship).  The way to a cause: legs.sh -> turns.py -> bis.py -> bisfn.py -> constbag.py / dataref.py.
  picbis.py START.GAM "STEPS" SPEC...       pictures (=NAME steps) of the original against up to 8 test programs, whole drafts or single routines
RESULTS, later: with these fixes the whole game from save10.gam to the defeat of the (idle) player at 3525.4, 252 turns, gives the same saves.
