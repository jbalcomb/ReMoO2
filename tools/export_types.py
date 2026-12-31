"""Debug TYPES + routine signatures -> work/flat/types.json for Ghidra (tools/ghidra/ApplyTypes.java).
Type expressions: {"k":"void"} {"k":"scalar","c":"int|uint|float","size":n} {"k":"ref","name":N} (struct/union/
enum/typedef by name) {"k":"ptr","to":T} {"k":"arr","of":T,"n":n} {"k":"func","ret":T,"params":[T...]}.
Structs / enums / typedefs are named; the first definition of a name wins, later different ones are reported.
Signatures: the routine's return type and parameters (types from its PROCEDURE type record, names = its first
LOCAL records - in -d2 code the parameters are stored to the stack first)."""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wdbg  # noqa: E402
import wlocals  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
index = wlocals.index


class Exporter:
    def __init__(self):
        self.structs, self.enums, self.typedefs = {}, {}, {}
        self.conflicts = []

    def name_of(self, ty, i):
        if i in ty.tags:
            return ty.tags[i][1]
        return ty.names.get(i)

    def expr(self, ty, i, depth=0):
        if i == 0 or i >= len(ty.t) or depth > 30:
            return {'k': 'void'}
        k, rec, sub = ty.t[i]
        if k in (0x50, 0x60):
            nm = self.name_of(ty, i) or 'anon_%s_%d' % (ty.module_stem, i)
            self.define(ty, i, nm)
            return {'k': 'ref', 'name': nm}
        if k == 0x10:
            sb = rec[0]
            cls, size = (sb >> 4) & 7, (sb & 15) + 1
            if cls == 3:
                return {'k': 'void'}
            return {'k': 'scalar', 'c': {0: 'int', 1: 'uint', 2: 'float'}.get(cls, 'int'), 'size': size}
        if k == 0x12:
            scope, q = index(rec, 0)
            ti, q = index(rec, q)
            nm = rec[q:].decode('latin-1')
            target = self.expr(ty, ti, depth + 1)
            if scope or target.get('k') == 'ref':
                return target
            if target.get('k') != 'scalar' and nm not in self.typedefs:
                self.typedefs[nm] = target
            return {'k': 'ref', 'name': nm} if target.get('k') != 'scalar' else target
        if 0x20 <= k <= 0x22:
            hb = rec[0] if k == 0x20 else struct.unpack_from('<H' if k == 0x21 else '<I', rec, 0)[0]
            base, _ = index(rec, {0x20: 1, 0x21: 2, 0x22: 4}[k])
            return {'k': 'arr', 'of': self.expr(ty, base, depth + 1), 'n': hb + 1}
        if 0x30 <= k <= 0x32:
            base, _ = index(rec, 2 * {0x30: 1, 0x31: 2, 0x32: 4}[k])
            return self.expr(ty, base, depth + 1)
        if 0x40 <= k <= 0x49:
            base, _ = index(rec, 0)
            return {'k': 'ptr', 'to': self.expr(ty, base, depth + 1)}
        if 0x70 <= k <= 0x73:
            ret, ps = self.proc(ty, i, depth)
            return {'k': 'func', 'ret': ret, 'params': ps}
        if 0x80 <= k <= 0x82:
            n = rec[0] if k == 0x80 else struct.unpack_from('<H' if k == 0x81 else '<I', rec, 0)[0]
            return {'k': 'arr', 'of': {'k': 'scalar', 'c': 'uint', 'size': 1}, 'n': n}
        return {'k': 'void'}

    def proc(self, ty, i, depth=0):
        k, rec, sub = ty.t[i]
        ret, q = index(rec, 0)
        n = rec[q]; q += 1
        ps = []
        while q < len(rec) and len(ps) < n:
            pt, q = index(rec, q)
            ps.append(self.expr(ty, pt, depth + 1))
        for kk, r2 in sub:
            q = 0
            while q < len(r2):
                pt, q = index(r2, q)
                ps.append(self.expr(ty, pt, depth + 1))
        return self.expr(ty, ret, depth + 1), ps

    def define(self, ty, i, nm):
        k, rec, sub = ty.t[i]
        table = self.structs if k == 0x60 else self.enums
        if nm in table:
            return
        if k == 0x60:
            size = struct.unpack_from('<I', rec, 2)[0] if len(rec) >= 6 else None
            table[nm] = None                                  # placeholder (recursive structs)
            fields = []
            for fk, fr in reversed(sub):
                if fk in (0x61, 0x62, 0x63):
                    sz = {0x61: 1, 0x62: 2, 0x63: 4}[fk]
                    ti, q = index(fr, sz)
                    fields.append({'off': int.from_bytes(fr[:sz], 'little'), 'name': fr[q:].decode('latin-1'),
                                   'type': self.expr(ty, ti)})
                elif fk in (0x64, 0x65, 0x66):
                    sz = {0x64: 1, 0x65: 2, 0x66: 4}[fk]
                    ti, q = index(fr, sz + 2)
                    fields.append({'off': int.from_bytes(fr[:sz], 'little'), 'name': fr[q:].decode('latin-1'),
                                   'type': self.expr(ty, ti), 'bit': fr[sz], 'bits': fr[sz + 1]})
            union = len(fields) > 1 and len({f['off'] for f in fields}) == 1
            table[nm] = {'size': size, 'union': union, 'fields': fields, 'module': ty.module_name}
        else:
            vals = []
            for ck, cr in sub:
                sz = {0x51: 1, 0x52: 2, 0x53: 4}[ck]
                vals.append([cr[sz:].decode('latin-1'), int.from_bytes(cr[:sz], 'little', signed=True)])
            table[nm] = {'size': ((rec[2] & 15) + 1) if len(rec) > 2 else 4, 'values': vals, 'module': ty.module_name}


