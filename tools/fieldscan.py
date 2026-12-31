"""Struct-field census of the game code: every access to a field of the game's record arrays (player, colony,
planet, star, ship, leaders - their pointer globals and record sizes from ALLOC.C / SAVE_FORMAT.txt), found by a
per-function register tracking over the disassembly:
  idx(S)  = index * sizeof(S)          (imul r, x, S / imul r, S)
  base(S) = the array base             (mov r, [pointer global])
  elem(S) = base + idx (+ a known delta), also kept through 4-byte stack slots [ebp+d]
A memory operand whose base or index register is elem(S), or base(S) + idx(S), is a field access: offset = disp +
delta (mod sizeof(S) when it spills into the next record).
Interprocedural: at every call, Watcom's argument registers (eax, edx, ebx, ecx) holding elem(S) are recorded; a
callee parameter whose call sites all agree is typed S* and the scan repeats (to a fixpoint, analysis/fields/
params.tsv). Still a lower bound (pointers through other memory, unknown-stride loops are missed).
  python tools/fieldscan.py   -> analysis/fields/<struct>.tsv, params.tsv + a coverage summary   (capstone: no -I)"""
import collections
import os

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
B = 0x10000
STRUCTS = {'player': (0x18ff98, 3753), 'colony': (0x18ab18, 361), 'planet': (0x18b0d4, 17),
           'star': (0x18b06c, 113), 'ship': (0x18ff9c, 129), 'leaders': (0x18b0dc, 59)}
SIZE2S = {size: s for s, (g, size) in STRUCTS.items()}
PTR2S = {g: s for s, (g, size) in STRUCTS.items()}
ARGREGS = ('eax', 'edx', 'ebx', 'ecx')


def is_game(mod):
    u = mod.upper()
    return '\\MOX\\' in u and 'WLIBS' not in u


