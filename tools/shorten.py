"""Shorten a routine's compact listing (tools/compact.awk output) for reading: stack slots become the routine's
local / parameter names (from the engine brief's `rtn` line); the indexed-array idiom
`movsx R, w[<idx>] | imul R, R, SIZE | mov R, [ARRAY] ; name | add D, R` becomes `D=&name[idx]`; -5r short loads
`mov R, [G] ; g | sar R, 0x10` become `R=<g+2>`; with -m, member operands of a register that holds such an element
address get the member's name (`[eax + 6] | sar eax, 0x10` -> the member at 8).
  python -I tools/shorten.py work/brief_fields.txt work/fields_c.txt ROUTINE FIRST_LINE [COUNT] [-m "0:xmin,2:ymin,.."]
FIRST_LINE is a source line number (L....), COUNT a number of listing lines (default: to the end)."""
import re
import sys

WRITES = re.compile(r'^(mov|movsx|movzx|lea|xor|imul|add|sub|sar|shl|shr|and|or|dec|inc|neg|pop)\s+(e?[abcd]x|e[sd]i|[abcd][xl])\b')
FULL = {'ax': 'eax', 'al': 'eax', 'bx': 'ebx', 'bl': 'ebx', 'cx': 'ecx', 'cl': 'ecx', 'dx': 'edx', 'dl': 'edx'}


def local_names(brief, routine):
    for l in open(brief, encoding='latin-1'):
        if l.startswith('  rtn ') and l.split(' | ')[0].split()[2] == routine:
            out = {}
            for f in l.rstrip('\n').split(' | ')[3:]:
                m = re.match(r'(.*?)(\w+)(\[\d+\])? @\[ebp([-+])(\d+)\]$', f.strip())
                if m:
                    off = int(m.group(5))
                    out['ebp %s 0x%x' % (m.group(4), off) if off >= 10 else 'ebp %s %d' % (m.group(4), off)] = m.group(2)
            return out
    sys.exit('routine not in brief: ' + routine)


def member(members, off):
    return members.get(off, '+0x%x' % off)


def shorten(line, names, members):
    for k, v in names.items():
        line = line.replace('[' + k + ']', '[' + v + ']')
    line = re.sub(r'movsx (\w+), w\[(\w+)\] \| imul (\w+), \w+, (0x\w+) \| mov (\w+), \[0x\w+\] ; (\w+) \| add (\w+), \w+',
                  lambda m: '%s=&%s[%s]' % (m.group(7), m.group(6), m.group(2)), line)
    # unsigned char index: xor R, R | mov Rl, b[G] ; g | imul ...
    line = re.sub(r'xor (\w+), \1 \| mov \w+, b\[0x\w+\] ; (\w+) \| imul (\w+), \w+, (0x\w+) \| mov (\w+), \[0x\w+\] ; (\w+) \| '
                  r'add (\w+), \w+', lambda m: '%s=&%s[%s]' % (m.group(7), m.group(6), m.group(2)), line)
    line = re.sub(r'mov (\w+), \[0x\w+\] ; (\w+) \| sar \1, 0x10', r'\1=<\2+2>', line)
    if not members:
        return line
    head, sep, body = line.partition(' : ')
    out, marked = [], {}
    for ins in body.split(' | '):
        m = re.match(r'^(\w+)=&(\w+)', ins)
        if m:
            marked[m.group(1)] = members.get(m.group(2), members.get('*', {}))
            out.append(ins)
            continue
        for r, mm_ in list(marked.items()):
            ins = re.sub(r'(?:\b[bwd])?\[%s(?: \+ (0x\w+|\d+))?\]' % r,
                         lambda mm: '%s->%s' % (r, member(mm_, int(mm.group(1) or '0', 0))), ins)
        w = WRITES.match(ins)
        if w:
            marked.pop(FULL.get(w.group(2), w.group(2)), None)
        if ins.startswith('call'):
            marked.pop('eax', None)
        out.append(ins)
    # a member read as a dword then `sar 16` is the member 2 bytes higher
    s = ' | '.join(out)
    allm = {}
    for v in members.values():
        allm.update(v)
    s = re.sub(r'mov (\w+), (\w+)->(\w+|\+0x\w+) \| sar \1, 0x10',
               lambda mm: '%s=%s->%s' % (mm.group(1), mm.group(2), shifted(allm, mm.group(3))), s)
    return head + sep + s


