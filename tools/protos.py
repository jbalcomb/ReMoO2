"""Prototype oracle: every routine's parameter count, parameter widths and return width inferred from the original
code - the callee's own body (prologue pushes, `ret N`, the first real use of each parameter register) and ALL of its
call sites (how each argument register is loaded, how the result is read). Game modules have no debug types, and
most first-compile misses of a game module are wrong prototypes of its callees (PLAYBOOK).
  python tools/protos.py                   -> work/protos.tsv (all watcall routines) + summary
  python tools/protos.py NAME [NAME ...]   -> suggested prototypes + the evidence
  python tools/protos.py -callees "D:\\MOX\\OTHERS\\X.C"   -> prototypes of everything module X calls (paste list)
(WITHOUT -I: capstone lives in the user site-packages.)

Watcom register convention (game modules, -3r): parameters in eax, edx, ebx, ecx, the rest on the stack, popped by
the callee (`ret N`). A routine saves every register it changes except eax and its parameters, so a pushed edx /
ebx / ecx in the prologue caps the parameter count. Evidence, following register copies (mov esi, eax) and dword
spills to the frame (mov [ebp - 8], edx; a short is spilled as a dword too):
  callee  - first real use: 8-bit -> char, 16-bit or movsx / movzx from 16 bits -> short, memory base -> pointer,
            other 32-bit use -> int (or pointer);
  caller  - the load of the argument register: movsx / movzx from 8 / 16 bits -> char / short (an int parameter
            given a short argument is extended too), a plain 32-bit load -> int / pointer (a short parameter would
            have been re-extended), lea -> pointer, constant -> nothing;
  return  - first real use of eax after the call: al -> char, ax / cwde -> short, eax -> int (or a caller without a
            prototype), overwritten first -> void (likely).
movzx = unsigned (Watcom's plain char is unsigned)."""
import bisect
import re
import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from wtry import ROOT, B  # noqa: E402
import capstone  # noqa: E402
from capstone import x86  # noqa: E402

REGS = ['eax', 'edx', 'ebx', 'ecx']
PARTS = {'eax': ('eax', 'ax', 'al', 'ah'), 'edx': ('edx', 'dx', 'dl', 'dh'),
         'ebx': ('ebx', 'bx', 'bl', 'bh'), 'ecx': ('ecx', 'cx', 'cl', 'ch'),
         'esi': ('esi', 'si'), 'edi': ('edi', 'di')}
WIDTH = {}
for _r, _ps in PARTS.items():
    for _p, _w in zip(_ps, (32, 16, 8, 8)):
        WIDTH[_p] = (_r, _w)
TERMINATORS = ('jmp', 'ret', 'call', 'retf', 'iret')
STACK_CHECK = '0x13f1e0'                             # __CHK (stk386)

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def load_routines():
    """[(address, end, name, module, linker symbol)] for every code name, end capped at the next code name and the
    module's end."""
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8')]
    code = sorted((int(r[0], 16), r[1], r[4], r[5]) for r in rows if r[2] == 'code')
    mods = sorted((int(l.split('\t')[0], 16), int(l.split('\t')[0], 16) + int(l.split('\t')[1])) for l in
                  open(os.path.join(ROOT, 'work', 'flat', 'modules.tsv'), encoding='utf-8'))
    starts = [s for s, e in mods]
    out = []
    for k, (a, n, m, sym) in enumerate(code):
        end = code[k + 1][0] if k + 1 < len(code) else a
        i = bisect.bisect_right(starts, a) - 1
        if i >= 0:
            end = min(end, mods[i][1])
        if end > a:
            out.append((a, end, n, m, sym))
    return out


def reg_uses(ins):
    """(read, written) register names of an instruction."""
    try:
        r, w = ins.regs_access()
    except capstone.CsError:
        return set(), set()
    return set(ins.reg_name(x) for x in r), set(ins.reg_name(x) for x in w)


def operands(ins):
    return [o.strip() for o in ins.op_str.split(',')] if ins.op_str else []


def mem_regs(ins):
    bases, idx = set(), set()
    for op in ins.operands:
        if op.type == x86.X86_OP_MEM:
            if op.mem.base:
                bases.add(ins.reg_name(op.mem.base))
            if op.mem.index:
                idx.add(ins.reg_name(op.mem.index))
    return bases, idx


def width_class(w, unsigned=False):
    return ('u' if unsigned else '') + {8: 'char', 16: 'short', 32: 'int'}[w]


