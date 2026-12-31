"""Compile a C file with Watcom C/C++ 10.6 (wcc386, NT-hosted) and compare each named function with the game's
bytes (the bytes the object's fixups fill are masked). Function start = the debug address of that name.
  python -I tools/wtry.py FILE.c [-O"options"] [-W106] [-v] [-obj=OBJ (compare this object, no compile)]     (default options: the Phase-1 working guess below)
Prints per function SAME / n bytes differ, and with -v a side-by-side byte diff. "SAME (rel)": the only differences are
rel32 displacements of calls / jumps that reach the same routine + offset on both sides (in-module targets that move
while earlier routines still differ in size)."""
import ntpath
import re
import subprocess
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf32  # noqa: E402
import winhost  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
WAT = os.path.abspath(os.path.join(ROOT, '..', 'toolchain', 'watcom106'))
B = 0x10000
ALIGN = bool(os.environ.get('WTRY_ALIGN'))
DEFAULT = '-d2 -3r -zq'


def addresses(module=None):
    """{C name: (address, size)}: routines with sizes from LOCALS, others from GLOBALS (size = to the next name).
    Static names repeat across modules: with `module` (a source file name), that module's function wins."""
    out, pinned = {}, set()
    if module and re.match(r't\d+_', os.path.basename(module), re.I):   # a draft name: its game module from PARKED.txt
        for l in open(os.path.join(ROOT, 'trials', 'PARKED.txt'), encoding='utf-8', errors='replace'):
            f = l.rstrip('\r\n').split('\t')
            if len(f) >= 2 and f[1].lower() == os.path.basename(module).lower():
                module = f[0].split('\\')[-1]
                break
    for l in list(open(os.path.join(ROOT, 'work', 'flat', 'locals.tsv'), encoding='utf-8'))[1:]:
        f = l.rstrip('\n').split('\t')
        if f[0] == 'rtn' and f[3] not in pinned:   # repeated names: last wins, unless this module's
            out[f[3]] = (int(f[1], 16), int(f[2]))
            if module and f[-1].upper().endswith('\\' + module.upper()):
                pinned.add(f[3])
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8')]
    code = sorted((int(r[0], 16), r[1], r[4]) for r in rows if r[2] == 'code')
    mine = lambda m: module is not None and m.upper().endswith('\\' + module.upper())
    for k, (a, n, m) in enumerate(code):
        if k + 1 < len(code) and (n not in out or mine(m)):
            out[n] = (a, code[k + 1][0] - a)
    # never past the end of the function's module range (the next name may be in the next module)
    ends = sorted((int(l.split('	')[0], 16), int(l.split('	')[0], 16) + int(l.split('	')[1])) for l in
                  open(os.path.join(ROOT, 'work', 'flat', 'modules.tsv'), encoding='utf-8'))
    import bisect
    starts = [s for s, e in ends]
    for n, (a, size) in out.items():
        i = bisect.bisect_right(starts, a) - 1
        if i >= 0 and a < ends[i][1]:
            out[n] = (a, min(size, ends[i][1] - a))
    return out


def compile_c(src, opts, objdir, stem=None, in_srcdir=False):
    os.makedirs(objdir, exist_ok=True)
    obj = os.path.join(objdir, (stem or os.path.splitext(os.path.basename(src))[0]) + '.obj')
    for n in os.listdir(objdir):                    # no stale object in ANY letter case: under Wine the compiler
        if n.lower() == os.path.basename(obj).lower():   # would overwrite FMTPARA.obj while we read fmtpara.obj
            os.remove(os.path.join(objdir, n))
    # a clean environment: nothing inherited can add options (WCC386 / WCL386 variables) or headers (INCLUDE)
    sysroot = os.environ.get('SystemRoot', r'C:\Windows')
    env = {'SystemRoot': sysroot, 'TEMP': os.environ.get('TEMP', ''), 'TMP': os.environ.get('TMP', ''),
           'WATCOM': winhost.winpath(WAT), 'INCLUDE': winhost.winpath(os.path.join(WAT, 'H')),
           'PATH': os.pathsep.join([os.path.join(WAT, 'BINNT'), os.path.join(sysroot, 'System32')])}
    # Watcom takes '/' for an option prefix: give it Windows paths
    cmd = [os.path.join(WAT, 'BINNT', 'WCC386.EXE')] + opts.split() + ['-fo=' + winhost.winpath(obj), winhost.winpath(src)]
    cwd = objdir                                    # .err files land in objdir
    if in_srcdir:                                   # engine style: relative includes from the module's directory;
        cmd[-1] = os.path.basename(src)             # 10.0a also crashes on some long absolute source paths
        cwd = os.path.dirname(os.path.abspath(src))
        import build_src                            # a module built from a parent directory (build_src.FROM_DIR)
        for k, v in build_src.FROM_DIR.items():
            rel = ntpath.relpath(k, v)              # e.g. net\net.c
            if winhost.winpath(src).lower().endswith('\\' + rel.lower()):
                cmd[-1], cwd = rel, os.path.abspath(src)[:-len(rel) - 1]
    if in_srcdir and 'l:\\simtex' in open(src, encoding='latin-1').read().lower():
        import build_src                            # l:\simtex\wsimtex.h needs the build's SUBSTed L: (src/)
        with build_src.EngineDrives():
            r = winhost.run(cmd, capture_output=True, text=True, env=env, cwd=cwd)
    else:
        try:                                        # a compiler crash under Wine can hang (winedbg); never wait forever
            r = winhost.run(cmd, capture_output=True, text=True, env=env, cwd=cwd, timeout=300)
        except subprocess.TimeoutExpired:
            raise SystemExit('Error! compile timed out (300 s): ' + src)
    if r.returncode:
        raise SystemExit(r.stdout + r.stderr)
    return obj


