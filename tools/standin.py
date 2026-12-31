"""LINK TEST: stand-in objects made from ORION2.EXE's own bytes, one WASM source per module, linked with WLINK to
check that we reproduce the LE image (layout, pages, fixups) of the original link.
  - object order: one total order merged (topological sort) from the code order and every data run's order
  - segments: a new segment wherever that order restarts in an object (C00.. code, D.. initialized data,
    B.. BSS, STACK), all declared in link order by order.asm (linked first) so WLINK places them as found
  - each module: its address ranges (gap bytes up to the next range included), `dd L_<target>` at every fixup,
    `L_<address>` labels (public) at every fixup target, BSS as `db n dup(?)`; entry = `end` in cstrt386
  python -I tools/standin.py  -> work/standin/*.asm, order.asm, link.lnk;  then tools/standin_build.sh"""
import collections
import heapq
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import le_flat  # noqa: E402
import wdbg  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
EXE = os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE')
OUT = os.path.join(ROOT, 'work', 'standin')
BASE = {1: 0x10000, 2: 0x170000}
import re
# modules whose original object gave its fixups out of address order (link test: only RAD's Smacker library)
REORDER_RX = re.compile(r'.')                     # all modules: recovered reading order
RELOC_BLOCK = 42                                  # WLINK relocation block: 512 bytes / 12-byte entries
REAL_SEGS = {'C01': ('_TEXT', 'CODE'), 'D00': ('_NULL', 'BEGDATA'), 'D01': ('CONST', 'DATA'),
             'D02': ('CONST2', 'DATA'), 'D03': ('_DATA', 'DATA'), 'B06': ('_BSS', 'BSS')}


_LIBALIGN = None
_ALIGN = {1: 'byte', 2: 'word', 3: 'para', 4: 'page', 5: 'dword'}


def seg_align(module, seg, cls, start):
    """The original object's alignment of one segment (WASM keyword)."""
    global _LIBALIGN
    if _LIBALIGN is None:
        import omf32
        _LIBALIGN = {}
        lib = os.path.join(ROOT, '..', 'toolchain', 'watcom106', 'LIB386')
        for f in ('DOS/CLIB3R.LIB', 'MATH387R.LIB', 'MATH3R.LIB', 'PLIB3R.LIB'):
            for mo in omf32.modules(open(os.path.join(lib, f), 'rb').read()):
                for i, s in enumerate(mo.segs):
                    if s:
                        _LIBALIGN.setdefault(mo.name, {})[s[0]] = mo.align.get(i)
    if module in _LIBALIGN:
        k = _LIBALIGN[module].get(seg)
        return _ALIGN.get(k, 'byte') if k is not None and start % (4 if k == 5 else 2 if k == 2 else 1) == 0 \
            else 'byte'
    if module.lower().endswith('.c') and seg in ('CONST', 'CONST2', '_DATA', '_BSS') and start % 4 == 0:
        return 'dword'
    if module.lower().endswith('.c') and cls == 'CODE' and start % 16 == 0:
        return 'para'                       # -ot compiles para-align _TEXT (e.g. capture.c after cstrt386)
    return 'byte'


def total_order(g, ranges):
    """Object order: a module with code sits at its LARGEST code range (cstrt386's BEGTEXT and the small extra
    pieces of assembler modules are in segments of their own); a data-only module goes right after the nearest
    preceding module of its data neighbourhood that has a code position."""
    big = {}
    for a, s, m, seg in ranges:
        if seg == 1 and (m not in big or s > big[m][1]):
            big[m] = (a, s)
    key = {m: float(a) for m, (a, s) in big.items()}
    data = [m for a, s, m, seg in ranges if seg == 2]
    last = None
    bump = 0
    for m in data:
        if m in key:
            last = m
        elif m not in key:
            bump += 1
            key[m] = (key[last] if last else 0.0) + bump * 1e-6
    return sorted(key, key=lambda m: key[m])


