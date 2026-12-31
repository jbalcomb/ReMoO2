"""Plan the declaration order that makes Watcom 10.6 lay out a module's uninitialized globals (_BSS) exactly as in
the original (OPEN_QUESTIONS OQ6). Compiler model (Open Watcom csym.c, checked on 10.6 by experiment):
  - every declaration (variable, extern, function, typedef) takes the next symbol handle; an empty file starts at
    handle FIRST (20 predefined); handles come in buffers of PER_BUF (25);
  - uninitialized globals are emitted bucket by bucket: size % 8 == 0, % 4 == 0, other even, == 2, other odd, == 1;
  - inside a bucket by buffer, the LAST buffer first, and inside a buffer by ascending hashpjw(name) % 241.
plan(items) takes the original emitted order [(name, size), ...] and returns buffers (lowest first), each a list of
names to declare, filler slots as None. Unused `extern` declarations make good fillers (a handle, no output).
  python -I tools/bssplan.py   (self-test on synthetic data)"""
FIRST = 20
PER_BUF = 25
BUCKETS = ('8', '4', 'even', '2', 'odd', '1')


def hashpjw(name):
    b = name.encode('latin-1')
    h = b[0]
    if len(b) > 1:
        h = ((h << 4) + b[1]) & 0xfff
        for c in b[2:]:
            h = (h << 4) + c
            h = (h ^ (h >> 12)) & 0xfff
    return h % 241


def bucket(size):
    if size % 8 == 0:
        return '8'
    if size % 4 == 0:
        return '4'
    if size % 2 == 1:
        return '1' if size == 1 else 'odd'
    return '2' if size == 2 else 'even'


def emitted(buffers, sizes):
    """The compiler's order for declared buffers (model check)."""
    out = []
    for bk in BUCKETS:
        for buf in reversed(buffers):
            names = [n for n in buf if n is not None and bucket(sizes[n]) == bk]
            # equal hashes: the later declaration first (seen on 10.6: 26 pairs in MOX.C)
            out += sorted(names, key=lambda n: (hashpjw(n), -names.index(n)))
    return out


def plan(items, first=FIRST, reserve_top=0):
    """Greedy from the top buffer (emitted first) down: each buffer takes, per bucket, the next ascending-hash
    segment of that bucket's queue, while there is room. Returns buffers lowest first (fillers = None)."""
    sizes = dict(items)
    queues = {bk: [n for n, s in items if bucket(s) == bk] for bk in BUCKETS}
    top_down = []
    while any(queues.values()):
        room = PER_BUF - (reserve_top if not top_down else 0)
        buf = []
        for bk in BUCKETS:
            q = queues[bk]
            while q and room > 0:
                if buf and any(bucket(sizes[m]) == bk for m in buf):
                    last = [m for m in buf if bucket(sizes[m]) == bk][-1]
                    if hashpjw(q[0]) < hashpjw(last):
                        break
                buf.append(q.pop(0))
                room -= 1
        # declare ties (equal hash) in reverse emission order: the compiler emits the later declaration first
        top_down.append(sorted(buf, key=lambda n: (hashpjw(n), -buf.index(n))))
    buffers = list(reversed(top_down))
    # the lowest buffer starts at handle `first`: only PER_BUF - first % PER_BUF slots there
    cap0 = PER_BUF - first % PER_BUF
    if len(buffers[0]) > cap0:
        raise SystemExit('lowest buffer has %d names, room for %d: move names up' % (len(buffers[0]), cap0))
    out = [buffers[0] + [None] * (cap0 - len(buffers[0])) if len(buffers) > 1 else buffers[0]]
    for k, b in enumerate(buffers[1:], 1):
        out.append(b + ([None] * (PER_BUF - len(b)) if k < len(buffers) - 1 else []))
    if emitted(out, sizes) != [n for n, s in items]:
        raise SystemExit('plan does not reproduce the order (ties / lowest-buffer overflow)')
    return out


def _selftest():
    import random
    random.seed(1)
    items = [('v%03d' % i, random.choice([1, 1, 2, 3, 4, 8, 6, 40])) for i in range(120)]
    sizes = dict(items)
    decl = [[n for n, s in items[i:i + 25]] for i in range(0, 120, 25)]
    target = emitted([['x'] * 0 + d for d in decl], sizes)
    bufs = plan([(n, sizes[n]) for n in target], first=0)
    print('self-test ok: %d buffers, %d fillers' % (len(bufs), sum(b.count(None) for b in bufs)))


if __name__ == '__main__':
    _selftest()
