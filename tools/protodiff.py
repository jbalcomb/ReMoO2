"""Compare a draft's declared prototypes of its callees with the prototype oracle's view from that module's own call
sites (tools/protos.py -callees): parameter count, width class per parameter (char / short / 32-bit), return class.
  python tools/protodiff.py "D:\\MOX\\X.C" trials/tNN_x.c      (WITHOUT -I: capstone)
  python tools/protodiff.py -parked                           (every draft in trials/PARKED.txt)
Only differences are printed; a '?' in the oracle's type (an int / short tie it could not settle) is skipped."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import protos  # noqa: E402
from protos_check import cls, oracle_cls  # noqa: E402
from wtry import ROOT  # noqa: E402


def declared(src):
    """{name: (return class, [param classes])} from prototypes and definitions in a C file."""
    out = {}
    for m in re.finditer(r'^((?:static\s+|extern\s+)?[A-Za-z_][\w \t]*?[\s*]+)(\w+)\s*\(([^;{)]*)\)\s*[;{\n]', src, re.M):
        ret, name, ps = m.group(1), m.group(2), m.group(3)
        ret = re.sub(r'\b(static|extern)\b', '', ret).strip()
        if ret in ('return', 'else', 'if') or name in ('if', 'while', 'for', 'switch', 'return', 'sizeof'):
            continue
        if '...' in ps:
            out[name] = (cls(ret), '...')
            continue
        params = [] if ps.strip() in ('', 'void') else ps.split(',')
        pt = []
        for q in params:
            q = q.strip()
            if len(q.split()) > 1 or '*' in q:
                q = re.sub(r'\w+(\[\w*\])?$', lambda mm: '*' if mm.group(1) else '', q).strip() or q
            pt.append(cls(q))
        if ps.strip() == '':
            pt = None                                # K&R `f()`: no parameter information
        out[name] = (cls(ret), pt)
    return out


def oracle_view(mod, rows, by):
    img = open(os.path.join(ROOT, 'work', 'flat', 'ORION2_FLAT.bin'), 'rb').read()
    want = []
    for a, e, n, m, s in protos.load_routines():
        if m.upper() != mod.upper():
            continue
        for ins in protos.disasm(img, a, e):
            if ins.mnemonic == 'call' and ins.op_str.startswith('0x'):
                t = int(ins.op_str, 16)
                if t in by and by[t][2].upper() != mod.upper() and t not in want:
                    want.append(t)
    out = {}
    for t in want:
        n, m, side, sites = protos.SIDES[t]
        mine = [x for x in sites if x[0].upper() == mod.upper()]
        out[n] = protos.proto(protos.summarize(t, n, m, side, mine, by[t][4]))
    return out


def compare(mod, draft, rows, by):
    view = oracle_view(mod, rows, by)
    decl = declared(open(os.path.join(ROOT, 'trials', draft) if not os.path.exists(draft) else draft,
                         encoding='latin-1').read())
    diffs = []
    for n, p in sorted(view.items()):
        if n not in decl or p.startswith('/* asm'):
            continue
        dret, dpar = decl[n]
        head, args = p.split('(', 1)
        args = args.split(')')[0]
        oret = oracle_cls(head.rsplit(' ', 1)[0]) if '/*' not in head else oracle_cls(head.split('/*')[0])
        if args.strip() == '...':
            if dpar != '...':
                diffs.append('%-34s draft %s params, oracle VARARGS / cdecl   %s' % (n, 'K&R' if dpar is None else
                                                                                   len(dpar), p))
            continue
        opar = [] if args.strip() == 'void' else [a.strip() for a in re.split(r',\s*(?![^/]*\*/)', args)]
        if dpar is None:
            if opar:
                diffs.append('%-34s draft K&R (), oracle %d params   %s' % (n, len(opar), p))
            continue
        if dpar == '...':
            continue
        if len(opar) != len(dpar):
            diffs.append('%-34s draft %d params, oracle %d   %s' % (n, len(dpar), len(opar), p))
            continue
        for i, (o, d) in enumerate(zip(opar, dpar)):
            if '?' in o or 'int loads' in o or ('engine decl' in p and 'arg %d passed as int' % (i + 1) not in p
                                                  and False):
                continue
            if oracle_cls(o) != d:
                diffs.append('%-34s param %d: draft %s, oracle %s   %s' % (n, i + 1, d, oracle_cls(o), p))
        if '?' not in head and 'callers read' not in head and 'or ' not in head and oret != dret:
            diffs.append('%-34s return: draft %s, oracle %s   %s' % (n, dret, oret, p))
    return diffs


def main():
    rows = protos.analyse()
    by = {r[0]: r for r in rows}
    if sys.argv[1] == '-parked':
        for l in open(os.path.join(ROOT, 'trials', 'PARKED.txt')):
            if l.strip() and not l.startswith('#'):
                f = l.rstrip('\n').split('\t')
                d = compare(f[0], f[1], rows, by)
                print('== %s (%s): %d differences' % (f[0], f[1], len(d)))
                for x in d:
                    print('   ' + x)
    else:
        for x in compare(sys.argv[1], sys.argv[2], rows, by):
            print(x)


if __name__ == '__main__':
    main()
