"""Post-process a WASM stand-in object for the debug block: THEADR = the original module name, placeholder symbol
names -> original linker names (PUBDEF / EXTDEF), statics -> LPUBDEF (local publics), plus the Watcom debug
COMENT ('D' version 1.3, language C) that compiled objects carry.
  patch(obj_bytes, module_name, rename {placeholder: name}, statics {placeholder}) -> new obj bytes"""
import struct


def records(b):
    p = 0
    while p < len(b):
        t = b[p]
        n = struct.unpack_from('<H', b, p + 1)[0]
        yield t, b[p + 3:p + 3 + n - 1]
        p += 3 + n


def rec(t, body):
    body = bytes(body)
    r = bytes([t]) + struct.pack('<H', len(body) + 1) + body
    return r + bytes([(-sum(r)) & 0xff])


def name(s):
    s = s.encode('latin-1')
    return bytes([len(s)]) + s


def index(b, p):
    if b[p] & 0x80:
        return ((b[p] & 0x7f) << 8) | b[p + 1], p + 2
    return b[p], p + 1


def patch(b, module_name, rename, statics, debug_comment=True, gorder=None, lines=None, dbgsegs=True):
    """gorder {placeholder: index}: public / local-public symbols are re-emitted one per record in that order
    (WLINK lists a module's debug globals in the order of its PUBDEF records)."""
    out = bytearray()
    pubs = []                                           # (order key, record type, head, entry)
    lnames_seen = ['']
    pub_at = None
    for t, body in records(b):
        if t == 0x80:                                   # THEADR
            out += rec(0x80, name(module_name))
            if debug_comment:                           # Watcom debug info version 1.3, language C
                out += rec(0x88, b'\x80\xfeD\x01\x03C')
            continue
        if t in (0x90, 0x91):                           # PUBDEF -> PUBDEF / LPUBDEF split
            grp, q = index(body, 0)
            seg, q = index(body, q)
            head = body[:q]
            if seg == 0:
                head = body[:q + 2]; q += 2
            pub, loc = bytearray(), bytearray()
            while q < len(body):
                nl = body[q]
                nm = body[q + 1:q + 1 + nl].decode('latin-1'); q += 1 + nl
                w = 4 if t == 0x91 else 2
                off = body[q:q + w]; q += w
                ti, q2 = index(body, q)
                tbytes = body[q:q2]; q = q2
                entry = name(rename.get(nm, nm)) + off + tbytes
                (loc if nm in statics else pub).extend(entry)
            if gorder is not None:
                q = len(head)
                while q < len(body):
                    nl = body[q]
                    nm = body[q + 1:q + 1 + nl].decode('latin-1'); q += 1 + nl
                    w = 4 if t == 0x91 else 2
                    off = body[q:q + w]; q += w
                    ti, q2 = index(body, q)
                    entry = name(rename.get(nm, nm)) + off + body[q:q2]; q = q2
                    pubs.append((gorder.get(nm, 1 << 30), t + (0x26 if nm in statics else 0), head, entry))
                if pub_at is None:
                    pub_at = len(out)
                continue
            if pub:
                out += rec(t, head + pub)
            if loc:
                out += rec(t + 0x26, head + loc)        # 0x90 -> 0xB6, 0x91 -> 0xB7
            continue
        if t in (0x98, 0x99) and dbgsegs:              # debug segments: private, as Watcom's compiler declares them
            q = 1 + (3 if (body[0] >> 5) == 0 else 0) + (4 if t == 0x99 else 2)
            nm, q = index(body, q)
            if lnames_seen[nm] in ('$$SYMBOLS', '$$TYPES'):
                body = bytes([0x20]) + body[1:]
            out += rec(t, body)
            continue
        if t == 0x96:
            q = 0
            while q < len(body):
                lnames_seen.append(body[q + 1:q + 1 + body[q]].decode('latin-1')); q += 1 + body[q]
        if t == 0x8C:                                   # EXTDEF: rename
            q, nb = 0, bytearray()
            while q < len(body):
                nl = body[q]
                nm = body[q + 1:q + 1 + nl].decode('latin-1'); q += 1 + nl
                ti, q2 = index(body, q)
                nb += name(rename.get(nm, nm)) + body[q:q2]; q = q2
            out += rec(0x8C, nb)
            continue
        out += rec(t, body)
    if pubs:
        block = b''.join(rec(rt, hd + en) for k, rt, hd, en in sorted(pubs, key=lambda x: x[0]))
        out[pub_at:pub_at] = block
    if lines:                                           # LINNUM32 records before MODEND
        out = bytearray(add_lines(bytes(out), lines))
    return bytes(out)


def add_lines(b, lines):
    """lines = [[segment name, [[line, offset in this object's piece], ...]], ...] -> one LINNUM32 record each
    (base group 0, base segment = that segment's SEGDEF index here), inserted before MODEND."""
    lnames, segidx = [''], {}
    out, tail = bytearray(), b''
    for t, body in records(b):
        if t == 0x96:
            q = 0
            while q < len(body):
                lnames.append(body[q + 1:q + 1 + body[q]].decode('latin-1')); q += 1 + body[q]
        elif t in (0x98, 0x99):
            q = 1 + (3 if (body[0] >> 5) == 0 else 0) + (4 if t == 0x99 else 2)
            nm, q = index(body, q)
            segidx[lnames[nm]] = len(segidx) + 1
        if t in (0x8A, 0x8B):
            tail = rec(t, body)
            continue
        out += rec(t, body)
    for seg, entries in lines:                          # one LINNUM32 record per original line segment
        si = segidx[seg]
        head = bytes([0]) + (bytes([si]) if si < 0x80 else bytes([0x80 | (si >> 8), si & 0xff]))
        out += rec(0x95, head + b''.join(struct.pack('<HI', ln, off) for ln, off in entries))
    return bytes(out) + tail