def shifted(members, name):
    inv = {v: k for k, v in members.items()}
    off = inv[name] if name in inv else int(name[1:], 16)
    return member(members, off + 2)


def main():
    args = sys.argv[1:]
    members = {}
    while '-m' in args:   # -m "0:a,2:b" (every array) or -m "array=0:a,2:b"; repeatable
        k = args.index('-m')
        arr, _, spec = args[k + 1].rpartition('=')
        members[arr or '*'] = {int(a.split(':')[0], 0): a.split(':')[1] for a in spec.split(',')}
        del args[k:k + 2]
    glob = []   # -g "0x1abe7c=font_header:0:current_colors,8:height,..." names members of a global struct
    while '-g' in args:
        k = args.index('-g')
        base, _, spec = args[k + 1].partition('=')
        name, _, mem = spec.partition(':')
        glob.append((int(base, 0), name, sorted((int(a.split(':')[0], 0), a.split(':')[1]) for a in mem.split(','))))
        del args[k:k + 2]
    if '-j' in args:
        args.remove('-j')
    brief, listing, routine, first = args[:4]
    count = int(args[4]) if len(args) > 4 else None
    names = local_names(brief, routine)
    starts = {}   # first source line of each routine -> its name (local names switch per routine)
    for l in open(brief, encoding='latin-1'):
        if l.startswith('  rtn '):
            f = l.split(' | ')[0].split()
            ln = line_at(brief, int(f[1], 16))
            if ln[0] != '0':
                starts[ln] = f[2]
    lines = open(listing, encoding='latin-1').read().split('\n')
    k0 = next(k for k, l in enumerate(lines) if l.startswith('L%s ' % first))
    if count is None:   # to the next routine's prologue
        count = next((k for k in range(k0 + 1, len(lines)) if re.match(r'L\d+ +: push 0x\w+( \||$)', lines[k])),
                     len(lines)) - k0
    for l in lines[k0:k0 + count]:
        ln = l.split()[0][1:] if l.startswith('L') else ''
        if ln in starts:
            names = local_names(brief, starts[ln])
            print('== %s' % starts[ln])
        for base, name, mem in glob:
            def sub(mm, base=base, name=name, mem=mem):
                a = int(mm.group(1), 16) - base
                off, nm = max(((o, n) for o, n in mem if o <= a), default=(0, '?'))
                return '%s.%s%s' % (name, nm, '+0x%x' % (a - off) if a - off else '')
            # the struct's size: an 'END' member (e.g. 0x235c:END), else generous for a big last array
            top = next((o for o, n in mem if n == 'END'), mem[-1][0] + 0x2000)
            l = re.sub(r'\b0x([0-9a-f]{6})\b', lambda mm: sub(mm) if 0 <= int(mm.group(1), 16) - base < top else
                       mm.group(0), l)
        s = shorten(l, names, members)
        m = re.search(r'cmp w\[[^]]+\], (0x\w+|\d+) \| ja (0x\w+) \|.*jmp cs:\[eax \+ (0x\w+)\]', s)
        if m:   # a jump table: case value -> source line (the default target is the ja's)
            s = s[:m.start(0)] + 'switch, default -> L%s, cases %s' % (line_at(brief, int(m.group(2), 16)), ' '.join(
                '%d:L%s' % (v, line_at(brief, t)) for v, t in enumerate(table(int(m.group(3), 16), int(m.group(1), 0) + 1))))
        if '-j' in sys.argv:   # label jump targets that start a source line
            s = re.sub(r'\b(j\w+) (0x[0-9a-f]+)', lambda mm: '%s %s' % (mm.group(1), (
                'L' + line_at(brief, int(mm.group(2), 16))) if line_at(brief, int(mm.group(2), 16))[0] != '0'
                else mm.group(2)), s)
        print(s)


def table(addr, n):
    import struct
    img = open('work/flat/ORION2_FLAT.bin', 'rb').read()
    return struct.unpack('<%dI' % n, img[addr - 0x10000:addr - 0x10000 + 4 * n])


LINES = {}


def line_at(brief, addr):
    if not LINES:
        for l in open(brief, encoding='latin-1'):
            m = re.match(r'L(\d+)\s+([0-9a-f]{8})\s', l)
            if m:
                LINES[int(m.group(2), 16)] = m.group(1)
    return LINES.get(addr, hex(addr))


if __name__ == '__main__':
    main()
