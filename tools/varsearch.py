"""Brute-force source variants of one C file against the game's bytes: every combination of the alternatives in a
spec file is compiled with tools/wtry.py and the ranking of the named functions is printed (fewest differing bytes
first). For register / slot-order puzzles: declaration orders, operand orders, casts, statement positions.
  python -I tools/varsearch.py SRC.c SPEC.py [-O"options"] [-n 10] [-keep] [-asm]
  (-asm: score by differing instruction lines of tools/asmdiff.py - use when the function sizes differ)
  (-greedy: coordinate descent instead of the full product - one axis at a time, sweeps until no gain; for many
   independent axes, e.g. the loop variables of every loop group - LOADER.C)
SPEC.py defines FUNCS = ['Name', ...] (the functions to score) and CHOICES = [(old_text, [alt1, alt2, ...]), ...]:
each old_text must occur in SRC; it is replaced by one of its alternatives (include old_text itself to keep it).
A choice may also be ('PERMUTE', old_block) - every line order of old_block. SRC is restored at the end; -keep
writes the best variant over it instead. Default options: the game modules' -oaxs -3r -zq -bt=dos."""
import itertools
import os
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def score(out, funcs):
    total, parts = 0, []
    for name in funcs:
        line = [l for l in out.splitlines() if l.strip().startswith(name + ' ')]
        if not line:
            return None, 'missing %s' % name
        rest = line[0].strip()[len(name):].strip()
        n = 0 if rest.startswith('SAME') else int(rest.split()[0])
        total += n
        parts.append('%s %s' % (name, 'SAME' if n == 0 else n))
    return total, ', '.join(parts)


def blank(line):
    import re
    line = re.sub(r'(call|jmp|j[a-z]+) \S+$', r'\1 X', line)
    return re.sub(r'ADDR|\b0x[0-9a-f]+\b|\b\d+\b', 'X', line)


def isolate(s, funcs):
    """-iso: the declarations before the first function body plus only the named functions - compiles in a
    fraction of the time for big modules. Register ties are routine-local; check the whole file afterwards
    (cross-function tail merging and statics called but not defined here are left out)."""
    import re
    m = re.search(r'(?m)^[A-Za-z_][^;\n]*\)\n\{\n', s)
    head, defs = (s[:m.start()] if m else s), []
    for name in funcs:
        f = re.search(r'(?m)^[A-Za-z_][^;\n]*\b%s\([^;{]*\)\n\{\n.*?\n\}\n' % re.escape(name), s, re.S)
        if f:
            defs.append(f.group(0))
    return head + '\n'.join(defs)


def greedy_combos(axes, results):
    """Coordinate descent: vary one axis at a time with the others fixed at their best so far, sweep until a whole
    pass brings no improvement. Reads the scores back from `results` (filled by the caller after each yield)."""
    best = [alts[0] for old, alts in axes]
    seen = {}
    yield tuple(best)
    seen[tuple(best)] = results[-1][0] if results else 10 ** 9
    best_n = seen[tuple(best)]
    improved = True
    while improved and best_n:
        improved = False
        for k, (old, alts) in enumerate(axes):
            for alt in alts:
                c = tuple(best[:k] + [alt] + best[k + 1:])
                if c in seen:
                    continue
                count = len(results)
                yield c
                seen[c] = results[-1][0] if len(results) > count else 10 ** 9
                if seen[c] < best_n:
                    best_n, best, improved = seen[c], list(c), True
                if not best_n:
                    return


def main():
    args = sys.argv[1:]
    opts, top, keep, asm, greedy, iso = os.environ.get('WOPTS', '-oaxs -3r -zq -bt=dos'), 10, False, False, False, bool(os.environ.get('WISO'))
    rest = []
    i = 0
    while i < len(args):
        a = args[i]
        if a.startswith('-O'):
            opts = a[2:]
        elif a == '-n':
            top = int(args[i + 1])
            i += 1
        elif a == '-keep':
            keep = True
        elif a == '-asm':
            asm = True
        elif a == '-greedy':
            greedy = True
        elif a == '-iso':
            iso = True
        else:
            rest.append(a)
        i += 1
    src, spec = rest
    ns = {}
    exec(open(spec).read(), ns)
    funcs, choices = ns['FUNCS'], ns['CHOICES']
    original = open(src, 'rb').read()
    base = original.decode('latin-1').replace('\r\n', '\n')
    axes = []
    for old, alts in choices:
        if old == 'PERMUTE':
            block = alts
            if block not in base:
                raise SystemExit('PERMUTE block not found:\n' + block)
            lines = block.rstrip('\n').split('\n')
            axes.append((block, ['\n'.join(p) + '\n' for p in itertools.permutations(lines)]))
        else:
            if old not in base:
                raise SystemExit('not found: %r' % old)
            axes.append((old, alts))
    results = []
    try:
        for combo in (greedy_combos(axes, results) if greedy else itertools.product(*[alts for old, alts in axes])):
            s = base
            for (old, alts), new in zip(axes, combo):
                s = s.replace(old, new, 1)
            open(src, 'w', newline='\n', encoding='latin-1').write(isolate(s, funcs) if iso else s)
            out = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'wtry.py'), src, '-O' + opts],
                                 capture_output=True, text=True, cwd=ROOT).stdout
            n, text = score(out, funcs)
            if n is not None and asm and n:
                # instruction-level score (differing instruction lines of tools/asmdiff.py): better than bytes when
                # the sizes differ and everything after the first change shifts
                n = 0
                for name in funcs:
                    d = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'asmdiff.py'), src, name],
                                       capture_output=True, text=True, cwd=ROOT).stdout
                    # count only diff blocks that still differ with addresses / offsets blanked (the unrelocated
                    # object shows 0 / small offsets where the game has ADDR)
                    for blk in d.split('--- ')[1:]:
                        ls = blk.splitlines()[1:]
                        o = [blank(l[7:]) for l in ls if l.startswith('  ours ')]
                        g = [blank(l[7:]) for l in ls if l.startswith('  game ')]
                        if o != g:
                            n += len(o) + len(g)
                text += ' | asm lines %d' % n
            if n is not None:
                results.append((n, text, combo, s))
                if n == 0:
                    break
    finally:
        open(src, 'wb').write(original)
    results.sort(key=lambda r: r[0])
    print('%d variants compiled' % len(results))
    for n, text, combo, s in results[:top]:
        print('%4d  %s' % (n, text))
        for (old, alts), new in zip(axes, combo):
            if new != old:
                print('        %r -> %r' % (old[:60], new[:80]))
    if keep and results:
        open(src, 'w', newline='\n', encoding='latin-1').write(results[0][3])
        print('best variant written to', src)


if __name__ == '__main__':
    main()