def main():
    exe = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE')
    g = wdbg.Dbg(exe)
    ex = Exporter()
    sigs = []
    for m in g.modules:
        if not m['types'][1]:
            continue
        ty = wlocals.Types(wlocals.blocks(g, m['types']))
        ty.module_name = m['name']
        ty.module_stem = os.path.splitext(m['name'].replace('\\', '/').rsplit('/', 1)[-1])[0]
        for i in range(1, len(ty.t)):                      # every named struct / enum / typedef
            if ty.t[i][0] in (0x50, 0x60, 0x12):
                ex.expr(ty, i)
        base = 0
        last = None
        for b in wlocals.blocks(g, m['locals']):
            p = 0
            while p < len(b) and b[p]:
                n, k = b[p], b[p + 1]
                r = b[p:p + n]
                if k == 0x32:
                    off, seg = struct.unpack_from('<IH', r, 2)
                    base = wlocals.BASE.get(seg, 0) + off
                elif k in (0x24, 0x25):
                    start, size = struct.unpack_from('<II', r, 2)
                    ti, q = index(r, 18)
                    _, q = wlocals.location(r, q)
                    nparm = r[q]; q += 1
                    for _ in range(nparm):
                        _, q = wlocals.location(r, q)
                    nm = r[q:].decode('latin-1')
                    ret, ps = ex.proc(ty, ti) if ty.t[ti][0] in (0x70, 0x71, 0x72, 0x73) else ({'k': 'void'}, [])
                    last = {'addr': base + start, 'name': nm, 'ret': ret, 'params': [{'type': t} for t in ps],
                            'names': [], 'locals': []}
                    sigs.append(last)
                elif k == 0x11 and last is not None:
                    loc, q = wlocals.location(r, 2)
                    ti, q = index(r, q)
                    lname = r[q:].decode('latin-1')
                    last['names'].append(lname)
                    if loc.startswith('[ebp'):                 # stack slot: EBP-relative offset
                        last['locals'].append({'name': lname, 'ebp': int(loc[4:-1]), 'type': ex.expr(ty, ti)})
                p += n
    for s in sigs:                                         # parameter names = the first locals
        for j, prm in enumerate(s['params']):
            prm['name'] = s['names'][j] if j < len(s['names']) else 'param_%d' % (j + 1)
        del s['names']
    out = os.path.join(ROOT, 'work', 'flat', 'types.json')
    json.dump({'structs': ex.structs, 'enums': ex.enums, 'typedefs': ex.typedefs, 'signatures': sigs},
              open(out, 'w', encoding='utf-8'), indent=0)
    print('structs %d, enums %d, typedefs %d, signatures %d -> %s' % (len(ex.structs), len(ex.enums),
                                                                       len(ex.typedefs), len(sigs), out))


if __name__ == '__main__':
    main()