def main():
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    names = sorted((int(l.split('\t')[0], 16), l.split('\t')[1], l.split('\t')[2], l.split('\t')[4])
                   for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8'))
    code = [(a, n, m) for a, n, k, m in names if k == 'code']
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    funcs = []
    for k, (a, fn, mod) in enumerate(code):
        if not is_game(mod):
            continue
        end = code[k + 1][0] if k + 1 < len(code) else a
        if end <= a or end - a > 0x10000:
            continue
        funcs.append((a, fn, list(md.disasm(img[a - B:end - B], a))))
    used = {a: reads_first(md, insns) for a, fn, insns in funcs}    # the register arguments each function takes
    params = {}                                   # function address -> {arg register: struct}
    for rnd in range(8):                          # parameter types from call sites, to a fixpoint
        acc, calls = scan(md, funcs, params)
        new = {}
        for (callee, r), ss in calls.items():
            if len(ss) == 1 and r in used.get(callee, ()):
                new.setdefault(callee, {})[r] = next(iter(ss))
        print('round %d: %d typed parameters' % (rnd, sum(len(v) for v in new.values())))
        if new == params:
            break
        params = new
    report(acc, params, code)


def reads_first(md, insns):
    """Argument registers the function reads before writing them (pushes of the prologue do not count)."""
    out, seen = set(), set()
    for i in insns[:40]:
        if i.mnemonic in ('push', 'pop', 'enter') or i.mnemonic.startswith('call') or i.mnemonic.startswith('j'):
            if i.mnemonic.startswith('call') or i.mnemonic.startswith('j'):
                break
            continue
        rd, wr = i.regs_access()
        for r in rd:
            n = md.reg_name(r)
            if n in ARGREGS and n not in seen:
                out.add(n)
        for r in wr:
            n = md.reg_name(r)
            if n in ARGREGS:
                seen.add(n)
        if i.mnemonic in ('xor', 'sub') and len(i.operands) == 2 and i.operands[0].type == X86_OP_REG and \
                i.operands[1].type == X86_OP_REG and i.operands[0].reg == i.operands[1].reg:
            out.discard(md.reg_name(i.operands[0].reg))     # xor r, r is a write, not a read
    return out


def scan(md, funcs, params):
    acc = collections.defaultdict(lambda: collections.defaultdict(lambda: [0, 0, set(), set(), set()]))
    calls = collections.defaultdict(set)          # (callee, arg register) -> {struct}

    def rn(r):
        return md.reg_name(r) if r else None

    for a, fn, insns in funcs:
        targets = set()
        for i in insns:
            if (i.mnemonic.startswith('j') or i.mnemonic == 'loop') and i.operands and \
                    i.operands[0].type == X86_OP_IMM:
                targets.add(i.operands[0].imm)
        tag = {r: ('elem', st, 0) for r, st in params.get(a, {}).items()}   # reg / stack slot -> (kind, S, delta)
        for i in insns:
            if i.address in targets:
                tag = {r: t for r, t in tag.items() if r.startswith('[')}   # stack slots survive joins (approx.)
            ops = i.operands
            # field accesses first (an instruction may read a field and overwrite its register)
            for o in ops:
                if o.type != X86_OP_MEM:
                    continue
                b, x, disp = rn(o.mem.base), rn(o.mem.index), o.mem.disp
                tb, tx = tag.get(b), tag.get(x)
                hit = None
                for t in (tb, tx):
                    if t and t[0] == 'elem':
                        hit = (t[1], disp + t[2])
                if hit is None and tb and tx and {tb[0], tx[0]} == {'base', 'idx'} and tb[1] == tx[1]:
                    hit = (tb[1], disp + tb[2] + tx[2])
                if hit is None and tb and tb[0] == 'base' and not x:
                    hit = (tb[1], disp + tb[2])
                if hit:
                    s, off = hit
                    off %= STRUCTS[s][1]
                    write = o is ops[0] and i.mnemonic not in ('cmp', 'test', 'push', 'lea')
                    if i.mnemonic != 'lea':                 # lea takes an address, it accesses nothing
                        e = acc[s][off]
                        e[1 if write else 0] += 1
                        e[2].add(o.size)
                        e[3].add(fn)
                        if i.mnemonic in ('movsx', 'movzx'):        # signedness of the field's type
                            e[4].add('s' if i.mnemonic == 'movsx' else 'u')
            m = i.mnemonic
            if m.startswith('call') and ops and ops[0].type == X86_OP_IMM:
                for r in ARGREGS:
                    t = tag.get(r)
                    if t and t[0] == 'elem' and t[2] == 0:
                        calls[(ops[0].imm, r)].add(t[1])
            slot = None
            if ops and ops[0].type == X86_OP_MEM and rn(ops[0].mem.base) == 'ebp' and not ops[0].mem.index:
                slot = '[ebp%+d]' % ops[0].mem.disp
            if slot:
                if m == 'mov' and len(ops) > 1 and ops[1].type == X86_OP_REG and ops[0].size == 4 and \
                        rn(ops[1].reg) in tag:
                    tag[slot] = tag[rn(ops[1].reg)]
                elif m not in ('cmp', 'test', 'push'):
                    tag.pop(slot, None)
                continue
            if not ops or ops[0].type != X86_OP_REG:
                if m.startswith('call'):
                    tag.pop('eax', None)
                continue
            d = rn(ops[0].reg)
            src = ops[1] if len(ops) > 1 else None
            new = None
            if m == 'imul':
                c = ops[-1].imm if ops[-1].type == X86_OP_IMM else None
                if c in SIZE2S:
                    new = ('idx', SIZE2S[c], 0)
            elif m == 'mov' and src is not None:
                if src.type == X86_OP_MEM and not src.mem.base and not src.mem.index and src.mem.disp in PTR2S:
                    new = ('base', PTR2S[src.mem.disp], 0)
                elif src.type == X86_OP_REG and rn(src.reg) in tag:
                    new = tag[rn(src.reg)]
                elif src.type == X86_OP_MEM and rn(src.mem.base) == 'ebp' and not src.mem.index and \
                        src.size == 4 and '[ebp%+d]' % src.mem.disp in tag:
                    new = tag['[ebp%+d]' % src.mem.disp]
            elif m == 'add' and src is not None:
                t0, t1 = tag.get(d), None
                if src.type == X86_OP_REG:
                    t1 = tag.get(rn(src.reg))
                elif src.type == X86_OP_MEM and not src.mem.base and not src.mem.index and src.mem.disp in PTR2S:
                    t1 = ('base', PTR2S[src.mem.disp], 0)
                elif src.type == X86_OP_MEM and rn(src.mem.base) == 'ebp' and not src.mem.index:
                    t1 = tag.get('[ebp%+d]' % src.mem.disp)
                elif src.type == X86_OP_IMM and t0 and t0[0] == 'elem':
                    new = ('elem', t0[1], t0[2] + src.imm)
                if new is None and t0 and t1 and {t0[0], t1[0]} == {'base', 'idx'} and t0[1] == t1[1]:
                    new = ('elem', t0[1], t0[2] + t1[2])
            elif m == 'lea' and src is not None and src.type == X86_OP_MEM:
                b, x, disp = rn(src.mem.base), rn(src.mem.index), src.mem.disp
                tb, tx = tag.get(b), tag.get(x)
                if tb and tx and {tb[0], tx[0]} == {'base', 'idx'} and tb[1] == tx[1] and src.mem.scale == 1:
                    new = ('elem', tb[1], disp)
                elif tb and tb[0] == 'elem' and not x:
                    new = ('elem', tb[1], tb[2] + disp)
            if new:
                tag[d] = new
            elif m not in ('cmp', 'test', 'push'):
                tag.pop(d, None)
    return acc, calls


def report(acc, params, code):
    out = os.path.join(ROOT, 'analysis', 'fields')
    os.makedirs(out, exist_ok=True)
    print('struct    size  offsets used  bytes covered (lower bound)')
    for s, (g, size) in STRUCTS.items():
        rows = sorted(acc[s].items())
        cov = set()
        with open(os.path.join(out, s + '.tsv'), 'w', encoding='utf-8', newline='\n') as f:
            f.write('offset\twidths\tsign\treads\twrites\tfunctions\tfunction names\n')
            for off, (r, w, ws, fns, sg) in rows:
                for wd in ws:
                    cov.update(range(off, min(size, off + wd)))
                f.write('%#x\t%s\t%s\t%d\t%d\t%d\t%s\n' % (off, ','.join(map(str, sorted(ws))), ''.join(sorted(sg)) or '-',
                                                         r, w, len(fns), ' '.join(sorted(fns)[:12])))
        print('%-8s %5d  %12d  %6d / %d (%.0f%%)' % (s, size, len(rows), len(cov), size, 100.0 * len(cov) / size))
    fname = {a: n for a, n, m in code}
    with open(os.path.join(out, 'params.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('function\targ register\tstruct pointer (from call sites)\n')
        for a in sorted(params):
            for r, st in sorted(params[a].items()):
                f.write('%s\t%s\t%s\n' % (fname.get(a, hex(a)), r, st))


if __name__ == '__main__':
    main()
