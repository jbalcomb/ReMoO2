"""Return types of functions without debug types: the decompiler's "return CONCAT31(...)" (a byte in AL) and
"return CONCAT22(...)" (a short in AX) candidates, checked against every call site: the first instruction after
the call that reads the result should use AL (byte) / AX (short); callers reading all of EAX are listed as
findings (probably calls without a prototype - int assumed).
  python tools/infer_returns.py  -> work/flat/returns.tsv (address, name, type, call sites, agreeing, verdict)"""
import collections
import os
import re
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
B = 0x10000
img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
CODE_END = 0x10000 + 0x158695


def candidates():
    t = open(os.path.join(ROOT, 're', 'current', 'decompiled.c'), encoding='utf-8').read()
    parts = re.split(r'\n// ==== ([0-9a-f]{8}) (\S+)\n', t)
    out = {}
    for k in range(1, len(parts) - 1, 3):
        a, n, body = int(parts[k], 16), parts[k + 1], parts[k + 2]
        if '__watcall' not in body.split('{', 1)[0]:
            continue
        b, s = 'return CONCAT31(' in body, 'return CONCAT22(' in body
        if b or s:
            out[a] = (n, 'short' if s else 'char')
    return out


def call_sites():
    """{target: [address after the call]} for every direct call rel32 in the code object."""
    sites = collections.defaultdict(list)
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.skipdata = True
    for i in md.disasm(img[:CODE_END - B], B):
        if i.mnemonic == 'call' and i.size == 5 and i.bytes[0] == 0xE8:
            sites[i.address + 5 + struct.unpack_from('<i', i.bytes, 1)[0]].append(i.address + 5)
    return sites


def use_after(addr):
    """How the code after a call first uses the result: 'al', 'ax', 'eax', or None (overwritten / unused)."""
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    for n, i in enumerate(md.disasm(img[addr - B:addr - B + 40], addr)):
        if n >= 4:
            return None
        ops = i.op_str
        if i.mnemonic in ('call', 'ret', 'jmp') or i.mnemonic.startswith('j'):
            return None
        if i.mnemonic in ('cwde', 'cwd'):                # implicit operand: reads AX
            return 'ax'
        if i.mnemonic == 'cbw':                          # implicit operand: reads AL
            return 'al'
        regs = re.findall(r'\b(eax|ax|al|ah)\b', ops)
        if not regs:
            continue
        dest = ops.split(',')[0].strip()
        reads = [r for r in regs if not (dest == r and i.mnemonic in ('mov', 'movzx', 'movsx', 'xor', 'lea', 'pop'))]
        if i.mnemonic == 'xor' and ops.count(regs[0]) == 2:
            return None                                  # xor eax, eax: result discarded
        if not reads:
            return None                                  # overwritten before any read
        return 'eax' if 'eax' in reads else 'ax' if 'ax' in reads else 'al'
    return None


def main():
    cand = candidates()
    sites = call_sites()
    out = open(os.path.join(ROOT, 'work', 'flat', 'returns.tsv'), 'w', encoding='utf-8', newline='\n')
    out.write('address\tname\ttype\tcall_sites\tagree\tconflict\tverdict\n')
    tally = collections.Counter()
    for a, (n, ty) in sorted(cand.items()):
        uses = collections.Counter(use_after(s) for s in sites.get(a, []))
        want = 'al' if ty == 'char' else 'ax'
        agree = uses[want] + (uses['al'] if ty == 'short' else 0)
        conflict = uses['eax'] + (uses['ax'] if ty == 'char' else 0)
        # the function body decides its return type; a caller that reads all of EAX is a finding (a call made
        # without a prototype, int assumed) for the bug review, not a reason to widen the type
        verdict = 'apply' if conflict == 0 else 'apply; caller reads EAX'
        tally[verdict] += 1
        out.write('%08x\t%s\t%s\t%d\t%d\t%d\t%s\n' % (a, n, ty, len(sites.get(a, [])), agree, conflict, verdict))
    print('candidates %d: %s -> work/flat/returns.tsv' % (len(cand), dict(tally)))


if __name__ == '__main__':
    main()
