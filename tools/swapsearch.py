"""Operand-order search: for each commutative binary operator (+ * & | ^ == !=) in a function whose two operands
are bounded by lower-precedence context on both sides, try the swapped spelling (`a + b` -> `b + a`); also
relational flips (`a < b` -> `b > a`). Greedy: keep every swap that lowers the score (size difference first, then
bytes differ), repeat until no swap helps. Watcom's register choice follows the operand order (OFFICER Skill_Bonus
`bonus * n`, Officer_Skill_Bonus `level + (divisor - 1)`, PLAYBOOK).
  python -I tools/swapsearch.py FILE FUNC [FUNC ...] -O"options" [-keep]"""
import re
import subprocess
import sys

OPS = ['+', '*', '&', '|', '^', '==', '!=']
FLIP = {'<': '>', '>': '<', '<=': '>=', '>=': '<='}
LEFT_OK = re.compile(r'(?:[(\[,=]|return|&&|\|\||[<>]=?|[=!]=|\?|:)\s*$')
RIGHT_OK = re.compile(r'^\s*(?:[)\];,]|&&|\|\||[<>]=?(?!=)|[=!]=|\?|:)')


def operand_left(t, i):
    """start index of the operand ending at t[i-1] (no top-level spaces)"""
    j, depth = i, 0
    while j > 0:
        c = t[j - 1]
        if c in ')]':
            depth += 1
        elif c in '([':
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and (c.isspace() or c in ',;=!'):
            break
        j -= 1
    return j


def operand_right(t, i):
    j, depth = i, 0
    while j < len(t):
        c = t[j]
        if c in '([':
            depth += 1
        elif c in ')]':
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and (c.isspace() or c in ',;'):
            break
        j += 1
    return j


def candidates(body):
    out = []
    for m in re.finditer(r' (\+|\*|&|\||\^|==|!=|<=|>=|<|>) ', body):
        op = m.group(1)
        if op in ('&', '|') and (body[m.start() - 1:m.start()] in '&|' or body[m.end():m.end() + 1] in '&|'):
            continue
        a0 = operand_left(body, m.start())
        b1 = operand_right(body, m.end())
        a, b = body[a0:m.start()], body[m.end():b1]
        if not a or not b or a.startswith(('-', '*', '&')) and len(a) == 1:
            continue
        if not LEFT_OK.search(body[:a0]) or not RIGHT_OK.match(body[b1:]):
            continue
        new_op = FLIP.get(op, op)
        out.append((a0, b1, b + ' ' + new_op + ' ' + a))
    return out


def score(path, funcs, opts, text):
    open(path, 'w', newline='').write(text)
    r = subprocess.run([sys.executable, '-I', 'tools/wtry.py', path, '-O' + opts], capture_output=True, text=True)
    tot = 0
    for f in funcs:
        line = [l for l in r.stdout.splitlines() if l.split()[:1] == [f]]
        if not line:
            return None
        l = line[0]
        if 'SAME' in l:
            continue
        m = re.search(r'(\d+) bytes differ \(ours (\d+), game (\d+)', l)
        if not m:
            return None
        tot += abs(int(m.group(2)) - int(m.group(3))) * 1000 + int(m.group(1))
    return tot


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('-')]
    opts = [a[2:] for a in sys.argv[1:] if a.startswith('-O')][0]
    keep = '-keep' in sys.argv
    path, funcs = args[0], args[1:]
    src = open(path, newline='').read()
    best = score(path, funcs, opts, src)
    print('start', best, flush=True)
    improved = True
    while improved and best:
        improved = False
        for f in funcs:
            m = re.search(r'\n[^\n]*\b' + re.escape(f) + r'\([^\n]*\)\n\{\n', src)
            start = m.end()
            end = src.index('\n}\n', start)
            body = src[start:end]
            for a0, b1, rep in candidates(body):
                t = src[:start] + body[:a0] + rep + body[b1:] + src[end:]
                s = score(path, funcs, opts, t)
                if s is not None and s < best:
                    print(s, f, repr(body[a0:b1]), '->', repr(rep), flush=True)
                    best, src, improved = s, t, True
                    break
            if improved:
                break
    open(path, 'w', newline='').write(src if keep else original)
    print('best', best)


if __name__ == '__main__':
    original = open([a for a in sys.argv[1:] if not a.startswith('-')][0], newline='').read()
    main()