def use_class(ins, alias, slots):
    """How an instruction uses a tracked value (alias: 32-bit register names, slots: '[ebp - N]' operands holding a
    dword copy). A class, 'copy:<reg or slot>', or None (no use)."""
    m = ins.mnemonic
    ops = operands(ins)
    if m in ('xor', 'sub', 'sbb') and len(ops) == 2 and ops[0] == ops[1]:
        return None                                  # zeroing idiom: a write, not a read
    bases, idx = mem_regs(ins)
    rd, wr = reg_uses(ins)
    for o in ops:                                    # a read of a spill slot
        for sl in slots:
            if o.endswith(sl):
                if m in ('movsx', 'movzx') and o == ops[-1]:
                    return width_class(8 if o.startswith('byte') else 16, m == 'movzx')
                if o.startswith('byte'):
                    return 'char'
                if o.startswith('word'):
                    return 'short'
                if m == 'mov' and o == ops[-1]:
                    return 'copy:' + ops[0]
                if m == 'mov' and o == ops[0]:
                    return None                      # overwritten (handled by the caller as a kill)
                return 'int'
    if bases & alias:
        disp = max((op.mem.disp for op in ins.operands if op.type == x86.X86_OP_MEM), default=0)
        if m == 'lea' or disp >= 0x10000:
            return 'int'                             # address arithmetic / table[index]: an index, not a pointer
        return 'ptr'
    if m == 'cwde' and 'eax' in alias:
        return 'short'
    if m == 'cbw' and 'eax' in alias:
        return 'char'
    used = [p for r in alias for p in PARTS.get(r, (r,)) if p in rd]
    if not used and not (idx & alias):
        return None
    if idx & alias:
        return 'int'
    if m in ('movsx', 'movzx') and len(ops) == 2:
        w = WIDTH[ops[1]][1] if ops[1] in WIDTH else (8 if ops[1].startswith('byte') else 16)
        return width_class(w, m == 'movzx')
    if m == 'mov' and len(ops) == 2 and ops[1] in alias:
        if ops[0] in WIDTH and WIDTH[ops[0]][1] == 32:
            return 'copy:' + ops[0]
        if ops[0].startswith('dword ptr [ebp'):
            return 'copy:' + ops[0][len('dword ptr '):]
        return 'int'
    if m == 'push':
        return None
    if m in ('xchg',):
        return None
    w = min(WIDTH[p][1] if p in WIDTH else 32 for p in used)
    return width_class(w)


def decide(found):
    """One class from all uses [(class, strong)]: pointer > explicit 8 / 16-bit extension > any 32-bit use > plain
    16 / 8-bit uses (an int parameter stored into a short variable looks 16-bit)."""
    if found and all(c == 'pass' for c, s in found):
        return 'pass'
    found = [(c, s) for c, s in found if c != 'pass']
    cs = [c for c, s in found]
    if not cs:
        return None
    for c, s in found:
        if s and c in ('char', 'uchar'):
            return c
    for c, s in found:
        if s and c in ('short', 'ushort'):
            return c
    if 'ptr' in cs:
        return 'ptr'
    if 'int' in cs:
        return 'int'
    for want in (('short', 'ushort'), ('char', 'uchar')):
        for c in cs:
            if c in want:
                return c
    return cs[0]


