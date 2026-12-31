"""Watcom debug info, demand-loaded classes: LOCAL symbols (routines incl. statics, their parameters / locals,
module variables) and TYPES (scalars, pointers, arrays, enums, structs, procedures) of every module that has them.
Format: Open Watcom bld/wv/doc/dbg.gml + bld/exedump/c/dumpwv.c (copies in ../ref/watcom_dbginfo/).
  python -I tools/wlocals.py [EXE]   -> work/flat/locals.tsv (one line per routine / module variable)
                                        work/flat/types/<module>.h (the module's types as C declarations)"""
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
BASE = {1: 0x10000, 2: 0x170000}
REGS = ('AL AH BL BH CL CH DL DH AX BX CX DX SI DI BP SP CS SS DS ES ST0 ST1 ST2 ST3 ST4 ST5 ST6 ST7 '
        'EAX EBX ECX EDX ESI EDI EBP ESP FS GS').split()


def index(b, p):
    if b[p] & 0x80:
        return ((b[p] & 0x7f) << 8) | b[p + 1], p + 2
    return b[p], p + 1


def location(b, p):
    """(text, next position) of a location expression (single entry or a list)."""
    if b[p] > 0x80:
        n = b[p] - 0x80
        q, end, parts = p + 1, p + 1 + n, []
        while q < end:
            t, q = loc_entry(b, q)
            parts.append(t)
        return ' '.join(parts), end
    return loc_entry(b, p)


def loc_entry(b, p):
    k = b[p]
    hi, lo = k >> 4, k & 15
    if k == 0x10:
        return '[ebp%+d]' % struct.unpack_from('<b', b, p + 1)[0], p + 2
    if k == 0x11:
        return '[ebp%+d]' % struct.unpack_from('<h', b, p + 1)[0], p + 3
    if k == 0x12:
        return '[ebp%+d]' % struct.unpack_from('<i', b, p + 1)[0], p + 5
    if k == 0x20:
        o, s = struct.unpack_from('<HH', b, p + 1); return '%x:%x' % (s, o), p + 5
    if k == 0x21:
        o, s = struct.unpack_from('<IH', b, p + 1); return '%x:%x' % (s, o), p + 7
    if k == 0x22:
        return 'int %d' % struct.unpack_from('<b', b, p + 1)[0], p + 2
    if k == 0x23:
        return 'int %d' % struct.unpack_from('<h', b, p + 1)[0], p + 3
    if k == 0x24:
        return 'int %d' % struct.unpack_from('<i', b, p + 1)[0], p + 5
    if hi == 3:
        regs = [REGS[r] if r < len(REGS) else 'r%d' % r for r in b[p + 1:p + 2 + lo]]
        return ':'.join(regs), p + 2 + lo
    if hi == 4:
        return REGS[lo], p + 1
    if k in (0x50, 0x52):
        return '%s->[%s]' % ('calloc' if k == 0x50 else 'ralloc', REGS[b[p + 1]]), p + 2
    if k in (0x51, 0x53):
        return 'far->[%s:%s]' % (REGS[b[p + 1]], REGS[b[p + 2]]), p + 3
    if k == 0x68:
        return 'xchg %d' % b[p + 1], p + 2
    if hi == 6:
        return ('ind2 ind4 ind_addr286 ind_addr386 zeb zew mk_fp pop xchg add dup nop'.split()[lo]
                if lo < 12 else 'op%x' % k), p + 1
    return '?%02x' % k, p + 1


