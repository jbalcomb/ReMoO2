r"""TEST EXE from the C drafts, matched or not (behaviour test; the identity check is tools/check.sh and is not touched).
The original's stand-ins stay whole. The chosen drafts are compiled, their code is appended in a new code segment, and
the first 5 bytes of each replaced routine become a jump to our version, so data stays in the original's place and
routines can be switched one at a time (to find the one that misbehaves).
  python3 -I tools/hybrid.py OUT.EXE [-x FUNC,FUNC..] TRIAL.c[:FUNC,FUNC..] ...      (-x = leave these original)
Needs a passing tools/check.sh first (work/standin, work/obj). Writes work/hybrid/ and OUT.EXE only.
Our initialised data and globals are NOT used: references go to the original's variable of that name. String literals
and data without a name in the original are carried with the code."""
import bisect, collections, json, os, re, shutil, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from concurrent.futures import ThreadPoolExecutor
import omf32, omf_patch, winhost, wtry  # noqa: E401,E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
OUT = os.path.join(ROOT, 'work', 'hybrid')
STD = os.path.join(ROOT, 'work', 'standin')
WAT = os.path.join(ROOT, '..', 'toolchain', 'watcom106')
ORIG = os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE')
APP = 0x26654                                          # the DOS extender in front of the program itself


def fixups(blob):
    """[(segdef index, offset, location type, self-relative, ('S', segdef) | ('E', extern name), displacement)]"""
    ext, grp, out, last, thr = [''], [None], [], None, {}
    lnames = ['']
    for typ, b in omf_patch.records(blob):
        q = 0
        if typ == 0x96:
            while q < len(b):
                lnames.append(b[q + 1:q + 1 + b[q]].decode('latin-1')); q += 1 + b[q]
        elif typ in (0x8C, 0xB4, 0xB5):                # EXTDEF, LEXTDEF
            while q < len(b):
                ext.append(b[q + 1:q + 1 + b[q]].decode('latin-1')); q += 1 + b[q]
                _, q = omf32.index(b, q)
        elif typ == 0xB0:
            raise SystemExit('COMDEF not handled')
        elif typ in (0xA0, 0xA1):
            s, q = omf32.index(b, 0)
            last = (s, struct.unpack_from('<I' if typ == 0xA1 else '<H', b, q)[0])
        elif typ in (0x9C, 0x9D):
            while q < len(b):
                if not b[q] & 0x80:                    # THREAD
                    d, meth, t = b[q] & 0x40, (b[q] >> 2) & 7, b[q] & 3; q += 1; ix = 0
                    if not d or meth < 3:
                        ix, q = omf32.index(b, q)
                    if not d:
                        thr[t] = (meth & 3, ix)
                    continue
                loc, selfrel, where = (b[q] >> 2) & 0xf, not b[q] & 0x40, ((b[q] & 3) << 8) | b[q + 1]
                f = b[q + 2]; q += 3
                if not f & 0x80 and (f >> 4) & 7 < 3:
                    _, q = omf32.index(b, q)
                if f & 8:
                    meth, ix = thr[f & 3]
                else:
                    meth = f & 3; ix, q = omf32.index(b, q)
                disp = 0
                if not f & 4:
                    disp = struct.unpack_from('<I' if typ == 0x9D else '<H', b, q)[0]; q += 4 if typ == 0x9D else 2
                if meth not in (0, 2):
                    raise SystemExit('fixup target method %d' % meth)
                out.append((last[0], last[1] + where, loc, selfrel, ('S', ix) if meth == 0 else ('E', ext[ix]), disp))
    return out


