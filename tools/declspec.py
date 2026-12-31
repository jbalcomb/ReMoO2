"""Write a tools/varsearch.py spec for register / slot ties: for each named function, every order of its local
declarations (one per line, up to 6) and every order of the simple assignments that open its body (`x = ...;`
lines before the first other statement, up to 5). Run the spec with -greedy.
  python -I tools/declspec.py SRC.c FUNC[,FUNC...] > SPEC.py      then  python -I tools/varsearch.py SRC.c SPEC.py -greedy"""
import itertools
import re
import sys


def main():
    src, funcs = sys.argv[1], sys.argv[2].split(',')
    text = open(src, encoding='latin-1').read().replace('\r\n', '\n')
    choices = []
    for f in funcs:
        m = re.search(r'\n[A-Za-z_][\w \*]*?\b%s\([^;{]*\)\n\{\n' % re.escape(f), text)
        if not m:
            sys.stderr.write('not found: %s\n' % f)
            continue
        head = text[m.start():m.end()]
        lines = text[m.end():].split('\n')
        decl = []
        while lines and re.match(r'    (unsigned |signed )?(char|short|int|long|struct \w+) \**\w+(\[\d+\])?;$', lines[0]):
            decl.append(lines.pop(0))
        if 1 < len(decl) <= 6:
            old = head + '\n'.join(decl) + '\n'
            choices.append((old, [head + '\n'.join(p) + '\n' for p in itertools.permutations(decl)]))
        if lines and lines[0] == '':
            lines.pop(0)
        init = []
        while lines and re.match(r'    \w+ = [^;]*;$', lines[0]) and len(init) < 5:
            init.append(lines.pop(0))
        if len(init) > 1:
            old = '\n'.join(init) + '\n'
            if text.count(old) == 1:
                choices.append((old, ['\n'.join(p) + '\n' for p in itertools.permutations(init)]))
    print('FUNCS = %r' % funcs)
    print('CHOICES = [')
    for old, alts in choices:
        print('    (%r, %r),' % (old, alts))
    print(']')
    sys.stderr.write('%d axes\n' % len(choices))


if __name__ == '__main__':
    main()