class Types:
    """One module's type table: index (1-based, in record order; FIELD / CONST / EXT_PARMS records not counted)."""
    SCAL = {0: 'int', 1: 'unsigned', 2: 'float', 3: 'void', 4: 'complex'}

    def __init__(self, blocks):
        self.t = [None]
        self.names = {}            # type index -> name (typedef or tag)
        self.tags = {}             # struct/union/enum index -> tag
        for b in blocks:
            p = 0
            while p < len(b) and b[p]:
                n, k = b[p], b[p + 1]
                rec = b[p + 2:p + n]
                if k in (0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69):
                    self.t[-1][2].append((k, rec))              # field of the last struct
                elif k in (0x51, 0x52, 0x53):
                    self.t[-1][2].append((k, rec))              # constant of the last enum
                elif k == 0x74:
                    self.t[-1][2].append((k, rec))              # continued parameter list
                elif k == 0x13 or k == 0x14:
                    pass                                        # cue table / EOF: not types
                else:
                    self.t.append((k, rec, []))
                p += n
        for i, (k, rec, _) in enumerate(self.t[1:], 1):
            if k == 0x12:                                       # NAME scope_index, type_index, name
                scope, q = index(rec, 0)
                ti, q = index(rec, q)
                nm = rec[q:].decode('latin-1')
                if scope:
                    self.tags.setdefault(ti, (self.t[scope][1].decode('latin-1'), nm))
                else:
                    self.names.setdefault(ti, nm)

    def scalar(self, sb):
        cls, size = (sb >> 4) & 7, (sb & 15) + 1
        if cls == 3:
            return 'void'
        if cls == 2:
            return {4: 'float', 8: 'double', 10: 'long double'}.get(size, 'float%d' % size)
        base = {1: 'char', 2: 'short', 4: 'long', 8: 'long long'}.get(size, 'int%d' % (size * 8))
        return ('unsigned ' if cls == 1 else 'signed ' if base == 'char' else '') + base

    def c(self, i, inner='', depth=0):
        """C declaration of `inner` with type i."""
        if i == 0 or i >= len(self.t) or depth > 20:
            return ('?' + (' ' + inner if inner else '')).strip() if i else ('void ' + inner).strip()
        if i in self.tags and depth > 0:
            kw, tag = self.tags[i]
            return ('%s %s %s' % (kw, tag, inner)).strip()
        k, rec, sub = self.t[i]
        if depth > 0 and k in (0x50, 0x60) and i in self.names:
            return ('%s %s' % (self.names[i], inner)).strip()
        if k == 0x10:
            nm = rec[1:].decode('latin-1') or self.scalar(rec[0])
            return ('%s %s' % (nm, inner)).strip()
        if k == 0x12:
            scope, q = index(rec, 0)
            ti, q = index(rec, q)
            nm = rec[q:].decode('latin-1')
            if scope:
                return ('%s %s %s' % (self.t[scope][1].decode('latin-1'), nm, inner)).strip()
            return ('%s %s' % (nm, inner)).strip()
        if 0x20 <= k <= 0x22:
            hb = rec[0] if k == 0x20 else struct.unpack_from('<H' if k == 0x21 else '<I', rec, 0)[0]
            base, _ = index(rec, {0x20: 1, 0x21: 2, 0x22: 4}[k])
            return self.c(base, '%s[%d]' % (inner, hb + 1), depth + 1)
        if k == 0x23:
            it, q = index(rec, 0)
            base, _ = index(rec, q)
            return self.c(base, '%s[]' % inner, depth + 1)
        if 0x30 <= k <= 0x32:
            sz = {0x30: 1, 0x31: 2, 0x32: 4}[k]
            base, _ = index(rec, 2 * sz)
            return self.c(base, inner, depth + 1)
        if 0x40 <= k <= 0x49:
            base, _ = index(rec, 0)
            far = '' if k in (0x40, 0x43, 0x46, 0x48) else 'far '
            return self.c(base, '*%s%s' % (far, inner), depth + 1)
        if k == 0x50:
            return ('enum %s' % inner).strip()
        if k == 0x60:
            return ('struct ? %s' % inner).strip()
        if 0x70 <= k <= 0x73:
            ret, q = index(rec, 0)
            n = rec[q]; q += 1
            ps = []
            for _ in range(n):
                if q >= len(rec):
                    break
                pt, q = index(rec, q)
                ps.append(self.c(pt, '', depth + 1))
            for kk, r2 in sub:
                q = 0
                while q < len(r2):
                    pt, q = index(r2, q)
                    ps.append(self.c(pt, '', depth + 1))
            # no parameter types = K&R `f()`; `f(void)` carries one parameter of type void (10/28)
            return self.c(ret, '(%s)(%s)' % (inner, ', '.join(ps)), depth + 1)
        if 0x80 <= k <= 0x82:
            return ('char %s[]' % inner).strip()
        return ('t%02x %s' % (k, inner)).strip()

    def decls(self):
        """C declarations of every named struct / union / enum / typedef."""
        out = []
        for i, (k, rec, sub) in enumerate(self.t[1:], 1):
            name = self.tags.get(i)
            if name is None and k in (0x50, 0x60) and i in self.names:
                name = ('typedef ' + ('struct' if k == 0x60 else 'enum'), '')
            if k == 0x60 and name:
                size = struct.unpack_from('<I', rec, 2)[0] if len(rec) >= 6 else None
                out.append('%s %s {    /* type %d%s */' % (name[0], name[1], i, ', %d bytes' % size if size is not None else ''))
                for fk, fr in reversed(sub):          # fields come in descending offset order
                    if fk in (0x61, 0x62, 0x63):
                        sz = {0x61: 1, 0x62: 2, 0x63: 4}[fk]
                        off = int.from_bytes(fr[:sz], 'little')
                        ti, q = index(fr, sz)
                        out.append('    %-50s /* +0x%x */' % (self.c(ti, fr[q:].decode('latin-1'), 1) + ';', off))
                    elif fk in (0x64, 0x65, 0x66):
                        sz = {0x64: 1, 0x65: 2, 0x66: 4}[fk]
                        off = int.from_bytes(fr[:sz], 'little')
                        sb, bs = fr[sz], fr[sz + 1]
                        ti, q = index(fr, sz + 2)
                        out.append('    %-50s /* +0x%x bit %d */' % (
                            self.c(ti, fr[q:].decode('latin-1'), 1) + ' : %d;' % bs, off, sb))
                out.append('} %s;' % self.names[i] if name[0].startswith('typedef') else '};')
            elif k == 0x50 and name:
                out.append('%s %s {    /* type %d */' % ('typedef enum' if name[0].startswith('typedef') else 'enum',
                                                         name[1], i))
                for ck, cr in sub:
                    sz = {0x51: 1, 0x52: 2, 0x53: 4}[ck]
                    v = int.from_bytes(cr[:sz], 'little', signed=True)
                    out.append('    %s = %d,' % (cr[sz:].decode('latin-1'), v))
                out.append('} %s;' % self.names[i] if name[0].startswith('typedef') else '};')
        for i, nm in self.names.items():
            k = self.t[i][0] if i < len(self.t) else None
            if k is not None and k != 0x10 and not (k in (0x50, 0x60) and i not in self.tags):
                out.append('typedef %s;    /* type %d */' % (self.c(i if i not in self.tags else i, nm, 1), i))
        return out


