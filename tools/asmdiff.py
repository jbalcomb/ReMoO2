"""Instruction-level diff of one function: our compiled object (work/try/<stem>.obj, left by tools/wtry.py) against
the game's bytes, both disassembled with capstone, operands with absolute addresses / relocations blanked, and
aligned with difflib - for functions whose sizes differ, where the byte diff of wtry -v is useless.
  python tools/asmdiff.py FILE.c FUNCTION [-count]   (-count: just the number of differing instructions)
  ASMDIFF_MASK=1: fixup fields read as ADDR on our side too (see masked(); off by default while older jobs run)
  ASMDIFF_NOSLOT=1 (--all only): [ebp +- n] offsets read as one slot S (slot numbering ignored)
  ASMDIFF_WIDTH=1 (--all only): aligned instruction pairs that differ only in operand width (wrong-size variable)
  ASMDIFF_SIGN=1 (--all only): aligned instruction pairs that differ only in signedness (char / short signedness)
  ASMDIFF_IMMS=1 (--all only): per routine, constants / field offsets only one side uses (not ebp slots / targets)
  ASMDIFF_SIDES=1 (--all only): also print the instruction counts of ours and the game
  ASMDIFF_TRIM=1: cut both sides after the routine's real end (trailing jump-table data; see trim())
  (run WITHOUT -I: capstone lives in the user site-packages)"""
import difflib
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf32  # noqa: E402
from wtry import addresses, ROOT, B  # noqa: E402
import capstone  # noqa: E402


def trim(insns, size, extra=None):
    """ASMDIFF_TRIM=1: drop what follows the routine's real end - the first ret / jmp at or after the furthest jump
    target inside the routine. A switch's jump table is emitted after the PREVIOUS routine, so its bytes otherwise
    decode as instructions here and change with layout (OFFICER Best_Diplomat_Skill_Bonus 29 -> 31 on a reorder;
    byte-SAME EVENTS Event_Fade_In counted 81)."""
    if extra is None and any(i.mnemonic == 'jmp' and 'ptr cs:[' in i.op_str for i in insns):
        return insns                         # a jump table reaches blocks no direct jump names: cannot tell the end
    far = max([t for t in (extra or []) if t < size] or [0])
    for k, ins in enumerate(insns):          # walk forward: data after the end must not extend it
        if ins.mnemonic.startswith('j') and re.fullmatch(r'0x[0-9a-f]+', ins.op_str):
            t = int(ins.op_str, 16)
            if t < size:
                far = max(far, t)
        if ins.address >= far and (ins.mnemonic == 'ret' or ins.mnemonic == 'jmp'):
            return insns[:k + 1]
    return insns


def table_targets(code, base, read, rel):
    """routine-relative targets of the routine's jump tables: 'cmp r, N / ja / jmp dword ptr cs:[r*4 + T]' -> the
    N + 1 dwords at T (read(T, n) -> list of values; rel(v) -> offset in the routine). None when a table is not
    understood."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    ins = list(md.disasm(code, base))
    out = []
    for k, x in enumerate(ins):
        if x.mnemonic != 'jmp' or 'ptr cs:[' not in x.op_str:      # Watcom's table jumps carry cs:
            continue
        m = re.search(r'\[(\w+(?:\*4)?) \+ (0x[0-9a-f]+)\]', x.op_str)      # 'shl edx, 2 / jmp cs:[edx + T]' too
        cmp = next((y for y in reversed(ins[max(0, k - 6):k]) if y.mnemonic == 'cmp'), None)
        n = re.search(r', (0x[0-9a-f]+|\d+)$', cmp.op_str) if cmp else None
        if not m:
            return None
        cnt = int(n.group(1), 0) + 1 if n else 513
        if cnt > 512:                        # bounds check too far back, or 'repne scas' over the case values: the
            vals = []                        # table runs as long as its entries point into the routine
            while len(vals) < 512:
                v = read(int(m.group(2), 16) + 4 * len(vals), 1)
                if not v or not 0 <= rel(v[0]) < len(code):
                    break
                vals += v
            vals = vals or None
        else:
            vals = read(int(m.group(2), 16), cnt)
        if vals is None:
            return None
        out += [rel(v) for v in vals]
    return out


def norm(code, base, extra=None):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = []
    insns = list(md.disasm(code, base))
    if os.environ.get('ASMDIFF_TRIM'):
        insns = trim(insns, base + len(code), extra)
    for ins in insns:
        ops = re.sub(r'0x[0-9a-f]{5,}', 'ADDR', ins.op_str)
        ops = re.sub(r'\[(?:0|0x[0-9a-f]{1,4})\]', '[ADDR]', ops)   # our unrelocated absolute operands
        out.append('%s %s' % (ins.mnemonic, ops))
    return out


def masked(mod, seg):
    """ASMDIFF_MASK=1: the code bytes with every fixup field (4 masked bytes) set to 0x12345678, so a relocated
    operand reads ADDR like the game's: unrelocated, '[ecx*2 + 0]' prints '[ecx*2]' and 'mov eax, 0x40' (a data
    offset) a constant - RACESEL Race_Selection_Screen 2026-11-29 counted ~20 such lines as differing."""
    code = bytearray(mod.data[seg])
    if not os.environ.get('ASMDIFF_MASK'):
        return bytes(code)
    m, k = mod.mask[seg], 0
    while k < len(code):
        if m[k]:
            e = k
            while e < len(code) and m[e]:
                e += 1
            if (e - k) % 4 == 0:             # one or more adjacent 4-byte fields: 'mov dword ptr [disp32], imm32'
                for j in range(k, e, 4):        # has two back to back (MULTPLAY mp_screen = &g_mp_screen, 2026-12-03)
                    code[j:j + 4] = b'\x78\x56\x34\x12'
            k = e
        else:
            k += 1
    return bytes(code)


def extras(mod, cs, off, end, img, a, size):
    """jump-table targets for our slice (raw segment bytes: table offset and entries are segment offsets before
    relocation) and for the game's (absolute addresses in the image)"""
    import struct
    raw = bytes(mod.data[cs])
    rd_o = lambda t, n: list(struct.unpack('<%dI' % n, raw[t:t + 4 * n])) if t + 4 * n <= len(raw) else None
    rd_g = lambda t, n: list(struct.unpack('<%dI' % n, img[t - B:t - B + 4 * n])) if t >= B else None
    eo = table_targets(raw[off:end], 0, rd_o, lambda v: v - off)
    eg = table_targets(img[a - B:a - B + size], 0, rd_g, lambda v: v - a)
    return eo, eg