def first_use(ins_list, k, reg, limit=80, slot=None, every=False):
    """Class of the first real use of the value in `reg` from instruction k on, following copies to registers and
    ebp slots (linear, through branches; 'dead' when every copy is overwritten before a use). every=True: all uses
    until the value dies, decided by decide()."""
    alias, slots = {reg}, set([slot] if slot else [])
    found = []
    for ins in ins_list[k:k + limit]:
        c = use_class(ins, alias, slots)
        rd, wr = reg_uses(ins)
        if c and c.startswith('copy:'):
            d = c[5:]
            if d.startswith('['):
                slots.add(d)
            else:
                alias.add(WIDTH[d][0])
            continue
        if c and not every:
            return c
        if c:
            found.append((c, ins.mnemonic in ('movsx', 'movzx', 'cwde', 'cbw')))
            if c == 'ptr':
                return 'ptr'
            ops = operands(ins)
            for r in list(alias):
                if ops and ops[0] in PARTS.get(r, (r,)) and ins.mnemonic not in ('cmp', 'test', 'push'):
                    alias.discard(r)
            if not alias and not slots:
                break
            continue
        if ins.mnemonic == 'call' and ins.op_str == STACK_CHECK:
            continue                                 # __CHK (unoptimized engine code): saves every register
        if (ins.mnemonic == 'call' or (ins.mnemonic == 'jmp' and ins.op_str.startswith('0x'))) and \
                alias & set(REGS) and not ins.op_str.startswith('dword'):
            external = ins.mnemonic == 'call' or \
                not (ins_list[0].address <= int(ins.op_str, 16) <= ins_list[-1].address)
            if every and external:
                found.append(('pass', False))        # handed on to another routine (or kept across the call)
                alias -= {'eax'}
            elif slots:
                alias -= set(REGS)                   # spilled: the frame copy is the parameter from here on
            elif external:
                return 'pass'
        for r in list(alias):
            if any(p in wr for p in PARTS.get(r, (r,))):
                alias.discard(r)
        ops = operands(ins)
        if ins.mnemonic == 'mov' and ops and any(ops[0].endswith(sl) for sl in slots):
            slots = set(sl for sl in slots if not ops[0].endswith(sl))
        if ins.mnemonic == 'call':
            alias -= {'eax'}
        if not alias and not slots:
            return decide(found) or 'dead'
        if ins.mnemonic == 'ret' and not every:
            break
    return decide(found) or '-'


def classify_load(ins, reg):
    """How the argument register `reg` got its value, from the instruction that last wrote it."""
    m = ins.mnemonic
    ops = operands(ins)
    if m == 'cwde' and reg == 'eax':
        return 'short'
    if m == 'cbw':
        return 'char'
    if not ops or ops[0] != reg:
        if ops and ops[0] in PARTS[reg][1:]:
            return 'partial%d' % WIDTH[ops[0]][1]
        return '?'
    if m in ('movsx', 'movzx') and len(ops) == 2:
        w = WIDTH[ops[1]][1] if ops[1] in WIDTH else (8 if ops[1].startswith('byte') else 16)
        return width_class(w, m == 'movzx')
    if m == 'lea':
        return 'ptr'
    if m == 'xor' and len(ops) == 2 and ops[1] == reg:
        return 'const'
    if m == 'mov' and len(ops) == 2:
        if ops[1].startswith('0x') or ops[1].lstrip('-').isdigit():
            return 'const'
        if ops[1] in WIDTH:
            return 'copy:' + ops[1]
        return 'int'
    return 'int'                                   # 32-bit arithmetic


def arg_load(ins, k, reg, depth=0):
    """Class of the argument in `reg` at the call ins[k], looking back in the basic block (following one copy)."""
    for j in range(k - 1, max(-1, k - 40), -1):
        p = ins[j]
        if p.mnemonic in TERMINATORS or p.mnemonic.startswith('j'):
            return '-'
        if any(x in reg_uses(p)[1] for x in PARTS[reg]):
            c = classify_load(p, reg)
            if c.startswith('copy:'):
                src = WIDTH[c[5:]][0]
                return arg_load(ins, j, src, depth + 1) if depth < 2 else 'copy'
            return c
    return '-'


def disasm(img, a, end):
    return list(md.disasm(img[a - B:end - B], a))


def callee_side(ins_list):
    """Prologue pushes, ret N and the first use of each possible parameter register."""
    pushed = set()
    k = 0
    if len(ins_list) > 1 and ins_list[0].mnemonic == 'push' and ins_list[1].op_str == STACK_CHECK:
        k = 2                                        # push frame size; call __CHK (unoptimized engine code)
    while k < len(ins_list) and ins_list[k].mnemonic == 'push' and ins_list[k].op_str in ('ebx', 'ecx', 'edx', 'esi',
                                                                                           'edi', 'ebp'):
        pushed.add(ins_list[k].op_str)
        k += 1
    maxreg = 4
    for i, r in enumerate(REGS[1:], 1):
        if r in pushed:
            maxreg = min(maxreg, i)
    retn = None
    for ins in ins_list:
        if ins.mnemonic == 'ret':
            retn = int(ins.op_str, 16) if ins.op_str else 0
            break
    spill = {}                                       # `enter N, 0` then push eax / edx ...: parameters spilled
    if k < len(ins_list) and ins_list[k].mnemonic == 'enter':
        depth = int(operands(ins_list[k])[0], 16)
        k += 1
        while k < len(ins_list) and ins_list[k].mnemonic == 'push' and ins_list[k].op_str in REGS:
            depth += 4
            spill[ins_list[k].op_str] = '[ebp - %#x]' % depth
            k += 1
    first = {}
    for i, r in enumerate(REGS[:maxreg]):
        first[r] = first_use(ins_list, k, r, limit=400, slot=spill.get(r), every=True)
    return maxreg, retn, first