def main():
    src = sys.argv[1]
    global WAT
    opts = DEFAULT
    for a in sys.argv[2:]:
        if a.startswith('-O'):
            opts = a[2:]
        elif a.startswith('-W'):                       # -W100a / -W105 / -W106 / -W110: another Watcom release
            WAT = os.path.abspath(os.path.join(ROOT, '..', 'toolchain', 'watcom' + a[2:]))
    verbose = '-v' in sys.argv
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    where = addresses(os.path.basename(src))
    given = [a[5:] for a in sys.argv[2:] if a.startswith('-obj=')]
    obj = given[0] if given else compile_c(src, opts, os.environ.get('WTRY_OBJDIR') or os.path.join(ROOT, 'work', 'try'), in_srcdir='WLIBS' in WAT
                                           or 'watcom100a' in WAT)
    mod = next(omf32.modules(open(obj, 'rb').read()))
    cs = mod.code_segs()
    pubs = sorted((o, n) for n, s, o in mod.publics if s in cs)
    seg = cs[0]
    code, mask = bytes(mod.data[seg]), mod.mask[seg]
    same = rel = 0
    import bisect
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8')]
    gcode = sorted((int(r[0], 16), r[1]) for r in rows if r[2] == 'code')

    def target(i, buf, base, table):
        """(routine, offset) that the rel32 operand buf[i:i+4] (instruction ending at i + 4) points at."""
        t = base + i + 4 + int.from_bytes(buf[i:i + 4], 'little', signed=True)
        j = bisect.bisect_right([x for x, n in table], t) - 1
        return (table[j][1].rstrip('_'), t - table[j][0]) if j >= 0 else None

    def displacement_only(mine, game, off, a, diffs):
        """True when every differing byte sits in the rel32 of a call / jmp / jcc with the same target routine +
        offset on both sides."""
        ops = set()
        for i in diffs:
            j = next((j for j in range(max(0, i - 4), i) if mine[j] == game[j] and (mine[j] in (0xe8, 0xe9) or (
                j > 0 and mine[j - 1] == game[j - 1] == 0x0f and 0x80 <= mine[j] <= 0x8f))), None)
            if j is None or j + 5 > min(len(mine), len(game)):
                return False
            ops.add(j + 1)
        return all(target(o, mine, off, pubs) == target(o, game, a, gcode) for o in ops)
    for k, (off, name) in enumerate(pubs):
        end = pubs[k + 1][0] if k + 1 < len(pubs) else len(code)
        cname = name[:-1] if name.endswith('_') else name
        if cname not in where:
            print('  %-32s not in the game' % cname)
            continue
        a, size = where[cname]
        mine = code[off:end]
        game = img[a - B:a - B + size]
        diffs = [i for i in range(max(len(mine), len(game)))
                 if i >= len(mine) or i >= len(game) or (not mask[off + i] and mine[i] != game[i])]
        nd = len(diffs)
        if diffs and ALIGN:
            # WTRY_ALIGN=1: also count by alignment (difflib), our fixup bytes taken from the game at the same
            # offset - an inserted / dropped byte then costs about one byte, not every byte after it; report
            # the smaller count (SAME still needs the positional match)
            import difflib
            m2 = bytes(game[i] if i < len(game) and mask[off + i] else mine[i] for i in range(len(mine)))
            sm = difflib.SequenceMatcher(None, m2, bytes(game), autojunk=False)
            nd = min(nd, max(len(mine), len(game)) - sum(b.size for b in sm.get_matching_blocks()))
        tag = 'SAME' if not diffs and len(mine) == size else '%d bytes differ (ours %d, game %d)' % (
            nd, len(mine), size)
        if diffs and len(mine) == size and displacement_only(mine, game, off, a, diffs):
            tag = 'SAME (rel)'
        same += tag == 'SAME'
        rel += tag == 'SAME (rel)'
        print('  %-32s %s' % (cname, tag))
        if verbose and diffs:
            for i in range(0, max(len(mine), len(game)), 16):
                a1 = mine[i:i + 16].hex(' ')
                a2 = game[i:i + 16].hex(' ')
                print('    +%03x ours %-48s\n         game %-48s%s' % (i, a1, a2, '  <--' if a1 != a2 else ''))
    print('%d of %d functions identical%s  (%s wcc386 %s)' % (same, len(pubs), ' + %d SAME (rel)' % rel if rel else '',
                                                             os.path.basename(WAT), opts))


if __name__ == '__main__':
    main()
