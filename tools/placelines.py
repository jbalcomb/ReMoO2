"""Lay out a source draft on the original line numbers (the debug LINES table must match line for line).
In the draft, a line starting with "@N " must land on line N: blank lines are inserted before it (blank lines
already there are elastic; error if the draft is already past N). Lines without a marker follow on. Writes the placed file.
  python -I tools/placelines.py trials/t11_vesa.draft src/WLIBS/video/vesa.c"""
import sys


def place(lines):
    out = []
    for i, l in enumerate(lines, 1):
        if l.startswith('@') and ' ' in l and l[1:l.index(' ')].isdigit():
            n = int(l[1:l.index(' ')])
            l = l[l.index(' ') + 1:]
            while len(out) >= n and out and out[-1].strip() == '':
                out.pop()                       # blank lines before a marker are padding: elastic
            if len(out) >= n:
                raise SystemExit('draft line %d: already at line %d, cannot place on %d' % (i, len(out) + 1, n))
            out += [''] * (n - 1 - len(out))
        out.append(l)
    return out


def main():
    src, dst = sys.argv[1], sys.argv[2]
    lines = open(src, encoding='latin-1').read().split('\n')
    if lines and lines[-1] == '':
        lines.pop()
    open(dst, 'w', encoding='latin-1', newline='\n').write('\n'.join(place(lines)) + '\n')


if __name__ == '__main__':
    main()