def constrain_order(order, ranges):
    """WLINK reads relocations object by object, so the recovered reading order of each page that is not in
    address order (tools/wlink_relocs.py) gives the relative OBJECT order of the modules on it. Apply those
    constraints to the heuristic order (topological sort, ties by the heuristic position); segments are then
    recomputed from the result."""
    import bisect
    import wlink_relocs
    fx, inverted = wlink_relocs.reading_order(EXE)
    st = [r[0] for r in ranges]
    succ, indeg = collections.defaultdict(set), collections.Counter()
    bypg = collections.defaultdict(list)
    for va, (p2, k) in fx.items():
        bypg[p2].append((k, va))
    for pg in bypg:                                   # every page: its reading order = object order there
        seq = sorted(bypg[pg])
        mods = []
        for k, va in seq:
            m = ranges[bisect.bisect_right(st, va) - 1][2]
            if not mods or mods[-1] != m:
                mods.append(m)
        for a, b in zip(mods, mods[1:]):
            if a != b and b not in succ[a]:
                succ[a].add(b); indeg[b] += 1
    pos = {m: k for k, m in enumerate(order)}
    heap = [(pos[m], m) for m in order if indeg[m] == 0]
    heapq.heapify(heap)
    out = []
    while heap:
        _, m = heapq.heappop(heap)
        out.append(m)
        for b in succ[m]:
            indeg[b] -= 1
            if indeg[b] == 0:
                heapq.heappush(heap, (pos[b], b))
    if len(out) != len(order):
        raise SystemExit('reading-order constraints conflict')
    return out


def total_order_merge(g, ranges):
    """(unused: first attempt) Merge the per-object module sequences into one order - cycles, see PROCESS_LOG."""
    code = [m for a, s, m, seg in ranges if seg == 1]
    data = [m for a, s, m, seg in ranges if seg == 2]
    first_code = {}
    for k, m in enumerate(code):
        first_code.setdefault(m, k)
    seqs = []
    for sq in (code, data):                           # split into runs: a module seen again, or (data) the
        run = []                                      # code order going back = a new segment
        for m in sq:
            back = (sq is data and run and m in first_code and run[-1] in first_code
                    and first_code[m] < first_code[run[-1]])
            if run and (m in run or back):
                seqs.append(run); run = []
            run.append(m)
        seqs.append(run)
    succ, indeg = collections.defaultdict(set), collections.Counter()
    nodes = set()
    for sq in seqs:
        dedup = [m for k, m in enumerate(sq) if k == 0 or sq[k - 1] != m]
        nodes.update(dedup)
        for a, b in zip(dedup, dedup[1:]):
            if a != b and b not in succ[a]:
                succ[a].add(b); indeg[b] += 1
    key = {m: (first_code.get(m, 10 ** 6), m) for m in nodes}
    heap = [key[m] for m in nodes if indeg[m] == 0]
    heapq.heapify(heap)
    order = []
    while heap:
        _, m = heapq.heappop(heap)
        order.append(m)
        for b in succ[m]:
            indeg[b] -= 1
            if indeg[b] == 0:
                heapq.heappush(heap, key[b])
    if len(order) != len(nodes):
        raise SystemExit('order constraints have a cycle (%d of %d placed)' % (len(order), len(nodes)))
    return order