def callee_return(ins_list):
    """Width the routine writes into eax before its returns ('ret', or a jmp into its own pop / leave / ret
    epilogue): 8 -> char, 16 -> short, 32 -> int, None = no write (void) or only zeroing / calls."""
    at = {ins.address: i for i, ins in enumerate(ins_list)}
    exits = []
    for i, ins in enumerate(ins_list):
        if ins.mnemonic == 'ret':
            exits.append(i)
        elif ins.mnemonic == 'jmp' and ins.op_str.startswith('0x') and int(ins.op_str, 16) in at:
            if ins_list[at[int(ins.op_str, 16)]].mnemonic in ('pop', 'leave', 'ret'):
                exits.append(i)
    widths = set()
    for i in exits:
        for j in range(i - 1, max(-1, i - 8), -1):
            p = ins_list[j]
            if p.mnemonic in ('pop', 'leave'):
                continue
            if p.mnemonic.startswith('j') or p.mnemonic in ('ret', 'call'):
                break
            ops = operands(p)
            rd, wr = reg_uses(p)
            hit = [x for x in PARTS['eax'] if x in wr]
            if not hit:
                continue
            if p.mnemonic in ('xor', 'sub') and len(ops) == 2 and ops[0] == ops[1] == 'eax':
                break                                # zeroing: no width information
            if p.mnemonic == 'cwde' or (p.mnemonic in ('movsx', 'movzx') and ops[0] == 'eax'):
                widths.add(32)                       # an explicit widening: the routine returns int
            elif ops and ops[0] == 'eax':
                if p.mnemonic == 'mov' and ops[1].startswith('dword ptr'):
                    widths.add(32)                   # a 32-bit variable / pointer
                # constants, register copies, arithmetic: Watcom uses all of eax for char / short too
            else:
                widths.add(min(WIDTH[x][1] for x in hit))
            break
    if not widths:
        return None
    return max(widths)


def analyse():
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    routines = load_routines()
    by_addr = {a: (a, e, n, m, s) for a, e, n, m, s in routines}
    code = {a: disasm(img, a, e) for a, e, n, m, s in routines}
    order = [r[0] for r in routines]
    body = {}                                        # a routine that falls through into the next one (Warning_Box
    for i, a in enumerate(order):                    # sets a flag and continues): analyse it with its successors
        b = list(code[a])
        j = i
        while b and b[-1].mnemonic not in ('ret', 'jmp') and j + 1 < len(order) and j < i + 3:
            j += 1
            b += code[order[j]]
        body[a] = b
    callers = collections.defaultdict(list)          # callee -> [(caller, {reg: class}, return class)]
    for a, e, n, m, s in routines:
        ins = code[a]
        for k, c in enumerate(ins):
            if c.mnemonic != 'call' or not c.op_str.startswith('0x'):
                continue
            t = int(c.op_str, 16)
            if t not in by_addr:
                continue
            args = {r: arg_load(ins, k, r) for r in REGS}
            ret = first_use(ins, k + 1, 'eax', 30)
            nxt = ins[k + 1] if k + 1 < len(ins) else None
            if nxt is not None and nxt.mnemonic == 'add' and nxt.op_str.startswith('esp, '):
                args['caller_pops'] = int(nxt.op_str.split(',')[1], 16)    # cdecl / varargs: the caller pops
            callers[t].append((m, args, 'void?' if ret == 'dead' else ret))
    rows = []
    for a, e, n, m, s in routines:
        if not s.endswith('_'):
            continue                                 # watcall routines only (cdecl / data in code skipped)
        side = callee_side(body[a]) + (callee_return(body[a]),)
        rows.append(summarize(a, n, m, side, callers.get(a, [])))
        SIDES[a] = (n, m, side, callers.get(a, []))
    return rows


SIDES = {}          # address -> (name, module, callee-side evidence, call sites) - for per-module views