def main():
    a = sys.argv[1:]; out = os.path.abspath(a.pop(0)); skip = set()
    if a[0] == '-x':
        skip = set(a[1].split(',')); a = a[2:]
    park = {}
    for l in open(os.path.join(ROOT, 'trials', 'PARKED.txt'), encoding='latin-1'):
        f = l.rstrip('\r\n').split('\t')
        if len(f) >= 2:
            park[f[1]] = (f[0].upper(), f[2] if len(f) > 2 and f[2] else '-oaxs -3r -zq -bt=dos')
    code, dat = {}, {}                                 # (module, C name) -> address
    sym = lambda n: n[:-1] if n.endswith('_') else n[1:] if n.startswith('_') else n
    for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8'):
        f = l.rstrip('\n').split('\t'); (code if f[2] == 'code' else dat)[f[4].upper(), f[1]] = int(f[0], 16)
    # entered from outside in their first 5 bytes (a small neighbour does `push 1` and jumps to X+2): our jump there would be run from
    # its middle, garbage that depends on the address. Such a routine is only ours if all those neighbours are ours too.
    start = sorted(set(code.values())); size = {v: w - v for v, w in zip(start, start[1:])}
    mid = {}
    for l in list(open(os.path.join(ROOT, 'tools', 'midentry.tsv')))[1:]:
        f = l.rstrip('\n').split('\t'); mid[f[1].upper(), f[2]] = f[3].split()
    names = json.load(open(os.path.join(STD, 'names.json')))
    stem = {m.upper(): s for s, m in names['modules'].items()}
    shutil.rmtree(OUT, ignore_errors=True); os.makedirs(OUT)
    for f in os.listdir(STD):
        if f.endswith('.obj') or f in ('wstub.exe', 'link.lnk'):
            shutil.copy(os.path.join(STD, f), OUT)
    env = dict(os.environ, WATCOM=winhost.winpath(WAT))

    def one(spec):
        t, _, only = spec.partition(':'); only = set(only.split(',')) if only else None
        mod, opts = park[t]; st = stem[mod]; tag = re.match(r't\d+', t)[0]
        src = os.path.join(OUT, mod.split('\\')[-1].lower()); shutil.copy(os.path.join(ROOT, 'trials', t), src)
        blob = open(wtry.compile_c(src, opts, OUT, tag + '_c'), 'rb').read()
        o = next(omf32.modules(blob)); cs = o.code_segs()[0]; text = o.data[cs]
        fx = {}
        for s, off, loc, rel, tgt, disp in fixups(blob):
            fx.setdefault(s, {})[off] = (loc, rel, tgt, disp)
        pubs = collections.defaultdict(list)
        for n, s, off in o.publics:
            pubs[s].append((off, n))
        own = {n: (s, off) for s, v in pubs.items() for off, n in v}
        L, extrn, carried, alias = ['.386p'], set(), set(), set()
        here_ = {sym(n) for off, n in pubs[cs]}
        ours = lambda f: f in here_ and (mod, f) in code and f not in skip and (only is None or f in only) \
            and size.get(code[mod, f], 5) >= 5
        keep = skip | {f for (m, f), g in mid.items() if m == mod and not all(ours(x) for x in g)}
        back = {off: code[mod, sym(n)] for off, n in pubs[cs] if (mod, sym(n)) in code
                and (sym(n) in keep or (only is not None and sym(n) not in only))       # these stay original
                and min([x for x, _ in pubs[cs] if x > off] + [len(text)]) - off >= 5}

        def ref(tgt, disp):
            """assembler text for the address (target + displacement)"""
            if tgt[0] == 'E':
                va = dat.get((mod, sym(tgt[1])))         # a variable of this module (it may be private there)
                if va is not None:
                    alias.add(va); extrn.add('H_%08X' % va); return 'H_%08X + %d' % (va, disp)
                extrn.add(tgt[1]); return tgt[1] + (' + %d' % disp if disp else '')
            if tgt[1] == cs:
                return '%s_S%d + %d' % (tag, cs, disp)
            p = sorted(pubs[tgt[1]]); k = bisect.bisect_right([x for x, n in p], disp) - 1
            if k >= 0 and (mod, sym(p[k][1])) in dat:
                va = dat[mod, sym(p[k][1])]; alias.add(va); extrn.add('H_%08X' % va)
                return 'H_%08X + %d' % (va, disp - p[k][0])
            carried.add(tgt[1]); return '%s_S%d + %d' % (tag, tgt[1], disp)

        def emit(s):
            d, marks, body, line = o.data[s], collections.defaultdict(list), [], []
            for off, n in pubs[s]:
                marks[off].append(n)

            def flush():
                if line:
                    body.append(' db ' + ','.join('0%02Xh' % x for x in line)); line.clear()
            body.append('%s_S%d label byte' % (tag, s)); q = 0; F = fx.get(s, {})
            while q < len(d):
                if s == cs and q in marks:
                    flush(); body += ['N_%s_%s label near' % (tag, n) for n in marks[q]]
                if s == cs and q in back:              # our copy of a routine that stays original: go there
                    alias.add(back[q]); extrn.add('H_%08X|near' % back[q]); flush()
                    body.append(' jmp near ptr H_%08X' % back[q]); q += 5
                    while q < len(d) and (any(q - k in F for k in (1, 2, 3)) or (q in F and F[q][1])
                                           or (d[q - 1] == 0x0F and d[q] & 0xF0 == 0x80 and q + 1 in F)):
                        line.append(0xCC); q += 1          # the rest of an operand whose opcode is gone
                    continue
                if q in F:
                    loc, rel, tgt, disp = F[q]
                    if loc not in (9, 13):
                        raise SystemExit('%s: fixup location %d' % (t, loc))
                    here = struct.unpack_from('<i', d, q)[0]
                    if tgt[0] == 'E' and tgt[1] in own:         # this draft's own, used before its definition
                        tgt, disp = ('S', own[tgt[1]][0]), disp + own[tgt[1]][1]
                    if rel and tgt == ('S', cs):
                        line += struct.pack('<i', disp + here - q - 4)
                    elif rel:
                        n = 2 if len(line) > 1 and line[-2] == 0x0F and line[-1] & 0xF0 == 0x80 else 1
                        op = line[-n:]; del line[-n:]; flush()
                        ins = {0xE8: 'call', 0xE9: 'jmp'}.get(op[-1]) if n == 1 else \
                            'j' + 'o no b ae e ne be a s ns p np l ge le g'.split()[op[-1] & 15]
                        if not ins or here or disp:
                            raise SystemExit('%s: relative fixup after %r' % (t, op))
                        extrn.add(tgt[1] + '|near'); body.append(' %s near ptr %s' % (ins, tgt[1]))
                    else:
                        flush(); body.append(' dd ' + ref(tgt, disp + here))
                    q += 4; continue
                line.append(d[q]); q += 1
                if len(line) >= 18:                        # WASM hangs on a line over 255 characters; the last two
                    k, line[:] = line[-2:], line[:-2]      # bytes wait: they may be the opcode of a call / jcc
                    flush(); line += k
            flush(); return body
        B = emit(cs); done = {cs}
        while carried - done:
            for s in sorted(carried - done):
                done.add(s); B += [' align 4'] + emit(s)
        near = {x[:-5] for x in extrn if x.endswith('|near')}
        L += ['extrn %s:%s' % (n, 'near' if n in near else 'byte') for n in sorted({x.split('|')[0] for x in extrn})]
        L += ['public N_%s_%s' % (tag, n) for off, n in pubs[cs]]
        L += ["HYB_TEXT segment dword public use32 'CODE'", ' assume cs:HYB_TEXT'] + B + ['HYB_TEXT ends', 'end']
        open(os.path.join(OUT, tag + 'n.asm'), 'w', newline='\r\n').write('\n'.join(L) + '\n')
        # the module's stand-in: a jump at each replaced routine, a public name for its variables
        want = {}
        for off, n in pubs[cs]:
            f = sym(n)
            if (mod, f) in code and f not in keep and (only is None or f in only):
                want[code[mod, f]] = 'N_%s_%s' % (tag, n)
        S = open(os.path.join(STD, st + '.asm')).read().split('\n'); R, va, need, seg, used, seen = [], None, 0, None, set(), set()
        i = 0
        while i < len(S):
            l = S[i]; i += 1; m = re.match(r'(?:L|P)_([0-9A-F]{8})(?:_\d+)? label byte', l)
            if m:
                va = int(m[1], 16); R.append(l)
                if va in alias and va not in seen:
                    seen.add(va); R.append('H_%08X label byte' % va)
                nx = S[i] if i < len(S) else ''
                if va in want and va not in used and not re.search(r'label byte', nx):
                    got, j, rest = 0, i, []            # take whole db / dd items until 5 bytes are covered
                    while got < 5 and re.match(r'        d[bd] ', S[j]):
                        it = S[j].split(None, 1); bs = it[1].split(',') if it[0] == 'db' else [None] * 4
                        take = min(5 - got, len(bs)); got += take
                        rest = bs[take:] if it[0] == 'db' else ['0CCh'] * (4 - take); j += 1
                    if got == 5:
                        used.add(va); R.append(' jmp near ptr ' + want[va])
                        if rest:
                            R.append('        db ' + ','.join(rest))
                        i = j
                continue
            R.append(l)
        small = ['%s:%s' % (t, n) for v, n in want.items() if v not in used] + ['%s:%s' % (t, f) for f in sorted(keep - skip) if f in here_]
        if alias - seen:
            raise SystemExit('%s: no label for %s' % (t, ['%X' % v for v in alias - seen]))
        k = R.index('.386p') + 1
        R[k:k] = ['public H_%08X' % v for v in sorted(alias)] + ['extrn %s:near' % want[v] for v in sorted(used)]
        open(os.path.join(OUT, st + '.asm'), 'w', newline='\r\n').write('\n'.join(R)); os.remove(os.path.join(OUT, st + '.obj'))
        for f in (st, tag + 'n'):
            r = winhost.run([os.path.join(WAT, 'BINNT', 'WASM.EXE'), '-q', f + '.asm'], capture_output=True, text=True, env=env, cwd=OUT,
                            stdin=subprocess.DEVNULL, timeout=60)
            p = os.path.join(OUT, f + '.obj')
            if r.returncode or not os.path.exists(p):
                raise SystemExit('WASM %s\n%s' % (f, (r.stdout + r.stderr)[:1500]))
        p = os.path.join(OUT, st + '.obj'); b = open(p, 'rb').read()
        # (HYB) the same renaming as standin_patch.py; no debug parts
        open(p, 'wb').write(omf_patch.patch(b, mod, names['rename'], set(names['statics'])))
        return tag + 'n', len(used), small

    with ThreadPoolExecutor(5) as ex:
        res = list(ex.map(one, a))
    newfiles = [x[0] for x in res]; total = sum(x[1] for x in res); small = sum((x[2] for x in res), [])
    lnk = open(os.path.join(OUT, 'link.lnk'), newline='').read().replace('standin.', 'hybrid.')
    open(os.path.join(OUT, 'link.lnk'), 'w', newline='').write(lnk + ''.join('file %s.obj\r\n' % f for f in newfiles))
    r = winhost.run([os.path.join(WAT, 'BINNT', 'WLINK.EXE'), '@link.lnk'], capture_output=True, text=True, env=env, cwd=OUT,
                            stdin=subprocess.DEVNULL, timeout=60)
    log = r.stdout + r.stderr
    if r.returncode or re.search(r'error|undefined', log, re.I) or not os.path.exists(os.path.join(OUT, 'hybrid.exe')):
        raise SystemExit('WLINK\n' + '\n'.join(log.split('\n')[:40]))
    open(out, 'wb').write(open(ORIG, 'rb').read()[:APP] + open(os.path.join(OUT, 'hybrid.exe'), 'rb').read())
    print('%s: %d routines of %d drafts are ours; left original (under 5 bytes or shared): %d %s' % (
        out, total, len(a), len(small), ' '.join(small[:6])))


if __name__ == '__main__':
    main()
