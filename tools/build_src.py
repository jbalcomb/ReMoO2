"""Compile the recovered C modules (src/**/*.C) with Watcom C/C++ 10.6 and the options of their build (game modules
D:\\MOX, L:\\MOX: -oaxs -3r; engine library F:\\WLIBS, E:\\WLIBS: -d2 -5r), set each object's THEADR to the
original module name, and record them for tools/standin.py (work/obj/compiled.json: module name -> object, hashes).
Fails closed: the set of sources must equal src/RECOVERED.txt (the declared recovered modules), work/obj is rebuilt
from scratch, and the patched object may differ from the compiler's raw object (kept as <name>.raw.obj) only by the
THEADR name - anything else stops the build.
  python -I tools/build_src.py"""
import contextlib
import hashlib
import json
import ntpath
import os
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf_patch  # noqa: E402
import winhost  # noqa: E402
import wdbg  # noqa: E402
import wtry  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
OPTS = {'MOX': '-oaxs -3r -zq -bt=dos', 'WLIBS': '-d2 -5r -zq -bt=dos'}   # -bt=dos: the original built for DOS (BINNT defaults to NT: __NT__ changes headers, e.g. find_t)
# The engine library (WLIBS) was compiled with Watcom 10.0a installed at c:\watcom, from F:\WLIBS / E:\WLIBS: its
# debug TYPES carry those absolute include paths (F:\WLIBS\special\random.c, c:\watcom\h\time.h, F:\WLIBS\wsimtex.h)
# and 10.0a's type records (PROCESS_LOG step 41). Reproduced, not patched: c:\watcom = a junction to
# toolchain/watcom100a, and E: / F: are SUBSTed to src/ for the duration of the build.
ENGINE_WAT = 'c:\\watcom'
ENGINE_DRIVES = ('E:', 'F:', 'L:')   # L: for l:\simtex\wsimtex.h (src/simtex)
# per-module extra options (src/BUILD_OPTIONS.txt: module<TAB>options), from what a module's debug info shows -
# e.g. an include path (-i=F:\WLIBS\ gives the include-list entry F:\WLIBS\\wsimtex.h)
EXTRA = {}
# modules compiled from a parent directory with a relative source name: net.c's assert() strings hold
# __FILE__ = "net\\net.c" (built from F:\WLIBS)
FROM_DIR = {'F:\\WLIBS\\net\\net.c': 'F:\\WLIBS'}
# modules compiled with the DOS-HOSTED 10.0a compiler (OQ8): only it records "\WLIBS\\wsimtex.h" as F:\WLIBS\\wsimtex.h
# (the NT-hosted one normalizes the path); tools/doscc.py runs it in DOSBox-X on a private desktop
DOS_HOSTED = {'F:\\WLIBS\\allocate\\swap.c', 'F:\\WLIBS\\allocate\\allocate.c', 'F:\\WLIBS\\lbx\\makelbx.c',
              # the modem pair: their c:\gcl520\h includes (Greenleaf stand-ins in src/gcl520, staged by doscc.py)
              'E:\\WLIBS\\modem\\simmodem.c', 'E:\\WLIBS\\modem\\motrans.c'}
_bo = os.path.join(ROOT, 'src', 'BUILD_OPTIONS.txt')
if os.path.exists(_bo):
    for _l in open(_bo):
        if _l.strip() and not _l.startswith('#'):
            _m, _o = _l.rstrip('\n').split('\t', 1)
            EXTRA[_m] = _o.split()


def substs():
    r = subprocess.run(['subst'], capture_output=True, text=True)
    return {l.split('\\')[0].upper(): l.split('=> ', 1)[1].strip() for l in r.stdout.splitlines() if '=> ' in l}


class EngineDrives:
    """E: and F: -> src/ while compiling engine modules; refuses drive letters used for anything else."""
    def __enter__(self):
        self.made = []
        if not winhost.IS_WIN:                      # Linux: permanent drive mappings in the Wine prefix (winhost.py)
            bad = winhost.check()
            if bad:
                raise SystemExit('\n'.join(bad))
            return self
        want = os.path.realpath(os.path.join(ROOT, '..', 'toolchain', 'watcom100a'))
        if os.path.realpath(ENGINE_WAT).lower() != want.lower():
            raise SystemExit('%s must be a junction to %s (mklink /J)' % (ENGINE_WAT, want))
        src = os.path.join(ROOT, 'src')
        cur = substs()
        for d in ENGINE_DRIVES:
            if d in cur:
                if os.path.normcase(cur[d]) != os.path.normcase(src):
                    raise SystemExit('drive %s is SUBSTed to %s' % (d, cur[d]))
            elif os.path.exists(d + '\\'):
                raise SystemExit('drive %s is in use' % d)
            else:
                subprocess.run(['subst', d, src], check=True)
                self.made.append(d)
        return self

    def __exit__(self, *exc):
        for d in self.made:
            subprocess.run(['subst', d, '/d'])