def main():
    img, info = le_flat.flatten(EXE)
    g = wdbg.Dbg(EXE)
    B0 = info['base']
    objs = {o['n']: o for o in info['objects']}
    stack_ptr = info['stack']
    init_end = 0x170000 + 0x13071                     # end of the stored data pages
    ranges = sorted((BASE[s] + o, sz, m, s) for s, o, sz, m in g.addrs())
    # object order = the debug info's MODULE LIST (WLINK numbers the modules in the order it reads the objects);
    # the heuristic order + reading-order constraints (total_order / constrain_order) were the first approach
    have = {m for a, s, m, seg in ranges}
    order = [m['index'] for m in g.modules if m['index'] in have]
    pos = {m: k for k, m in enumerate(order)}
    # contributions: each range extended to the next range start (or the object end)
    contribs = []                                     # [start, end, module, seg, segname, cls]
    for seg in (1, 2):
        rs = [r for r in ranges if r[3] == seg]
        end_obj = objs[seg]['base'] + objs[seg]['vsize']
        segno = 0
        prev = None
        for k, (a, s, m, _) in enumerate(rs):
            e = rs[k + 1][0] if k + 1 < len(rs) else end_obj
            if seg == 2 and g.modules[m]['name'] == 'cstrt386' and s == 4096:
                e = a + s                              # STACK: cstrt386's 4096 bytes; the link adds op stack=48000
            if prev is not None and pos[m] <= pos[prev]:
                segno += 1
            prev = m
            if seg == 1:
                name, cls = ('BEGTEXT' if a == 0x10000 else 'C%02d' % segno), 'CODE'
            elif e <= init_end or a < init_end:
                name, cls = 'D%02d' % segno, 'DATA'
            elif g.modules[m]['name'] == 'cstrt386' and s == 4096:
                name, cls = 'STACK', 'STACK'
            else:
                name, cls = 'B%02d' % segno, 'BSS'
            contribs.append([a, e, m, seg, name, cls])
    # real Watcom segment names / classes where the library modules in a segment identify it (tools/seg_names.py),
    # so a compiled object (_TEXT, CONST, CONST2, _DATA, _BSS) combines with the stand-ins; the segments only
    # assembler modules use keep synthetic names
    for c in contribs:
        if c[4] in REAL_SEGS:
            c[4], c[5] = REAL_SEGS[c[4]]
    # a stand-in piece right after a REAL object (compiled / library): WLINK must land it at its original start,
    # so it gets the alignment that pads the real object's end up to there (the stand-in pieces carry padding
    # in their bytes, real objects do not)
    real = {}
    cjp = os.path.join(ROOT, 'work', 'obj', 'compiled.json')
    if os.path.exists(cjp):
        import omf32
        for mn, v in json.load(open(cjp)).items():
            mo = next(omf32.modules(open(v['obj'], 'rb').read()))
            sz = collections.Counter()
            for s in mo.segs:
                if s:
                    sz[s[0]] += s[1]
            real[mn] = sz
    align_fix = {}
    for k in range(1, len(contribs)):
        c, p = contribs[k], contribs[k - 1]
        pm, cm = g.modules[p[2]]['name'], g.modules[c[2]]['name']
        if c[3] != p[3] or pm not in real or cm in real or p[4] not in real[pm]:
            continue
        rend = p[0] + real[pm][p[4]]
        if rend < c[0]:
            fit = [nm for al, nm in ((2, 'word'), (4, 'dword'), (16, 'para'))
                   if c[0] % al == 0 and (rend + al - 1) // al * al == c[0]]
            if fit:
                align_fix[k] = fit[0]
            else:
                print('warning: %s starts %d bytes after the real end of %s' % (cm, c[0] - rend, pm))
    # segment list in address order (first appearance), for order.asm
    seglist = []
    for c in contribs:
        if (c[4], c[5]) not in seglist:
            seglist.append((c[4], c[5]))
    # labels: every fixup target, owned by the contribution containing it (end of an object -> last one)
    starts = [c[0] for c in contribs]
    import bisect
    labels = collections.defaultdict(set)
    srcs = {}
    for va, tgt, st, pg in info['fixup_list']:
        srcs[va] = tgt
        i = bisect.bisect_right(starts, tgt) - 1
        if i < 0 or tgt > contribs[i][1] or (tgt == contribs[i][1] and i + 1 < len(contribs) and contribs[i + 1][0] == tgt):
            i = bisect.bisect_right(starts, tgt) - 1
        labels[i].add(tgt)
    labels[bisect.bisect_right(starts, info['entry']) - 1].add(info['entry'])
    _starts_pre = [c[0] for c in contribs]

    def contrib_index_pre(va):
        return bisect.bisect_right(_starts_pre, va) - 1
    for i, c in enumerate(contribs):                  # a label at every contribution start (equate base)
        labels[i].add(c[0])
    # the original debug LOCALS / TYPES (raw blocks) and LINES of each module: carried by the stand-in as
    # $$SYMBOLS / $$TYPES segments and LINNUM records, like the Watcom-compiled objects did
    import wlocals
    import wlines
    dbgseg = {}                                       # module -> (locals bytes, [addr field offsets], types bytes)
    dbglines = {}                                     # module -> [(address, line)]
    lstarts = wlines.range_starts(g)
    for m in order:
        md = g.modules[m]
        lb = wlocals.blocks(g, md['locals'])
        tb = wlocals.blocks(g, md['types'])
        if lb or tb:
            loc = lb[0] if lb else b''
            fields = []
            q = 0
            while q < len(loc) and loc[q]:
                n, k = loc[q], loc[q + 1]
                if k in (0x12, 0x32):                 # MODULE386 / SET_BASE386: 48-bit address at +2
                    off, sg = struct.unpack_from('<IH', loc, q + 2)
                    va = BASE[sg] + off
                    fields.append((q + 2, va))
                    labels[contrib_index_pre(va)].add(va)
                q += n
            dbgseg[m] = (loc, fields, tb[0] if tb else b'')
        if md['lines'][1]:                            # one record per ORIGINAL line segment (WLINK makes one
            recs = []                                 # line segment per LINNUM record; compiled modules used 32
            for blk in wlocals.blocks(g, md['lines']):    # entries, the assembler ones other sizes)
                q2 = 0
                while q2 + 6 <= len(blk):
                    so, cnt = struct.unpack_from('<IH', blk, q2); q2 += 6
                    ents = [struct.unpack_from('<HI', blk, q2 + 6 * k) for k in range(cnt)]; q2 += 6 * cnt
                    recs.append([(lstarts[so] + off, ln) for ln, off in ents])
            dbglines[m] = recs
    # original symbols (names.tsv = the debug globals): placeholders P_<addr>_<n> (renamed in the .obj by
    # tools/omf_patch.py - some original names are assembler keywords), at their address in their module
    modname = {m: g.modules[m]['name'] for m in order}
    byname = {v: k for k, v in modname.items()}
    symsite = collections.defaultdict(list)           # address -> [placeholder]
    pubsyms = collections.defaultdict(list)           # module -> [(address, placeholder)] non-static, sorted
    rename, statics, nsym = {}, set(), 0
    gidx = {(s['name'], BASE[s['seg']] + s['off']): k for k, s in enumerate(g.globals)}   # original global order
    gorder = {}
    for line in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8'):
        f = line.rstrip('\n').split('\t')
        a, static, mname, linker = int(f[0], 16), f[3] == '1', f[4], f[5]
        m = byname.get(mname)
        if m is None:
            continue
        ph = 'P_%08X_%d' % (a, len(symsite[a]))
        symsite[a].append(ph)
        rename[ph] = linker
        gorder[ph] = gidx.get((linker, a), 1 << 30)
        if static:
            statics.add(ph)
        else:
            pubsyms[m].append((a, ph))
        nsym += 1
    for m in pubsyms:
        pubsyms[m].sort()
    pubaddr = {m: [a for a, ph in v] for m, v in pubsyms.items()}
    contrib_of = {}
    owner = {}
    for i, ls in labels.items():
        for t in ls:
            owner[t] = contribs[i][2]
    # targets inside a fixed-up dword can't get a label of their own: references use the contribution's start
    # label + delta (an equate exported across modules resolved to 0 in WLINK's output - first attempt)
    rel = {}
    src_set = set(srcs)
    for i, ls in labels.items():
        for tt in ls:
            if any((tt - k) in src_set for k in (1, 2, 3)) and tt not in src_set:
                rel[tt] = contribs[i][0]
    # fixup source -> (page, position) in WLINK's READING ORDER, recovered from the original page lists
    # (tools/wlink_relocs.py: 512-byte relocation blocks, newest first). Modules with a source on a page whose
    # order is not plain address order are emitted in that order (ORG pieces); all others in address order.
    import wlink_relocs
    fxorder, inverted = wlink_relocs.reading_order(EXE)
    inv_pages = set(inverted)
    pagesrc = collections.defaultdict(set)
    for va, (pg, k) in fxorder.items():
        if pg in inv_pages:
            pagesrc[pg].add(va)
    starts_all = [c[0] for c in contribs]
    reorder_mods = set()
    for pg in inv_pages:
        for va in pagesrc[pg]:
            reorder_mods.add(contribs[bisect.bisect_right(starts_all, va) - 1][2])
    reordered = set()
    os.makedirs(OUT, exist_ok=True)
    bymod = collections.defaultdict(list)
    for i, c in enumerate(contribs):
        bymod[c[2]].append(i)
    starts_c = [c[0] for c in contribs]

    def contrib_index(va):
        return bisect.bisect_right(starts_c, va) - 1

    def owner_mod(va):
        return contribs[contrib_index(va)][2]
    # L_ labels needed across modules: targets with no public symbol of their module before them
    # cross-module references to an address with no public symbol of its module before it: segment-relative from
    # the referencing module's own (possibly zero-length) piece of that segment - like the original objects did
    segpieces = collections.defaultdict(dict)         # segment name -> {module: piece start}
    segend = {}
    for c in contribs:
        segpieces[c[4]].setdefault(c[2], c[0])
        segend[c[4]] = max(segend.get(c[4], 0), c[1])

    def piece_start(seg, m):
        if m in segpieces[seg]:
            return segpieces[seg][m]
        later = [segpieces[seg][x] for x in segpieces[seg] if pos[x] > pos[m]]
        return min(later) if later else segend[seg]
    emptyseg = collections.defaultdict(set)           # module -> segments it must declare (zero length)
    xref_l = set()
    for va, tg in srcs.items():
        sm, tm = owner_mod(va), owner_mod(tg)
        if sm == tm:
            continue
        ok = False
        if tm in pubaddr:
            k2 = bisect.bisect_right(pubaddr[tm], tg) - 1
            ok = k2 >= 0 and contrib_index(pubaddr[tm][k2]) == contrib_index(tg)
        if not ok:
            seg = contribs[contrib_index(tg)][4]
            if sm not in segpieces[seg]:
                emptyseg[sm].add(seg)
    files = []
    linesout = {}
    inside = 0
    for m in order:
        fn = 'm%03d.asm' % pos[m]
        files.append(fn[:-4] + '.obj')
        L = ['; stand-in for %s (bytes of the original ORION2.EXE)' % g.modules[m]['name'], '.386p']
        defined = set()
        used = set()
        body = []
        symdone, mypubs, ext, segrefs = set(), [], set(), set()
        for i in bymod[m]:
            a, e, _, seg, name, cls = contribs[i]
            # each stand-in segment gets its ORIGINAL object's alignment (PROCESS_LOG step 51): library modules
            # from the 10.6 .LIB objects, the game / engine C modules' data segments dword (as wcc386 declares
            # them), the rest byte - so WLINK pads after a compiled object exactly as in the original link
            align = align_fix.get(i) or seg_align(g.modules[m]['name'], name, cls, a)
            body.append('%s segment %s public use32 \'%s\'' % (name, align, cls))
            labs = sorted(labels.get(i, ()))
            labset = set(labs)
            li = 0
            if cls in ('BSS', 'STACK'):
                p = a
                sites = sorted(set(labs) | {s for s in symsite if a <= s < e})
                for t in sites + [e]:
                    if t > p:
                        body.append('        db %d dup(?)' % (t - p)); p = t
                    if (t < e or (t == e and t in labels.get(i, ()))) and t in labset and t not in defined:
                        body.append('L_%08X label byte' % t); defined.add(t)
                    if t < e and t in symsite and t not in symdone:
                        symdone.add(t)
                        for ph in symsite[t]:
                            body.append('%s label byte' % ph); mypubs.append(ph)
                body.append('%s ends' % name)
                continue
            # pieces: [a, first fixup) then one piece per fixup source up to the next; emitted in the order the
            # original object gave its fixups (first appearance in the LE fixup table - WLINK lists a page's
            # fixups in reading order), with ORG where that is not address order
            fx = sorted(q for q in srcs if a <= q and q + 4 <= e)
            cuts = [a] + [q for q in fx if q > a]
            pieces = [(cuts[k], cuts[k + 1] if k + 1 < len(cuts) else e) for k in range(len(cuts))]
            head = [pc for pc in pieces if pc[0] not in srcs]
            rest = [pc for pc in pieces if pc[0] in srcs]
            if m in reorder_mods:                       # modules on pages WLINK read out of address order
                rest.sort(key=lambda pc: (fxorder.get(pc[0], 1 << 30), pc[0]))
            seq = head + rest
            line = []

            def flush():
                if line:
                    body.append('        db ' + ','.join('0%02Xh' % x for x in line))
                    line.clear()
            nexp = a                                    # where the location counter is
            for ps, pe in seq:
                if ps != nexp:
                    flush(); body.append('        org %d' % (ps - a)); reordered.add(m)
                q = ps
                while q < pe:
                    if q in labset and q not in defined:
                        flush(); body.append('L_%08X label byte' % q); defined.add(q)
                    if q in symsite and q not in symdone:
                        flush(); symdone.add(q)
                        for ph in symsite[q]:
                            body.append('%s label byte' % ph); mypubs.append(ph)
                    if q in srcs and q + 4 <= pe:
                        flush()
                        tg = srcs[q]
                        tm = owner_mod(tg)
                        sym = None
                        if tm != m and tm in pubaddr:           # another module: its nearest public symbol
                            k2 = bisect.bisect_right(pubaddr[tm], tg) - 1
                            if k2 >= 0 and contrib_index(pubaddr[tm][k2]) == contrib_index(tg):
                                sym = pubsyms[tm][k2]
                        if sym is not None:
                            d0 = tg - sym[0]
                            body.append('        dd %s%s' % (sym[1], ' + %d' % d0 if d0 else '')); ext.add(sym[1])
                        elif tm != m:
                            # relative to a LOCAL label at this module's own piece of the target's segment (a bare
                            # segment name gives WASM a far pointer: offset 0 + a selector placeholder)
                            seg = contribs[contrib_index(tg)][4]
                            ps = piece_start(seg, m)
                            base = ('L_%08X' % ps) if m in segpieces[seg] else ('Z_%s' % seg)
                            d0 = tg - ps
                            body.append('        dd %s%s' % (base, ' + %d' % d0 if d0 else ''))
                        elif tg in rel:
                            body.append('        dd L_%08X + %d' % (rel[tg], tg - rel[tg])); used.add(rel[tg])
                        else:
                            body.append('        dd L_%08X' % tg); used.add(tg)
                        q += 4
                        continue
                    line.append(img[q - B0]); q += 1
                    if len(line) == 16:
                        flush()
                flush()
                nexp = pe
            if nexp != e:
                body.append('        org %d' % (e - a))   # leave the counter at the end of the contribution
            if e in labels.get(i, ()) and e not in defined:
                body.append('L_%08X label byte' % e); defined.add(e)
            body.append('%s ends' % name)
        for seg in sorted(emptyseg.get(m, ())):
            cls = next(c[5] for c in contribs if c[4] == seg)
            body.insert(0, "%s ends" % seg)
            body.insert(0, "Z_%s label byte" % seg)
            body.insert(0, "%s segment byte %s use32 '%s'" % (seg, 'stack' if cls == 'STACK' else 'public', cls))
        mysegs = sorted(s for s in emptyseg.get(m, ()) if next(c[5] for c in contribs if c[4] == s) != 'CODE')
        for i in bymod[m]:
            if contribs[i][5] != 'CODE' and contribs[i][4] not in mysegs:
                mysegs.append(contribs[i][4])
        for t in sorted(defined):
            if t in xref_l:
                L.append('public L_%08X' % t)
        for ph in mypubs:
            L.append('public %s' % ph)
        for t in sorted(used - defined):
            L.append('extrn L_%08X:byte' % t)
        for ph in sorted(ext - set(mypubs)):
            L.append('extrn %s:byte' % ph)
        if m in dbgseg:
            loc, fields, typ = dbgseg[m]
            if loc:
                body.append("$$SYMBOLS segment byte public use32 'DEBSYM'")
                fpos = dict(fields)
                q, line = 0, []
                while q < len(loc):
                    if q in fpos:
                        if line:
                            body.append('        db ' + ','.join('0%02Xh' % x for x in line)); line = []
                        body.append('        df L_%08X' % fpos[q]); q += 6
                        continue
                    line.append(loc[q]); q += 1
                    if len(line) == 16:
                        body.append('        db ' + ','.join('0%02Xh' % x for x in line)); line = []
                if line:
                    body.append('        db ' + ','.join('0%02Xh' % x for x in line))
                body.append('$$SYMBOLS ends')
            if typ:
                body.append("$$TYPES segment byte public use32 'DEBTYP'")
                for j in range(0, len(typ), 16):
                    body.append('        db ' + ','.join('0%02Xh' % x for x in typ[j:j + 16]))
                body.append('$$TYPES ends')
        if m in dbglines:                             # LINNUM records are added by tools/omf_patch.py
            linesout[('m%03d' % pos[m])] = []
            for rr in dbglines[m]:
                ci = contrib_index(rr[0][0])
                linesout[('m%03d' % pos[m])].append([contribs[ci][4], [[ln, a2 - contribs[ci][0]] for a2, ln in rr]])
        L += body
        if mysegs:                                     # after the segments: WASM wants them defined first
            L.append('DGROUP group ' + ', '.join(mysegs))
        L.append('end L_%08X' % info['entry'] if info['entry'] in defined else 'end')
        open(os.path.join(OUT, fn), 'w', newline='\r\n').write('\n'.join(L) + '\n')
    json.dump({'rename': rename, 'statics': sorted(statics), 'gorder': gorder, 'lines': linesout,
               'modules': {('m%03d' % pos[m]): modname[m] for m in order}},
              open(os.path.join(OUT, 'names.json'), 'w'), indent=0)
    print('original symbols %d (%d static), L_ labels exported across modules %d' % (nsym, len(statics), len(xref_l)))
    # segment order: declared (empty) in order.obj, linked FIRST but before the `debug all` directive
    # (standin_build.sh), so it sets the segment order without becoming a module of the debug block - and the
    # first real module (MOX.C) can be a compiled object
    decl = ['; segment order of the original link (declarations only)', '.386p']
    for n, c in seglist:
        decl.append("%s segment byte %s use32 '%s'" % (n, 'stack' if c == 'STACK' else 'public', c))
        if n == 'BEGTEXT':                  # cstrt386 (CLIB3R.LIB) refers to __DOSseg__; WLINK 10.6 does not define it here
            decl += ['public __DOSseg__', '__DOSseg__ label byte']
        decl.append('%s ends' % n)
    decl.append('DGROUP group ' + ', '.join(n for n, c in seglist if c != 'CODE'))
    decl.append('end')
    open(os.path.join(OUT, 'order.asm'), 'w', newline='\r\n').write('\n'.join(decl) + '\n')
    # modules the original linked that contribute no bytes (not in the address map): empty stand-ins at their
    # place in the module list
    allnames = [m['name'] for m in g.modules]
    placed = {modname[m]: files[pos[m]] for m in order}
    empties = {}
    for k2, nm in enumerate(allnames):
        if nm in placed:
            continue
        stem = 'e%03d' % k2
        open(os.path.join(OUT, stem + '.asm'), 'w', newline='\r\n').write(
            '; stand-in for %s (contributes no bytes)\n.386p\n'
            "C01 segment byte public use32 'CODE'\nC01 ends\nend\n" % nm)   # a zero-length segment: WLINK
            # leaves an object that declares nothing out of the debug module list
        prev = next(allnames[j] for j in range(k2 - 1, -1, -1) if allnames[j] in placed)
        files.insert(files.index(placed[prev]) + 1, stem + '.obj')
        placed[nm] = stem + '.obj'
        empties[stem] = nm
    names_j = json.load(open(os.path.join(OUT, 'names.json')))
    names_j['modules'].update(empties)
    json.dump(names_j, open(os.path.join(OUT, 'names.json'), 'w'), indent=0)
    # modules recovered as C (tools/build_src.py): their compiled object replaces the stand-in
    cj = os.path.join(ROOT, 'work', 'obj', 'compiled.json')
    if not os.path.exists(cj):                    # fail closed: no manifest = no claim about recovered modules
        raise SystemExit('standin.py: %s missing - run tools/build_src.py first' % cj)
    compiled = {m: v['obj'] for m, v in json.load(open(cj)).items()}
    stem2mod = dict(json.load(open(os.path.join(OUT, 'names.json')))['modules'])
    swapped = []
    for k3, f in enumerate(files):
        mod = stem2mod.get(f[:-4])
        if mod in compiled:
            files[k3] = os.path.relpath(compiled[mod], OUT).replace(os.sep, '\\')   # ..\obj\x.obj on any host
            swapped.append(mod)
    if sorted(swapped) != sorted(compiled) or len(set(files)) != len(files):
        raise SystemExit('standin.py: manifest entries not each linked exactly once: missing %s, extra %s' % (
            sorted(set(compiled) - set(swapped)), sorted(m for m in set(swapped) if swapped.count(m) > 1)))
    print('compiled modules linked instead of stand-ins: %d %s' % (len(swapped), swapped[:5]))
    body_lnk = ''.join('file %s\n' % f for f in ['order.obj'] + files)
    open(os.path.join(OUT, 'link.lnk'), 'w', newline='\r\n').write(
        'format os2 le\nop stub=wstub.exe\nop modname=xxxx\nop stack=48000\nop nodefaultlibs\nop map=standin.map\n'
        'name standin.exe\n' + body_lnk)
    print('empty modules added: %s' % list(empties.values()))
    print('modules %d, contributions %d, segments %d (%s), labels %d, fixups %d, labels inside a dd %d -> %s' % (
        len(order), len(contribs), len(seglist), ' '.join(n for n, c in seglist), sum(len(v) for v in labels.values()),
        len(srcs), inside, OUT))
    print('modules emitted out of address order (ORG): %d' % len(reordered))


if __name__ == '__main__':
    main()