def summarize(a, n, m, side, sites, nreg_all=None):
    """One row from the callee-side evidence and a list of call sites (all of them, or one module's; then the
    parameter count comes from all of them: nreg_all)."""
    maxreg, retn, first, cret = side
    nreg = 0
    for i, r in enumerate(REGS[:maxreg]):
        loaded = [args.get(r) not in ('-', '?') for _, args, _ in sites]
        if first.get(r) == 'pass':                   # live at a call: a parameter only if the callers load it
            if loaded and 2 * sum(loaded) >= len(loaded):
                nreg = i + 1
            continue
        used = first.get(r) not in (None, 'dead', '-') or \
            (first.get(r) == '-' and len(loaded) >= 2 and all(loaded))     # an unused parameter
        if used:
            nreg = i + 1
    if nreg_all is not None:
        nreg = nreg_all
    nstack = (retn or 0) // 4
    if nstack:
        nreg = 4
    params = [(first.get(r, '-'), dict(collections.Counter(args.get(r, '-') for _, args, _ in sites)))
              for r in REGS[:nreg]]
    rc = dict(collections.Counter(ret for _, _, ret in sites))
    rc['callee'] = cret
    pops = [args['caller_pops'] for _, args, _ in sites if 'caller_pops' in args]
    if pops and 2 * len(pops) >= len(sites):
        rc['caller_pops'] = sorted(set(pops))
    return (a, n, m, maxreg, nreg, nstack, params, rc, len(sites))


def ptype(callee, sites):
    """One C type for a parameter from the callee's first use and the callers' loads."""
    votes = collections.Counter()
    for k, v in sites.items():
        k = {'uchar': 'char', 'ushort': 'short', 'partial8': 'char', 'partial16': 'short'}.get(k, k)
        if k in ('char', 'short', 'int', 'ptr'):
            votes[k] += v
    loads = set(votes)
    if callee == 'ptr' or (loads and loads <= {'ptr'}):
        return 'void *'
    if callee in ('char', 'uchar'):
        return 'char'
    if callee in ('short', 'ushort'):
        return 'short' if 'int' not in loads else 'short /* int loads */'
    if not votes:
        return 'int'
    # callee side uninformative (int copy, passed on, unused): the callers' loads vote; an extended load means a
    # short / char parameter or an int one given short arguments, a plain 32-bit load an int (a short parameter
    # would have been re-extended) - unless a minority of callers had no prototype
    t = max(votes, key=lambda k: (votes[k], k == 'int'))
    if t == 'ptr':
        return 'void *'
    if callee == 'int' and t != 'int' and votes.get('int'):
        return 'int'
    return t


def rtype(rc):
    """Return type: the callers' reads decide (each module may declare the callee differently - MAINSCR reads
    Map_Scale_To_Zoom_Level as a short, HAROLD as a signed char); the callee's own partial writes (mov al, ..)
    or explicit widening back them up. Majority of char / short / int reads, ties to the wider type."""
    w = rc.get('callee')
    votes = collections.Counter()
    for k, v in rc.items():
        if k in ('char', 'uchar', 'short', 'ushort', 'int', 'ptr'):
            votes[{'uchar': 'char', 'ushort': 'short', 'ptr': 'int'}.get(k, k)] += v
    reads = sum(votes.values())
    unread = rc.get('void?', 0) + rc.get('pass', 0)  # result overwritten, or eax left as is into the next call
    if votes and unread > 2 * reads:
        return 'void /* %d of %d callers read eax */' % (reads, reads + unread)
    if votes:
        order = {'char': 0, 'short': 1, 'int': 2}
        t = max(votes, key=lambda k: (votes[k], order[k]))
        if t == 'int' and w in (8, 16) and votes.get('int') <= sum(votes.values()) - votes['int'] + votes['int']:
            t = {8: 'char', 16: 'short'}[w] + ' /* int reads */'
        sg = {'char': ('char', 'uchar'), 'short': ('short', 'ushort')}.get(t.split()[0], ())
        if sg and rc.get(sg[1], 0) > rc.get(sg[0], 0):
            t = 'unsigned ' + t
        return t
    if w:
        t = {8: 'char', 16: 'short', 32: 'int'}[w]
        return 'void /* or %s */' % t if unread else t
    if unread:
        return 'void'
    return 'int /* ? */'


_DECL = None


def engine_decls():
    """{address: (return, [param types])} from the engine's debug declarations (work/flat/locals.tsv) - exact."""
    global _DECL
    if _DECL is None:
        _DECL = {}
        for l in list(open(os.path.join(ROOT, 'work', 'flat', 'locals.tsv'), encoding='utf-8'))[1:]:
            f = l.rstrip('\n').split('\t')
            mm = re.match(r'(.*?)\s*\((\w+)\)\s*\((.*)\)\s*$', f[4]) if f[0] == 'rtn' else None
            if mm:
                ps = mm.group(3).strip()
                _DECL[int(f[1], 16)] = (mm.group(1).strip(), [] if ps in ('', 'void') else
                                        [p.strip() for p in ps.split(',')])
    return _DECL