def compile_engine(mod, out, stem):
    """Compile an engine module from its original path (e.g. F:\\WLIBS\\special\\random.c) with c:\\watcom."""
    obj = os.path.join(out, stem + '.obj')
    sysroot = os.environ.get('SystemRoot', 'C:\\Windows')
    env = {'SystemRoot': sysroot, 'TEMP': os.environ.get('TEMP', ''), 'TMP': os.environ.get('TMP', ''),
           'WATCOM': ENGINE_WAT, 'INCLUDE': ENGINE_WAT + '\\h',
           'PATH': ENGINE_WAT + '\\binnt;' + os.path.join(sysroot, 'System32')}
    # run in the module's own directory on its drive (F:\WLIBS\allocate), as the original build did: an include
    # like "\WLIBS\\wsimtex.h" resolves against the current drive. A module listed in FROM_DIR was compiled from
    # a parent directory with a relative name (its __FILE__ strings show it): run there, pass that name.
    cwd = FROM_DIR.get(mod, ntpath.dirname(mod))     # module names are Windows paths: ntpath on any host
    src = ntpath.relpath(mod, cwd) if mod in FROM_DIR else mod
    if mod in DOS_HOSTED:                           # OQ8: the DOS-hosted compiler, in DOSBox-X (tools/doscc.py)
        import doscc
        o, txt = doscc.compile_dos(mod, cwd, src, ' '.join(OPTS['WLIBS'].split() + EXTRA.get(mod, [])))
        err = doscc._ci(os.path.join(ROOT, 'src', ntpath.dirname(mod)[3:].replace('\\', os.sep)),
                        ntpath.splitext(ntpath.basename(mod))[0] + '.err')   # DOS writes SWAP.ERR
        if err:
            os.remove(err)
        if not o:
            raise SystemExit('%s: DOS-hosted compile failed\n%s' % (mod, txt))
        shutil.copyfile(o, obj)
        return obj
    cmd = [ENGINE_WAT + '\\binnt\\wcc386.exe'] + OPTS['WLIBS'].split() + EXTRA.get(mod, []) + \
        ['-fo=' + winhost.winpath(obj), src]
    r = winhost.run(cmd, capture_output=True, text=True, env=env, cwd=cwd)
    if r.returncode:
        err = os.path.join(winhost.hostpath(cwd), ntpath.splitext(ntpath.basename(mod))[0] + '.err')
        if os.path.exists(err):
            os.remove(err)                          # do not leave the compiler's .err in src/
        raise SystemExit(r.stdout + r.stderr)
    return obj


def sha(p):
    return hashlib.sha256(open(p, 'rb').read()).hexdigest()


def check_normalization(raw, patched, mod):
    """The only allowed difference: THEADR body = the module name."""
    r = list(omf_patch.records(raw))
    p = list(omf_patch.records(patched))
    want = [(0x80, omf_patch.name(mod))] + r[1:]
    if r[0][0] != 0x80 or p != want:
        k = next((i for i in range(min(len(p), len(want))) if p[i] != want[i]), min(len(p), len(want)))
        raise SystemExit('%s: patched object differs from the raw compiler object beyond THEADR '
                         '(record %d)' % (mod, k))


