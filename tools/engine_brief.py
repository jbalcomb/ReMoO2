"""Everything needed to write one ENGINE module in one call (replaces 4-5 separate commands per module):
pieces (code / data), routines with prototypes + locals in debug order, include list, line numbers per routine,
procedure-type hints, and the code with line markers (prologue / epilogue noise dropped).
  python tools/engine_brief.py "F:\\WLIBS\\memory\\strings.c"      (capstone: run without -I)"""
import os
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
NOISE = ('push ebx', 'push ecx', 'push edx', 'push esi', 'push edi', 'pop e', 'push ebp', 'mov ebp, esp',
         'mov esp, ebp', '__CHK', 'sub esp, ')


def main():
    mod = sys.argv[1]
    flat = os.path.join(ROOT, 'work', 'flat')
    pieces = [l.rstrip('\n').split('\t') for l in open(os.path.join(flat, 'modules.tsv'), encoding='utf-8')]
    mine = [(int(a, 16), int(s)) for a, s, m in pieces if m == mod]
    print('PIECES', ['%#x+%d' % p for p in mine])
    print('ROUTINES / VARIABLES (locals in debug order = declaration order):')
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import modtypes
    import wdbg
    import wlocals
    exe = os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE')
    g = wdbg.Dbg(exe)
    m = next(x for x in g.modules if x['name'].lower() == mod.lower())
    # nested scopes ('blk' rows, emitted BEFORE their routine) keep their own locals here
    for r in wlocals.locals_of(g, m, wlocals.Types(wlocals.blocks(g, m['types'])), with_blocks=True):
        print('  %s %08x %s | %s | regs %s | %s' % (r[0], r[1], r[3] if r[0] != 'blk' else '+%d' % r[2], r[4], r[5],
                                                   ' | '.join(r[6]) if isinstance(r[6], list) else r[6]))
    print('INCLUDES', modtypes.includes(exe, mod))
    recs = modtypes.records(exe, mod)
    procs = [r for r in recs if r.startswith('72 ')]
    print('PROC TYPES (72 rr 00 = f(); 72 rr 01 13 = f(void) when 0x13 is void):', procs)
    lines = [(int(a, 16), int(n)) for a, n, m in (l.rstrip('\n').split('\t') for l in
             list(open(os.path.join(flat, 'lines.tsv'), encoding='utf-8'))[1:]) if m == mod]
    print('LINES', ' '.join(str(n) for a, n in lines))
    for a, s in mine:
        if a < 0x170000:
            out = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'disflat.py'), hex(a), str(s)],
                                 capture_output=True, text=True).stdout.splitlines()
            print('CODE')
            prologue = True     # register pushes count as noise only in a run at a routine's start (after
            for l in out:       # ret / jmp / ret n); elsewhere they are argument pushes and are kept
                f = l.split(None, 2)
                ins = f[2].split(';')[0].strip() if len(f) > 2 else ''
                is_push = ins.startswith('push e') and ins[5:8] in ('ebx', 'ecx', 'edx', 'esi', 'edi', 'ebp')
                noise = any(n in l for n in NOISE) and (prologue or not is_push)
                if not noise and not l.rstrip().endswith(' ret '):
                    print(l[:100])
                if ins:
                    prologue = (prologue and is_push) or ins.startswith(('ret', 'jmp '))
        else:
            img = open(os.path.join(flat, 'ORION2_FLAT.bin'), 'rb').read()
            print('DATA %#x' % a, img[a - 0x10000:a - 0x10000 + min(s, 96)])


if __name__ == '__main__':
    main()
