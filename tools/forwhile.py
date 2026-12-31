"""Write a tools/varsearch.py spec that offers every braced `for (init; cond; step) {...}` loop of a C file as a
`while` loop too (Watcom 10.6 rotates for loops - jmp to a test at the bottom - but not while loops: test at the top,
jmp back; LIST.C 10/29). Loops whose body has `continue` are skipped (the step would move).
  python -I tools/forwhile.py SRC.c FUNC[,FUNC...] > SPEC.py      then  python -I tools/varsearch.py SRC.c SPEC.py -greedy
FUNC = the functions to score (wtry names). Only loops inside those functions are offered."""
import re
import sys


def loops(text):
    # braced bodies: `for (...) {` or `for (...)` + newline + `{` (both brace styles); unbraced: one statement line
    for m in re.finditer(r'\n([ \t]*)for \(([^;]*); ([^;]*); ([^)]*)\)( \{\n|\n[ \t]*\{\n|\n)', text):
        ind, init, cond, step, tail = m.groups()
        if not init.strip() or not step.strip():
            continue
        if '{' in tail:
            depth, i = 1, m.end()
            while depth and i < len(text):
                if text[i] == '{':
                    depth += 1
                elif text[i] == '}':
                    depth -= 1
                i += 1
            body = text[m.end():i - 1].rstrip(' \t')
        else:
            end = text.find('\n', m.end())
            line = text[m.end():end]
            if not line.rstrip().endswith(';') or line.strip().startswith(('for', 'if', 'while', 'do', 'switch')):
                continue
            i, body = end, line.strip()
            body = '%s    %s\n' % (ind, body)
        if re.search(r'\bcontinue\b', body):
            continue
        old = text[m.start():i]
        new = '\n%s%s;\n%swhile (%s) {\n%s%s    %s;\n%s}' % (ind, init, ind, cond, body, ind, step, ind)
        yield m.start(), old, new


def main():
    src, funcs = sys.argv[1], sys.argv[2].split(',')
    text = open(src, encoding='latin-1').read().replace('\r\n', '\n')
    starts = sorted((m.start(), m.group(1)) for m in re.finditer(r'\n[A-Za-z_][\w \*]*?\b(\w+)\([^;{]*\)\n\{', text))
    choices = []
    for pos, old, new in loops(text):
        owner = [n for s, n in starts if s < pos]
        if owner and owner[-1] in funcs and text.count(old) == 1:
            choices.append((old, new))
    print('FUNCS = %r' % funcs)
    print('CHOICES = [')
    for old, new in choices:
        print('    (%r, [%r, %r]),' % (old, old, new))
    print(']')
    sys.stderr.write('%d loops offered\n' % len(choices))


if __name__ == '__main__':
    main()
