"""Sort a draft's function definitions into game address order (everything before the first definition stays).
  python -I work/reorder.py FILE        (rewrites FILE; prints functions it could not place)"""
import re
import sys

sys.path.insert(0, 'tools')
from wtry import addresses  # noqa: E402

path = sys.argv[1]
src = open(path, newline='').read()
addr = addresses()
# a definition = header line at column 0 ending in ')' followed by '{' on its own line, up to '\n}\n'
pat = re.compile(r'^(?:static )?[A-Za-z_][\w \*]*?\b(\w+)\(([^;{}]*)\)\n\{\n', re.M)
defs = []
pos = 0
for m in pat.finditer(src):
    if m.start() < pos:
        continue
    end = src.index('\n}\n', m.start()) + 3
    defs.append((m.group(1), m.start(), end))
    pos = end
first = defs[0][1]
head = src[:first]
chunks = []
for k, (name, a, b) in enumerate(defs):
    nxt = defs[k + 1][1] if k + 1 < len(defs) else len(src)
    between = src[b:nxt]
    if between.strip():
        print('text between functions after %s kept with it: %r' % (name, between.strip()[:60]))
    chunks.append((name, src[a:b] + between))
unknown = [n for n, _ in chunks if n not in addr]
for n in unknown:
    print('no address:', n)
key = {}
nxt = 1 << 40
for name, _ in reversed(chunks):                # no address (a static inlined everywhere): keep it just before
    if name in addr:                            # the next placed function of the original order
        nxt = addr[name][0]
        key[name] = nxt
    else:
        key[name] = nxt - 0.5
order = sorted(chunks, key=lambda c: key[c[0]])
protos = []
for name, text in order:
    hdr = text[:text.index(')\n{\n') + 1]
    protos.append(' '.join(hdr.split()) + ';')
B, E = '/* module prototypes (work/reorder.py) */\n', '/* end module prototypes */\n'
if B in head:
    head = head[:head.index(B)] + B + '\n'.join(protos) + '\n' + E + head[head.index(E) + len(E):]
out = head + ''.join(c for _, c in order)
if not out.endswith('\n'):
    out += '\n'
open(path, 'w', newline='').write(out)
print('%d functions sorted' % len(chunks))