def count_all(src):
    """FILE.c --all: 'name count' for every routine of the object that the game has (count = differing
    instructions, difflib-aligned, jump / call targets left out) - one process for a whole module."""
    stem = os.path.splitext(os.path.basename(src))[0]
    obj = os.path.join(os.environ.get('WTRY_OBJDIR') or os.path.join(ROOT, 'work', 'try'), stem + '.obj')
    mod = next(omf32.modules(open(obj, 'rb').read()))
    cs = mod.code_segs()
    pubs = sorted((o, n) for n, s, o in mod.publics if s in cs)
    code = masked(mod, cs[0])
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    where = addresses(os.path.basename(src))
    strip = lambda l: [re.sub(r'^(j\w+|call) .*', r'\1', x) for x in l]
    if os.environ.get('ASMDIFF_NOSLOT'):   # stack-slot numbering ignored: what is left once slots are matched
        strip0 = strip
        strip = lambda l: [re.sub(r'ebp ([-+]) (0x[0-9a-f]+|\d+)', r'ebp \1 S', x) for x in strip0(l)]
    for k, (off, name) in enumerate(pubs):
        fn = name.rstrip('_')
        if fn not in where:
            continue
        end = pubs[k + 1][0] if k + 1 < len(pubs) else len(code)
        a, size = where[fn]
        eo, eg = extras(mod, cs[0], off, end, img, a, size) if os.environ.get('ASMDIFF_TRIM') else (None, None)
        ours, game = norm(code[off:end], 0, eo), norm(img[a - B:a - B + size], 0, eg)
        ops = difflib.SequenceMatcher(None, strip(ours), strip(game), autojunk=False).get_opcodes()
        if os.environ.get('ASMDIFF_WIDTH'):   # aligned pairs that differ only in operand width (al/ax/eax, byte/word)
            R = {}
            for fam in (('al', 'ax', 'eax'), ('bl', 'bx', 'ebx'), ('cl', 'cx', 'ecx'), ('dl', 'dx', 'edx'),
                        ('si', 'esi'), ('di', 'edi')):
                for r in fam:
                    R[r] = fam[-1]

            def wnorm(x):
                x = re.sub(r'\b(byte|word|dword) ptr ', 'ptr ', x)
                x = re.sub(r'ebp ([-+]) (0x[0-9a-f]+|\d+)', 'ebp S', x)
                x = re.sub(r'^(movsx|movzx|mov) ', 'MOV ', x)
                return re.sub(r'\b(al|ax|eax|bl|bx|ebx|cl|cx|ecx|dl|dx|edx|si|esi|di|edi)\b', lambda m: R[m.group(1)], x)
            hits = []
            for tag, i1, i2, j1, j2 in ops:
                if tag != 'replace':
                    continue
                for a, b in zip(ours[i1:i2], game[j1:j2]):
                    sn = lambda x: re.sub(r'ebp ([-+]) (0x[0-9a-f]+|\d+)', 'ebp S', x)
                    if sn(a) != sn(b) and wnorm(a) == wnorm(b) and not a.startswith('j'):
                        hits.append('%s/%s' % (a, b))
            if hits:
                print(fn, len(hits), ' | '.join(hits[:4]))
            continue
        if os.environ.get('ASMDIFF_SIGN'):   # aligned pairs that differ only in signedness (movsx/movzx, jl/jb, ...)
            SW = {'movsx': 'movzx', 'movzx': 'movsx', 'jl': 'jb', 'jb': 'jl', 'jg': 'ja', 'ja': 'jg', 'jle': 'jbe',
                  'jbe': 'jle', 'jge': 'jae', 'jae': 'jge', 'setl': 'setb', 'setb': 'setl', 'setg': 'seta',
                  'seta': 'setg', 'setle': 'setbe', 'setbe': 'setle', 'setge': 'setae', 'setae': 'setge',
                  'sar': 'shr', 'shr': 'sar', 'idiv': 'div', 'div': 'idiv', 'imul': 'mul', 'mul': 'imul', 'cwde': 'movzx'}
            hits = []
            for tag, i1, i2, j1, j2 in ops:
                if tag != 'replace':
                    continue
                for a, b in zip(ours[i1:i2], game[j1:j2]):
                    ma, mb = a.split(' ', 1)[0], b.split(' ', 1)[0]
                    if SW.get(ma) == mb and re.sub(r'^\w+', '', a) == re.sub(r'^\w+', '', b) or (ma, mb) in (
                            ('jb', 'jl'), ('jl', 'jb'), ('ja', 'jg'), ('jg', 'ja'), ('jae', 'jge'), ('jge', 'jae'),
                            ('jbe', 'jle'), ('jle', 'jbe')):
                        hits.append('%s/%s' % (a, b))
            if hits:
                print(fn, len(hits), ' | '.join(hits[:4]))
            continue
        if os.environ.get('ASMDIFF_IMMS'):   # constants / field offsets the game uses that ours never does (and back)
            def imms(lines):
                out = set()
                for x in lines:
                    if re.match(r'(j\w+|call|enter) ', x):
                        continue
                    x = re.sub(r'\[[^\]]*\b[eb]?[bs]p\b[^\]]*\]', '', x)   # any stack operand
                    for v in re.findall(r'(?<![\w*])(-?0x[0-9a-f]+|-?\d+)(?![\w*])', x.split(' ', 1)[1] if ' ' in x else ''):
                        n = int(v, 0)
                        if abs(n) > 2:
                            out.add(n)
                return out
            go, oo = imms(game) - imms(ours), imms(ours) - imms(game)
            if go or oo:
                print(fn, 'game-only', ','.join(hex(v) for v in sorted(go)) or '-', 'ours-only', ','.join(hex(v) for v in sorted(oo)) or '-')
            continue
        if os.environ.get('ASMDIFF_SIDES'):   # also: instruction counts ours / game (a large game surplus = missing code)
            print(fn, sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in ops if tag != 'equal'), len(ours), len(game))
            continue
        print(fn, sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in ops if tag != 'equal'))


