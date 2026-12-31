"""Hill-climb the declaration order of one function's locals: each round tries moving every declaration to every
other position (n*n variants via tools/varsearch.py) and keeps the best, until no move helps. For functions with
too many locals for a full permutation (tools/declspec.py stops at 6).
  python -I tools/declmove.py SRC.c FUNC [-asm] [-rounds N]      (writes the best order into SRC)"""
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def main():
    src, func = sys.argv[1], sys.argv[2]
    asm = '-asm' in sys.argv
    rounds = int(sys.argv[sys.argv.index('-rounds') + 1]) if '-rounds' in sys.argv else 4
    spec = os.path.join(ROOT, 'work', 'declmove_spec.py')
    for r in range(rounds):
        text = open(src, encoding='latin-1').read().replace('\r\n', '\n')
        m = re.search(r'\n[A-Za-z_][\w \*]*?\b%s\([^;{]*\)\n\{\n' % re.escape(func), text)
        head = text[m.start():m.end()]
        lines = text[m.end():].split('\n')
        decl = []
        while lines and re.match(r'    (unsigned |signed )?(char|short|int|long|struct \w+) \**\w+(\[\d+\])?;$', lines[0]):
            decl.append(lines.pop(0))
        old = head + '\n'.join(decl) + '\n'
        alts = [old]
        for i in range(len(decl)):
            for j in range(len(decl)):
                if i != j:
                    d = decl[:i] + decl[i + 1:]
                    d.insert(j, decl[i])
                    alts.append(head + '\n'.join(d) + '\n')
        open(spec, 'w').write('FUNCS = [%r]\nCHOICES = [(%r, %r)]\n' % (func, old, sorted(set(alts), key=alts.index)))
        args = [sys.executable] + (['-I'] if not asm else []) + [os.path.join(ROOT, 'tools', 'varsearch.py'), src, spec,
                                                                 '-n', '1', '-keep'] + (['-asm'] if asm else [])
        out = subprocess.run(args, capture_output=True, text=True, cwd=ROOT).stdout
        best = [l for l in out.splitlines() if re.match(r'^\s+\d+\s+\S', l) and 'variants' not in l]
        print('round %d: %s' % (r + 1, best[0].strip() if best else out[-300:]))
        if best and (best[0].split()[0] == '0' or "->" not in out):
            break


if __name__ == '__main__':
    main()
