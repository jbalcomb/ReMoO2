"""Register ties follow reference weight (Open Watcom regalloc: savings = weighted references). A redundant
statement that the optimizer removes late still adds a reference: `found = 0;` at the top of a loop whose condition
is `!found` decided HACCESS Fleet_Movement_Icon_Ship_Stack. This tool inserts, for every local / parameter of one
function and every statement position, `v = v;` / `v = 0;` / `v = -1;` / `v = 1;` and ranks the variants with
tools/varsearch.py (byte score of the named functions). A byte-exact match proves the inserted line is harmless.
  python -I tools/refsearch.py SRC.c FUNC [FUNC2,...] [-keep] [-asm] [-show] [-iso]
  (-show: print the best non-exact insert and its line, SRC restored)"""
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def main():
    src, func = sys.argv[1], sys.argv[2]
    funcs = [func] + ([a for a in sys.argv[3].split(',')] if len(sys.argv) > 3 and not sys.argv[3].startswith('-') else [])
    text = open(src, encoding='latin-1').read().replace('\r\n', '\n')
    m = re.search(r'\n[A-Za-z_][\w \*]*?\b%s\(([^;{]*)\)\n\{\n(.*?)\n\}\n' % re.escape(func), text, re.S)
    params, body = m.group(1), m.group(2)
    names = re.findall(r'\b(\w+)\s*(?:,|$)', params) if params.strip() not in ('', 'void') else []
    names += re.findall(r'^    (?:unsigned |signed )?(?:char|short|int|long) (\w+);$', body, re.M)
    lines = body.split('\n')
    first = next(k for k, l in enumerate(lines) if l.strip() and not re.match(r'    (unsigned |signed )?(char|short|int|long|struct \w+) \**\w+', l) and l.strip())
    alts = [body]
    for pos in range(first, len(lines) + 1):
        ind = '    '
        for k in range(pos, len(lines)):
            if lines[k].strip():
                ind = re.match(r' *', lines[k]).group(0)
                if lines[k].strip().startswith('}'):
                    ind += '    '
                break
        for v in names:
            for rhs in (v, '0', '-1', '1'):
                alts.append('\n'.join(lines[:pos] + ['%s%s = %s;' % (ind, v, rhs)] + lines[pos:]))
    spec = os.path.join(ROOT, 'work', 'refsearch_spec.py')
    open(spec, 'w').write('FUNCS = %r\nCHOICES = [(%r, %r)]\n' % (funcs, body, alts))
    args = [sys.executable] + ([] if '-asm' in sys.argv else ['-I']) + [os.path.join(ROOT, 'tools', 'varsearch.py'), src,
                                                                       spec, '-n', '3'] + \
        (['-asm'] if '-asm' in sys.argv else []) + (['-iso'] if '-iso' in sys.argv else [])
    out = subprocess.run(args, capture_output=True, text=True, cwd=ROOT).stdout
    top = [l for l in out.splitlines() if re.match(r'^ +\d+ ', l)]
    if '-keep' in sys.argv and top and top[0].split()[0] == '0':
        # keep only an exact result: anything else may be an insert that changes the meaning
        subprocess.run(args + ['-keep', '-n', '1'], capture_output=True, text=True, cwd=ROOT)
        print('kept (exact)')
    elif '-show' in sys.argv and top:
        # name the best insert (varsearch prints only the head of a changed body), then restore SRC
        raw = open(src, 'rb').read()
        subprocess.run(args + ['-keep', '-n', '1'], capture_output=True, text=True, cwd=ROOT)
        new = open(src, encoding='latin-1').read().replace('\r\n', '\n').split('\n')
        old = text.split('\n')
        k = next((i for i in range(len(new)) if i >= len(old) or new[i] != old[i]), None)
        if k is None:
            print('best insert: none beats the unchanged routine')
            open(src, 'wb').write(raw)
            return
        print('best insert at line %d: %s   (before: %s)' % (k + 1, new[k].strip(), old[k].strip()))
        open(src, 'wb').write(raw)
    print('%d variants offered' % len(alts))
    for l in out.splitlines()[:12]:
        if l.startswith("        '"):
            new = l.split(" -> ")[-1]
            print('        ...' + new[-110:])
        else:
            print(l)


if __name__ == '__main__':
    main()