def main():
    if len(sys.argv) > 2 and sys.argv[2] == '--all':
        return count_all(sys.argv[1])
    src, fn = sys.argv[1], sys.argv[2]
    stem = os.path.splitext(os.path.basename(src))[0]
    obj = os.path.join(os.environ.get('WTRY_OBJDIR') or os.path.join(ROOT, 'work', 'try'), stem + '.obj')
    mod = next(omf32.modules(open(obj, 'rb').read()))
    cs = mod.code_segs()
    pubs = sorted((o, n) for n, s, o in mod.publics if s in cs)
    code = masked(mod, cs[0])
    k = next(i for i, (o, n) in enumerate(pubs) if n.rstrip('_') == fn)
    off = pubs[k][0]
    end = pubs[k + 1][0] if k + 1 < len(pubs) else len(code)
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    a, size = addresses(os.path.basename(src))[fn]
    eo, eg = extras(mod, cs[0], off, end, img, a, size) if os.environ.get('ASMDIFF_TRIM') else (None, None)
    ours = norm(code[off:end], 0, eo)
    game = norm(img[a - B:a - B + size], 0, eg)
    if len(sys.argv) > 4:   # python tools/asmdiff.py FILE.c FUNCTION FIRST LAST: both listings side by side
        for k in range(int(sys.argv[3]), min(int(sys.argv[4]), max(len(ours), len(game)))):
            o, g = (ours[k] if k < len(ours) else ''), (game[k] if k < len(game) else '')
            if os.environ.get('ASMDIFF_TAB'):   # machine-readable: k<TAB>mark<TAB>ours<TAB>game
                print('%d\t%s\t%s\t%s' % (k, ' ' if o == g else '*', o, g))
            else:
                print('%4d %s %-40s %s' % (k, ' ' if o == g else '*', o, g))
        return
    # relative jumps differ once sizes differ: compare without their targets
    strip = lambda l: [re.sub(r'^(j\w+|call) .*', r'\1', x) for x in l]
    ops = difflib.SequenceMatcher(None, strip(ours), strip(game), autojunk=False).get_opcodes()
    if len(sys.argv) > 3 and sys.argv[3] == '-count':   # FILE.c FUNCTION -count: differing instructions, aligned
        print(sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in ops if tag != 'equal'))
        return
    for tag, i1, i2, j1, j2 in ops:
        if tag == 'equal':
            continue
        print('--- %s ours[%d:%d] game[%d:%d]' % (tag, i1, i2, j1, j2))
        for x in ours[max(0, i1 - 3):i2]:
            print('  ours  ', x)
        for x in game[max(0, j1 - 3):j2]:
            print('  game  ', x)


if __name__ == '__main__':
    main()