def proto(row):
    a, n, m, maxreg, nreg, nstack, params, rc, ns = row
    if m.lower().endswith('.asm'):
        return '/* asm routine (%s): not inferred */ %s();' % (m, n)
    d = engine_decls().get(a)
    if d:                                            # engine routine: its own declaration is exact; note where
        notes = []                                   # this view's callers pass un-extended 32-bit values
        for i, (c, s) in enumerate(params):
            if i < len(d[1]) and re.search(r'\b(short|char|SWORD|SBYTE|UBYTE|UWORD)\b', d[1][i]) and \
                    s.get('int', 0) > sum(v for k, v in s.items() if k in ('short', 'ushort', 'char', 'uchar')):
                notes.append('arg %d passed as int' % (i + 1))
        return '%s %s(%s);%s' % (d[0], n, ', '.join(d[1]) or 'void', '  /* engine decl; %s */' % '; '.join(notes)
                                 if notes else '  /* engine decl */')
    if rc.get('caller_pops'):                       # arguments pushed, popped by the caller: cdecl or varargs
        return '%s %s(...);  /* stack args, caller pops %s bytes: varargs (e.g. f(int, int, char *, ...)) or cdecl */' % (
            rtype({k: v for k, v in rc.items() if k != 'caller_pops'}), n, '/'.join(str(x) for x in rc['caller_pops']))
    ps = [ptype(c, s) for c, s in params] + ['int /* stack: ? */'] * nstack
    return '%s %s(%s);' % (rtype(rc), n, ', '.join(ps) if ps else 'void')


def write(rows):
    p = os.path.join(ROOT, 'work', 'protos.tsv')
    with open(p, 'w', encoding='utf-8') as f:
        f.write('address\tname\tmodule\tmax_reg\tparams\tstack_params\tcall_sites\tprototype\tparam_evidence\t'
                'return_evidence\n')
        for row in rows:
            a, n, m, maxreg, nreg, nstack, params, rc, ns = row
            ev = ' | '.join('%s:%s' % (c, ','.join('%s=%d' % kv for kv in sorted(s.items()))) for c, s in params)
            f.write('%08x\t%s\t%s\t%d\t%d\t%d\t%d\t%s\t%s\t%s\n' % (
                a, n, m, maxreg, nreg, nstack, ns, proto(row), ev, ','.join('%s=%s' % kv for kv in sorted(rc.items(), key=str))))
    return p


def main():
    rows = analyse()
    p = write(rows)
    args = sys.argv[1:]
    if not args:
        print('%d routines -> %s' % (len(rows), os.path.relpath(p, ROOT)))
    elif args[0] == '-callees':
        mod = args[1].upper()
        img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
        by = {r[0]: r for r in rows}
        want = []
        for a, e, n, m, s in load_routines():
            if m.upper() != mod:
                continue
            for ins in disasm(img, a, e):
                if ins.mnemonic == 'call' and ins.op_str.startswith('0x'):
                    t = int(ins.op_str, 16)
                    if t in by and by[t][2].upper() != mod and t not in want:
                        want.append(t)
        print('/* prototypes from %s\'s own call sites (tools/protos.py; all-EXE evidence where it differs) */'
              % mod.split('\\')[-1])
        for t in sorted(want, key=lambda t: by[t][1]):
            n, m, side, sites = SIDES[t]
            mine = [x for x in sites if x[0].upper() == mod]
            local, glob = proto(summarize(t, n, m, side, mine, by[t][4])), proto(by[t])
            print('%-72s /* %s, %d of %d sites%s */' % (local, m.split('\\')[-1], len(mine), len(sites),
                                                        '' if local == glob else '; EXE: ' + glob))
    else:
        for row in rows:
            if row[1] in args:
                a, n, m, maxreg, nreg, nstack, params, rc, ns = row
                print('%s   /* %s %#x, %d call sites, max %d register params */' % (proto(row), m, a, ns, maxreg))
                for (c, s), r in zip(params, REGS):
                    print('    %s: callee first use %-6s callers %s' % (r, c, s))
                print('    return: %s' % rc)


if __name__ == '__main__':
    main()
