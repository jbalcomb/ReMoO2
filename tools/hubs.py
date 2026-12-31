"""Hub ranking of the remaining GAME modules: who calls / reads whom, from the original code (capstone over
work/flat/ORION2_FLAT.bin, routine bounds from wtry.addresses, owners from work/flat/names.tsv).
A module many other routines call (or whose globals they read) settles prototypes, types and argument conventions for
all of them - recover hubs first (hub order before size order).
  python tools/hubs.py [N]          (WITHOUT -I: capstone lives in the user site-packages)
Columns: score, code bytes, routines, callers (distinct routines in other modules calling in), of them in
unrecovered game modules, data readers (distinct routines in other modules touching its globals), callees in other
unrecovered game modules (dependencies still open), module.  score = callers_open + data_open / 2 per KB^0.5."""
import bisect
import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from wtry import addresses, ROOT, B  # noqa: E402
import capstone  # noqa: E402


def main():
    top = int(sys.argv[1]) if len(sys.argv) > 1 else 40
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8')]
    owner = {}                                       # address -> module, every name
    for r in rows:
        owner.setdefault(int(r[0], 16), r[4])
    names = sorted(owner)
    done = set(l.strip().upper() for l in open(os.path.join(ROOT, 'src', 'RECOVERED.txt'))
               if l.strip() and not l.startswith('#'))
    game = lambda m: '\\MOX\\' in m.upper()
    open_ = lambda m: game(m) and m.upper() not in done
    code_names = {int(r[0], 16): (r[1], r[4]) for r in rows if r[2] == 'code'}
    rtn = addresses()
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True

    def own(a):
        i = bisect.bisect_right(names, a) - 1
        return owner[names[i]] if i >= 0 else None

    callers = collections.defaultdict(set)          # module -> calling routines elsewhere
    readers = collections.defaultdict(set)          # module -> routines elsewhere touching its data
    deps = collections.defaultdict(set)             # module -> routines it calls in other open game modules
    nrtn = collections.Counter(); size = collections.Counter()
    for a, (fn, mod) in code_names.items():
        if fn not in rtn or rtn[fn][0] != a or not game(mod):
            continue
        a, n = rtn[fn]
        nrtn[mod] += 1; size[mod] += n
        me = (mod, fn)
        for ins in md.disasm(img[a - B:a - B + n], a):
            tgt = []
            if ins.mnemonic == 'call' and ins.operands and ins.operands[0].type == capstone.x86.X86_OP_IMM:
                t = ins.operands[0].imm
                m = own(t)
                if m and m != mod:
                    callers[m].add(me)
                    if open_(m):
                        deps[mod].add((m, t))
                continue
            for op in ins.operands:
                if op.type == capstone.x86.X86_OP_MEM and op.mem.base == 0 and op.mem.index == 0:
                    tgt.append(op.mem.disp & 0xffffffff)
                elif op.type == capstone.x86.X86_OP_MEM and op.mem.disp > 0x10000:
                    tgt.append(op.mem.disp & 0xffffffff)
                elif op.type == capstone.x86.X86_OP_IMM and op.imm > 0x10000:
                    tgt.append(op.imm & 0xffffffff)
            for t in tgt:
                m = own(t)
                if m and m != mod:
                    readers[m].add(me)
    out = []
    for mod in size:
        if not open_(mod):
            continue
        co = sum(1 for m, f in callers[mod] if open_(m))
        do = sum(1 for m, f in readers[mod] if open_(m))
        score = (co + do / 2.0) / max(1.0, (size[mod] / 1024.0) ** 0.5)
        out.append((score, size[mod], nrtn[mod], len(callers[mod]), co, len(readers[mod]), len(deps[mod]), mod))
    out.sort(reverse=True)
    print('%6s %7s %4s %7s %6s %7s %5s  %s' % ('score', 'code', 'rtns', 'callers', 'open', 'readers', 'deps', 'module'))
    for r in out[:top]:
        print('%6.1f %7d %4d %7d %6d %7d %5d  %s' % r)
    print('by raw open callers:')
    for r in sorted(out, key=lambda r: -r[4])[:15]:
        print('%6.1f %7d %4d %7d %6d %7d %5d  %s' % r)


if __name__ == '__main__':
    main()