def extract_library(out, names, compiled):
    """src/LIBRARY.txt: modules linked from the Watcom 10.6 libraries (as the original link did), extracted with
    WLIB from copies of the .LIB files; each object's THEADR must be the module's name. Not recovered C."""
    p = os.path.join(ROOT, 'src', 'LIBRARY.txt')
    if not os.path.exists(p):
        return
    want = {}
    for l in open(p):
        if l.strip() and not l.startswith('#'):
            m, lib = l.rstrip('\n').split('\t')
            if m not in names:
                raise SystemExit('LIBRARY.txt: %s is not a module of the EXE' % m)
            want.setdefault(lib, []).append(m)
    wat = os.path.abspath(os.path.join(ROOT, '..', 'toolchain', 'watcom106'))
    d = os.path.join(out, 'lib')
    os.makedirs(d)
    for lib, mods in want.items():
        copy = os.path.join(d, os.path.basename(lib))
        shutil.copy(os.path.join(wat, 'LIB386', lib.replace('/', os.sep)), copy)
        env = {'SystemRoot': os.environ.get('SystemRoot', 'C:\\Windows'), 'WATCOM': winhost.winpath(wat),
               'PATH': os.path.join(wat, 'BINNT') + ';' + os.path.join(os.environ.get('SystemRoot', 'C:\\Windows'), 'System32')}
        r = winhost.run([os.path.join(wat, 'BINNT', 'WLIB.EXE'), '-q', winhost.winpath(copy)] + ['*' + m for m in mods],
                           capture_output=True, text=True, env=env, cwd=d, stdin=subprocess.DEVNULL)
        if r.returncode:
            raise SystemExit('WLIB failed on %s: %s' % (lib, r.stdout + r.stderr))
        for m in mods:
            obj = os.path.join(d, m + '.obj')
            b = open(obj, 'rb').read()
            t, body = next(omf_patch.records(b))
            if t != 0x80 or body[1:1 + body[0]].decode('latin-1') != m:
                raise SystemExit('%s: extracted object has another THEADR' % m)
            compiled[m] = {'obj': obj, 'src': 'lib:' + lib, 'opts': '', 'obj_sha256': sha(obj)}
    print('  %d modules from the Watcom 10.6 libraries (src/LIBRARY.txt)' % sum(len(v) for v in want.values()))


def main():
    g = wdbg.Dbg(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'))
    names = [m['name'] for m in g.modules]
    declared = [l.strip() for l in open(os.path.join(ROOT, 'src', 'RECOVERED.txt'))
                if l.strip() and not l.startswith('#')]
    out = os.path.join(ROOT, 'work', 'obj')
    shutil.rmtree(out, ignore_errors=True)            # fresh: no object or manifest survives from an earlier run
    os.makedirs(out)
    compiled = {}
    srcs = []
    for dp, _, fs in os.walk(os.path.join(ROOT, 'src')):
        srcs += [(dp, f) for f in sorted(fs) if f.upper().endswith('.C')]
    engine = any('WLIBS' in d for d in declared) or any('WLIBS' in dp.upper() for dp, f in srcs)
    with (EngineDrives() if engine else contextlib.nullcontext()):
        for dp, f in srcs:
            rel = os.path.relpath(os.path.join(dp, f), os.path.join(ROOT, 'src')).replace('/', '\\').upper()
            match = [n for n in names if n.upper().endswith('\\' + rel)]
            if len(match) != 1:
                raise SystemExit('%s: %d matching modules %s' % (rel, len(match), match))
            mod = match[0]
            if mod in compiled:
                raise SystemExit('%s: two sources for one module' % mod)
            kind = 'WLIBS' if 'WLIBS' in mod else 'MOX'
            stem = rel[:-2].replace('\\', '_')        # unique per module (MOX_OTHERS_CHAT), not the bare basename
            if kind == 'WLIBS':
                raw = compile_engine(mod, out, stem + '.raw')
            else:
                opts = ' '.join([OPTS[kind]] + EXTRA.get(mod, []))
                raw = wtry.compile_c(os.path.join(dp, f), opts, out, stem + '.raw')
            b = open(raw, 'rb').read()
            pb = omf_patch.patch(b, mod, {}, set(), debug_comment=False, dbgsegs=False)
            check_normalization(b, pb, mod)
            obj = os.path.join(out, stem + '.obj')
            open(obj, 'wb').write(pb)
            compiled[mod] = {'obj': obj, 'src': os.path.relpath(os.path.join(dp, f), ROOT).replace('\\', '/'),
                             'opts': OPTS[kind] if kind == 'WLIBS' else opts, 'src_sha256': sha(os.path.join(dp, f)),
                             'raw_sha256': sha(raw), 'obj_sha256': sha(obj)}
            print('  %-40s %s  %s' % (mod, compiled[mod]['opts'], os.path.relpath(obj, ROOT)))
    if sorted(compiled) != sorted(declared):
        raise SystemExit('src/RECOVERED.txt and src/ disagree: declared only %s, source only %s' % (
            sorted(set(declared) - set(compiled)), sorted(set(compiled) - set(declared))))
    extract_library(out, names, compiled)
    json.dump(compiled, open(os.path.join(out, 'compiled.json'), 'w'), indent=1)
    print('%d modules compiled (= src/RECOVERED.txt)' % len(compiled))


if __name__ == '__main__':
    main()
