"""Write a varsearch spec of every "move one declaration" and "swap two declarations" variant of a routine's
declaration block (the lines between `{` and the first blank line) - one coordinate-descent step over declaration
orders; run varsearch with -keep repeatedly until it stops improving (TURNSUM 84 -> 14 -> 8 -> 5 -> 0).
  python -I tools/declswap.py SRC.c FUNC > work/declswap_spec.py
  python -I tools/varsearch.py SRC.c work/declswap_spec.py -keep -n 1     (-iso where isolate() works)
Unlike tools/declmove.py (moves only, plain declarations) it takes any declaration line (function pointers, struct
arrays) and adds pair swaps."""
import re
import sys

src, func = sys.argv[1], sys.argv[2]
s = open(src, newline='').read()
m = re.search(r'^[^\n;]*\b%s\([^;{]*\)\s*\n\{\n' % re.escape(func), s, re.M)
if not m:
    sys.exit('%s: definition of %s not found' % (src, func))
a = m.end()
b = s.index('\n\n', a) + 1
block = s[a:b]
lines = block.splitlines(True)
V = [block]
for i in range(len(lines)):
    rest = lines[:i] + lines[i + 1:]
    for j in range(len(rest) + 1):
        V.append(''.join(rest[:j] + [lines[i]] + rest[j:]))
for i in range(len(lines)):
    for j in range(i + 1, len(lines)):
        sw = list(lines)
        sw[i], sw[j] = sw[j], sw[i]
        V.append(''.join(sw))
V = list(dict.fromkeys(V))
print('# %d variants of the %d declarations of %s (tools/declswap.py)' % (len(V), len(lines), func))
print('FUNCS = [%r]' % func)
print('CHOICES = [(%r, %r)]' % (block, V))