def blocks(g, di):
    """The demand-loaded blocks of one class of one module (link table: entries + 1 offsets)."""
    off, cnt = di
    if not cnt:
        return []
    tbl = struct.unpack_from('<%dI' % (cnt + 1), g.d, g.sec + off)
    return [g.d[g.sec + tbl[i]:g.sec + tbl[i + 1]] for i in range(cnt)]


def locals_of(g, m, types, with_blocks=False):
    """with_blocks: nested scopes become their own 'blk' rows (Watcom emits a routine's blocks, with their
    locals, BEFORE the routine record) - without it their locals land on the previous routine."""
    rows = []
    base = 0
    cur = None
    for b in blocks(g, m['locals']):
        p = 0
        while p < len(b) and b[p]:
            n, k = b[p], b[p + 1]
            r = b[p:p + n]
            if k == 0x32:                                    # SET_BASE386
                off, seg = struct.unpack_from('<IH', r, 2)
                base = BASE.get(seg, 0) + off
            elif k == 0x12:                                  # MODULE386: module variable
                off, seg = struct.unpack_from('<IH', r, 2)
                ti, q = index(r, 8)
                nm = r[q:].decode('latin-1')
                rows.append(['var', BASE.get(seg, 0) + off, 0, nm, types.c(ti, nm), '', ''])
            elif k in (0x24, 0x25):                          # NEAR_RTN_386 / FAR_RTN_386
                start, size, parent = struct.unpack_from('<IIH', r, 2)
                pro, epi = r[12], r[13]
                ti, q = index(r, 18)
                ret, q = location(r, q)
                nparm = r[q]; q += 1
                regs = []
                for _ in range(nparm):
                    t, q = location(r, q)
                    regs.append(t)
                nm = r[q:].decode('latin-1')
                cur = ['rtn', base + start, size, nm, types.c(ti, nm), ' '.join(regs), []]
                rows.append(cur)
            elif k == 0x23:                                  # BLOCK_386 (nested scope)
                if with_blocks:
                    start, size = struct.unpack_from('<II', r, 2)
                    cur = ['blk', base + start, size, '{block}', '', '', []]
                    rows.append(cur)
            elif k == 0x11 and cur is not None:              # LOCAL: parameter or local of the last routine
                loc, q = location(r, 2)
                ti, q = index(r, q)
                nm = r[q:].decode('latin-1')
                cur[6].append('%s @%s' % (types.c(ti, nm), loc))
            p += n
    return rows


def main():
    exe = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE')
    g = wdbg.Dbg(exe)
    outdir = os.path.join(ROOT, 'work', 'flat')
    os.makedirs(os.path.join(outdir, 'types'), exist_ok=True)
    nr = nv = nt = 0
    with open(os.path.join(outdir, 'locals.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('kind\taddress\tsize\tname\tdeclaration\tregister_parms\tlocals\tmodule\n')
        for m in g.modules:
            if not m['locals'][1] and not m['types'][1]:
                continue
            ty = Types(blocks(g, m['types']))
            nt += len(ty.t) - 1
            stem = re.sub(r'[^A-Za-z0-9_.]', '_', m['name'].replace('\\', '/').rsplit('/', 1)[-1])
            dec = ty.decls()
            if dec:
                open(os.path.join(outdir, 'types', stem + '.h'), 'w', encoding='utf-8', newline='\n').write(
                    '/* types of %s (Watcom debug info) */\n' % m['name'] + '\n'.join(dec) + '\n')
            for row in locals_of(g, m, ty):
                if row[0] == 'rtn':
                    nr += 1
                else:
                    nv += 1
                f.write('%s\t%08x\t%d\t%s\t%s\t%s\t%s\t%s\n' % (row[0], row[1], row[2], row[3], row[4], row[5],
                                                          ' | '.join(row[6]) if isinstance(row[6], list) else row[6],
                                                          m['name']))
    print('routines %d, module variables %d, type records %d -> work/flat/locals.tsv, work/flat/types/' % (nr, nv, nt))


if __name__ == '__main__':
    main()
