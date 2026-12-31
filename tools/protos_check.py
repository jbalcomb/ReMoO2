"""Score tools/protos.py against ground truth: the engine routines' debug declarations (work/flat/locals.tsv) - the
parameter count, each parameter's width class (char / short / 32-bit: int, long, pointer) and the return class.
  python tools/protos_check.py [-v]      (WITHOUT -I: capstone)"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import protos  # noqa: E402
from wtry import ROOT  # noqa: E402


def cls(t):
    t = t.strip()
    if not t or t == 'void':
        return 'void'
    if '*' in t or '[' in t or t.startswith('struct') and '*' in t:
        return '32'
    t = re.sub(r'\b(const|volatile|signed|unsigned|register)\b', '', t).strip()
    base = t.split()[0] if t.split() else 'int'
    return {'char': 'char', 'short': 'short', 'SWORD': 'short', 'UWORD': 'short', 'SBYTE': 'char',
            'UBYTE': 'char'}.get(base, '32')


def truth():
    out = {}
    for l in list(open(os.path.join(ROOT, 'work', 'flat', 'locals.tsv'), encoding='utf-8'))[1:]:
        f = l.rstrip('\n').split('\t')
        if f[0] != 'rtn':
            continue
        m = re.match(r'(.*?)\s*\((\w+)\)\s*\((.*)\)\s*$', f[4])
        if not m:
            continue
        ret, name, ps = m.groups()
        if '...' in ps:
            continue
        params = [] if ps.strip() in ('', 'void') else [p for p in ps.split(',')]
        ptypes = []
        for p in params:
            p = p.strip()
            p = re.sub(r'\s*\w+\s*$', '', p) if re.search(r'[\w\]]\s*$', p) and len(p.split()) > 1 and '(' not in p else p
            ptypes.append(cls(p))
        out[int(f[1], 16)] = (name, cls(ret), ptypes)
    return out


def game_truth():
    """Definitions in the recovered GAME modules (src/MOX, optimized -oaxs code like the rest of the game)."""
    import wtry
    out = {}
    names = {}
    for l in open(os.path.join(ROOT, 'work', 'flat', 'names.tsv'), encoding='utf-8'):
        f = l.rstrip('\n').split('\t')
        if f[2] == 'code':
            names.setdefault((f[4].upper(), f[1]), int(f[0], 16))
    for mod in [l.strip() for l in open(os.path.join(ROOT, 'src', 'RECOVERED.txt')) if '\\MOX\\' in l.upper()]:
        p = os.path.join(ROOT, 'src', mod[3:].replace('\\', os.sep))
        if not os.path.exists(p):
            continue
        src = open(p, encoding='latin-1').read()
        for m in re.finditer(r'^((?:static\s+)?[A-Za-z_][\w \t]*?[\s*]+)(\w+)\(([^;{)]*)\)\s*\n\{', src, re.M):
            ret, name, ps = m.group(1).replace('static', '').strip(), m.group(2), m.group(3)
            a = names.get((mod.upper(), name))
            if a is None or '...' in ps:
                continue
            params = [] if ps.strip() in ('', 'void') else ps.split(',')
            pt = []
            for q in params:
                q = q.strip()
                q = re.sub(r'\w+(\[\w*\])?$', lambda mm: '*' if mm.group(1) else '', q).strip()
                pt.append(cls(q))
            out[a] = (name, cls(ret), pt)
    return out


def oracle_cls(t):
    t = t.split('/*')[0].strip()
    if t.startswith('void') and '*' not in t:
        return 'void'
    if '*' in t:
        return '32'
    t = t.replace('unsigned', '').replace('signed', '').strip()
    return {'char': 'char', 'short': 'short', 'SWORD': 'short', 'UWORD': 'short', 'SBYTE': 'char',
            'UBYTE': 'char'}.get(t, '32')


def main():
    rows = protos.analyse()
    tr = game_truth() if '-game' in sys.argv else truth()
    print('truth: %s (%d routines)' % ('recovered game modules' if '-game' in sys.argv else 'engine debug info', len(tr)))
    n = cnt_ok = typ_ok = typ_n = ret_ok = ret_n = 0
    bad = collections.Counter()
    for row in rows:
        if row[0] not in tr or row[8] == 0:
            continue
        name, rt, pt = tr[row[0]]
        p = protos.proto(row)
        head, args = p.split('(', 1)
        args = args.rsplit(')', 1)[0]
        ot = [] if args == 'void' else [a for a in re.split(r',\s*(?![^/]*\*/)', args)]
        orr = oracle_cls(head.rsplit(' ', 1)[0])
        n += 1
        if len(ot) == len(pt):
            cnt_ok += 1
            for a, b in zip(ot, pt):
                typ_n += 1
                if oracle_cls(a) == b:
                    typ_ok += 1
                else:
                    bad['param %s -> %s' % (b, oracle_cls(a))] += 1
        else:
            bad['count %d -> %d' % (len(pt), len(ot))] += 1
            if '-v' in sys.argv:
                print('COUNT %-30s truth %s  oracle %s' % (name, pt, p))
        if orr != 'void' or rt == 'void':
            ret_n += 1
            if orr == rt:
                ret_ok += 1
            else:
                bad['return %s -> %s' % (rt, orr)] += 1
                if '-v' in sys.argv:
                    print('RET   %-30s truth %s  oracle %s' % (name, rt, p))
    print('routines with call sites: %d' % n)
    print('  parameter count right: %d (%.0f%%)' % (cnt_ok, 100.0 * cnt_ok / n))
    print('  parameter width right (where the count is): %d / %d (%.0f%%)' % (typ_ok, typ_n, 100.0 * typ_ok / max(1, typ_n)))
    print('  return class right: %d / %d (%.0f%%)' % (ret_ok, ret_n, 100.0 * ret_ok / max(1, ret_n)))
    for k, v in bad.most_common(12):
        print('    %4d  %s' % (v, k))


if __name__ == '__main__':
    main()
