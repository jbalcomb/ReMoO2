# Master of Orion II 1.31: recovered source

C source for the DOS version of Master of Orion II 1.31 (SimTex / MicroProse, 1996-97), written so that the
original compilers turn it back into the original bytes.

**Status, 2026-12-30:** 111 of 181 modules are finished. These hold 1631 of the 4540 routines and 356,932 of about
1.26 million code bytes. Built together with the remaining parts taken from your own copy of the game, the result is
the original `ORION2.EXE`, byte for byte.

**This is not a playable game or a port.** You can read the code, search it and change it. To build anything you need
your own copy of the game and the original compilers. Neither is included here.

## What is here

| Folder | Contents |
|---|---|
| `src/` | The finished modules. `src/MOX/OTHERS` and `src/MOX` are the game, `src/WLIBS` is the SimTex engine. `src/RECOVERED.txt` lists the modules. |
| `tools/` | Build, comparison and analysis scripts |
| `docs/PLAYBOOK.txt` | How the matching is done, and what did not work |
| `docs/ROUTINES.tsv` | State of every routine (may lag a little behind `src/`) |
| `docs/CLAIMS.txt` | What the byte comparison proves, and what it does not |
| `analysis/` | Notes on the save format, record fields and link order |
| `PROVENANCE.txt` | Which outside sources were seen, and what for |

Unfinished drafts are not included. Names of routines, variables and records come from the debug information that
ships inside `ORION2.EXE`. Some names of locals and record fields are ours (for example `f39` for the byte at offset 0x39).

## Build and check (Linux, rough notes)

You need Wine, DOSBox-X, Python 3 with `capstone`, the official 1.31 `ORION2.EXE`
(sha256 `4e11be14217b4aafa1839f333bf5eba037f98b0c44e9e4752c96c464c260419f`), and Watcom C 10.0a and 10.6. The GOG
version carries a fan patch and will not work. Lay the folders out like this:

```
somewhere/
  moo2-source/                     this branch
  game/official_131/ORION2.EXE
  toolchain/watcom100a/            file list and hashes: tools/toolchain_watcom100a.sha256
  toolchain/watcom106/             file list and hashes: tools/toolchain_watcom106.sha256
```

One-time setup, from `moo2-source/`. `check.sh` uses the Python in `../.venv`. The third command creates a separate Wine prefix in `../wineprefix` and can take
a few minutes:

```
python3 -m venv ../.venv
../.venv/bin/pip install capstone
../.venv/bin/python tools/winhost.py setup
for s in le_flat names_export wlocals wlines export_types; do ../.venv/bin/python tools/$s.py; done
cp analysis/returns.tsv work/flat/returns.tsv
```

Check. If `dosbox-x` is not on your PATH, first set `DOSBOX_X` to the full path of the program:

```
tools/check.sh
```

The last line must be `FULL EXE: IDENTICAL (sha256 4e11be14217b4aaf)`.

## Rights

This is an unofficial reconstruction for study and preservation. Master of Orion II, its code, data and texts belong to
their respective owners. This branch does not grant a licence for them. No connection with or endorsement by the owners
is implied.
