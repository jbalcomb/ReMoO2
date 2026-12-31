"""Minimal 32-bit OMF reader (Watcom .OBJ / .LIB): per module its name, code bytes, fixup mask and publics.
Used to compare library modules with the code linked into the game (tools/libmatch.py)."""
import struct

# fixup location type -> bytes it covers (OMF FIXUPP 'locat' field)
LOC_SIZE = {0: 1, 1: 2, 2: 2, 3: 4, 4: 1, 5: 2, 9: 4, 11: 6, 13: 4}


def index(b, p):
    """OMF index: 1 byte, or 2 bytes when the high bit is set."""
    if b[p] & 0x80:
        return ((b[p] & 0x7f) << 8) | b[p + 1], p + 2
    return b[p], p + 1


class Module:
    def __init__(self, name):
        self.name = name
        self.lnames = ['']
        self.segs = [None]            # segdef index -> (name, length, class)
        self.data = {}                # segdef index -> bytearray
        self.mask = {}                # segdef index -> bytearray (1 = byte set by a fixup)
        self.publics = []             # (name, segdef index, offset)
        self.align = {}               # segdef index -> OMF alignment code

    def code_segs(self):
        return [i for i, s in enumerate(self.segs) if s and s[2] == 'CODE']


def modules(blob):
    """Yield Module objects from an .OBJ or .LIB image."""
    p = 0
    m = None
    last = None                       # (segdef index, offset) of the latest LEDATA, for FIXUPP
    page = 0
    if blob[0] == 0xF0:               # library header: page size = record length + 3
        page = struct.unpack_from('<H', blob, 1)[0] + 3
        p = page
    while p + 3 <= len(blob):
        typ = blob[p]
        ln = struct.unpack_from('<H', blob, p + 1)[0]
        b = blob[p + 3:p + 3 + ln - 1]           # without checksum
        nxt = p + 3 + ln
        if typ == 0x80:                          # THEADR
            m = Module(b[1:1 + b[0]].decode('latin-1'))
        elif m is None:
            if typ == 0xF1:                      # library end / dictionary
                return
        elif typ == 0x96:                        # LNAMES
            q = 0
            while q < len(b):
                m.lnames.append(b[q + 1:q + 1 + b[q]].decode('latin-1'))
                q += 1 + b[q]
        elif typ in (0x98, 0x99):                # SEGDEF
            q = 1
            if (b[0] >> 5) == 0:                 # absolute segment: frame + offset
                q += 3
            if typ == 0x99:
                length = struct.unpack_from('<I', b, q)[0]; q += 4
            else:
                length = struct.unpack_from('<H', b, q)[0]; q += 2
            nm, q = index(b, q)
            cl, q = index(b, q)
            m.segs.append((m.lnames[nm], length, m.lnames[cl]))
            i = len(m.segs) - 1
            m.align[i] = b[0] >> 5               # OMF alignment: 1 byte, 2 word, 3 para, 4 page, 5 dword
            m.data[i] = bytearray(length)
            m.mask[i] = bytearray(length)
        elif typ in (0xA0, 0xA1):                # LEDATA
            seg, q = index(b, 0)
            if typ == 0xA1:
                off = struct.unpack_from('<I', b, q)[0]; q += 4
            else:
                off = struct.unpack_from('<H', b, q)[0]; q += 2
            chunk = b[q:]
            m.data[seg][off:off + len(chunk)] = chunk
            last = (seg, off)
        elif typ in (0x9C, 0x9D):                # FIXUPP: mark the bytes each fixup sets
            q = 0
            while q < len(b):
                if b[q] & 0x80:                  # FIXUP subrecord
                    locat = ((b[q] & 0x3f) << 8) | b[q + 1]
                    loc = (b[q] >> 2) & 0xf
                    where = locat & 0x3ff
                    fixdat = b[q + 2]
                    q += 3
                    if not fixdat & 0x80:        # frame given explicitly
                        if ((fixdat >> 4) & 7) < 3:
                            _, q = index(b, q)
                    if not fixdat & 0x08:        # target given explicitly
                        _, q = index(b, q)
                    if not fixdat & 0x04:        # target displacement
                        q += 4 if typ == 0x9D else 2
                    if last:
                        seg, off = last
                        for k in range(LOC_SIZE.get(loc, 4)):
                            if off + where + k < len(m.mask[seg]):
                                m.mask[seg][off + where + k] = 1
                else:                            # THREAD subrecord
                    method = (b[q] >> 2) & 7
                    q += 1
                    if not (b[q - 1] & 0x40 and method >= 3) and method < 4:
                        _, q = index(b, q)
        elif typ in (0x90, 0x91, 0xB6, 0xB7):    # PUBDEF, LPUBDEF (statics)
            grp, q = index(b, 0)
            seg, q = index(b, q)
            if seg == 0:
                q += 2
            while q < len(b):
                nm = b[q + 1:q + 1 + b[q]].decode('latin-1'); q += 1 + b[q]
                if typ in (0x91, 0xB7):
                    off = struct.unpack_from('<I', b, q)[0]; q += 4
                else:
                    off = struct.unpack_from('<H', b, q)[0]; q += 2
                _, q = index(b, q)               # type index
                m.publics.append((nm, seg, off))
        elif typ in (0x8A, 0x8B):                # MODEND
            yield m
            m = None
            last = None
            if page:                             # library: the next module starts on a page boundary
                nxt = (nxt + page - 1) // page * page
        p = nxt
