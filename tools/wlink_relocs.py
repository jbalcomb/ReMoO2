"""WLINK 10.6's LE relocation lists (Open Watcom bld/wl/c/reloc.c, DoWriteReloc): each page's records are stored
in 512-byte blocks; a new block goes to the HEAD of the chain when the next record does not fit; the page is
written head first. So page list = blocks newest-first, each block in reading order. Record size = its LE bytes
(9 with a 32-bit target offset, 7 with a 16-bit one, more for source lists).
  simulate(read)  -> the page list WLINK writes for records read in that order
  invert(listed)  -> reading orders that produce the listed page (block boundaries obeying the fill rule)"""
BLOCK = 512


def size(rec):
    """rec = (source offsets tuple, target object, target offset) -> bytes of its LE record."""
    srcs, tobj, toff = rec
    n = 2 + (1 + 2 * len(srcs) if len(srcs) > 1 else 2)
    n += 2 if tobj > 255 else 1
    n += 4 if toff > 0xffff else 2
    return n


def simulate(read):
    blocks = [[]]
    left = BLOCK
    for r in read:
        s = size(r)
        if left < s:
            blocks.append([])
            left = BLOCK
        blocks[-1].append(r)
        left -= s
    return [r for b in reversed(blocks) for r in b]


def invert(listed, prefer=None):
    """All reading orders whose simulate() equals `listed` (block boundaries by dynamic programming from the end);
    `prefer(order)` ranks them (highest first)."""
    n = len(listed)
    sz = [size(r) for r in listed]
    pre = [0]
    for s in sz:
        pre.append(pre[-1] + s)
    sols = []

    def rec(end, blocks):                     # blocks so far (reading order), the remaining output is listed[:end]
        if end == 0:
            sols.append([r for b in blocks for r in b])
            return len(sols) > 64
        for start in range(end - 1, -1, -1):  # candidate block = listed[start:end] (read after the earlier ones)
            if pre[end] - pre[start] > BLOCK:
                break
            if blocks:                        # the previous (older) block must have been too full for this one's first
                prev = blocks[-1]
                if sum(size(r) for r in prev) + size(listed[start]) <= BLOCK:
                    continue
            if start == 0 or True:
                if rec(start, blocks + [listed[start:end]]):
                    return True
        return False
    rec(n, [])
    if prefer:
        sols.sort(key=prefer, reverse=True)
    return sols


def page_lists(exe_path):
    """{page (1-based): [(source va tuple, target object, target offset), ...]} of the original LE, in table order
    (source offsets made absolute: object base + page offset)."""
    import struct
    import le_info
    d = open(exe_path, 'rb').read()
    mz, le = le_info.find_le(d)
    h = le_info.header(d, le)
    objs = le_info.objects(d, le, h)
    page_va = {}
    for o in objs:
        for k in range(o['num_pages']):
            page_va[o['page_index'] + k] = o['base'] + k * h['page_size']
    fpt = le + h['fixup_page_table']
    r = le + h['fixup_records']
    out = {}
    for pg in range(1, h['num_pages'] + 1):
        a, b = struct.unpack_from('<II', d, fpt + 4 * (pg - 1))
        q, stop, lst = r + a, r + b, []
        while q < stop:
            src, flg = d[q], d[q + 1]; q += 2
            if src & 0x20:
                cnt = d[q]; q += 1; offs = None
            else:
                offs = [struct.unpack_from('<h', d, q)[0]]; q += 2
            tobj = struct.unpack_from('<H', d, q)[0] if flg & 0x40 else d[q]; q += 2 if flg & 0x40 else 1
            toff = struct.unpack_from('<I', d, q)[0] if flg & 0x10 else struct.unpack_from('<H', d, q)[0]
            q += 4 if flg & 0x10 else 2
            if offs is None:
                offs = list(struct.unpack_from('<%dh' % cnt, d, q)); q += 2 * cnt
            lst.append((tuple(page_va[pg] + s for s in offs), tobj, toff))
        out[pg] = lst
    return out


def reading_order(exe_path):
    """{source va: (page, index)} = the order WLINK read the relocations: address order where that reproduces the
    page list, otherwise the (unique) inverted order. Also returns the pages that needed inversion."""
    out, inverted = {}, []
    for pg, listed in page_lists(exe_path).items():
        order = sorted(listed, key=lambda r: r[0][0])
        if simulate(order) != listed:
            sols = invert(listed)
            if len(sols) != 1:
                raise SystemExit('page %d: %d reading orders' % (pg, len(sols)))
            order = sols[0]
            inverted.append(pg)
        for k, rec in enumerate(order):
            for s in rec[0]:
                out.setdefault(s, (pg, k))
    return out, inverted
