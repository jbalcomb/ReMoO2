"""Watcom debug information (format 3.0, at the end of the EXE) - modules, global symbols, address map.
Format: Open Watcom bld/watcom/h/wdbginfo.h (copy in ../ref/watcom_dbginfo/).
  python -I tools/wdbg.py ../game/official_131/ORION2.EXE [modules|globals|addrs|summary]"""
import struct
import sys


class Dbg:
    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        n = len(d)
        (sig, self.exe_major, self.exe_minor, self.obj_major, self.obj_minor, lang_size, seg_size,
         dbg_size) = struct.unpack_from('<HBBBBHHI', d, n - 14)
        assert sig == 0x8386, 'no Watcom debug info'
        self.start = n - dbg_size
        p = self.start
        self.langs = d[p:p + lang_size].split(b'\0')[:-1]
        p += lang_size
        self.segments = struct.unpack_from('<%dH' % (seg_size // 2), d, p)
        p += seg_size
        self.sec = p                                   # one section (no overlays)
        self.mod_off, self.gbl_off, self.addr_off, self.sec_size, self.sec_id = struct.unpack_from('<IIIIH', d, p)
        self.modules = self._modules()
        self.globals = self._globals()

    def name(self, p):
        n = self.d[p]
        return self.d[p + 1:p + 1 + n].decode('latin-1'), p + 1 + n

    def _modules(self):
        out = []
        p, end = self.sec + self.mod_off, self.sec + self.gbl_off
        while p < end:
            lang = struct.unpack_from('<H', self.d, p)[0]
            dm = [struct.unpack_from('<IH', self.d, p + 2 + 6 * k) for k in range(3)]
            nm, p = self.name(p + 20)
            out.append(dict(index=len(out), name=nm, lang=lang, locals=dm[0], types=dm[1], lines=dm[2]))
        return out

    def _globals(self):
        out = []
        p, end = self.sec + self.gbl_off, self.sec + self.addr_off
        while p < end:
            off, seg, mod, kind = struct.unpack_from('<IHHB', self.d, p)
            nm, p = self.name(p + 9)
            out.append(dict(name=nm, seg=seg, off=off, mod=mod, kind=kind))
        return out

    def addrs(self):
        """[(segment, offset, size, module index)] - the code / data ranges each module owns."""
        out = []
        p, end = self.sec + self.addr_off, self.sec + self.sec_size
        while p < end:
            off, seg, cnt = struct.unpack_from('<IHH', self.d, p)
            p += 8
            for _ in range(cnt & 0x7fff):
                size, mod = struct.unpack_from('<IH', self.d, p)
                out.append((seg, off, size, mod))
                off += size
                p += 6
        return out


def main():
    g = Dbg(sys.argv[1])
    what = sys.argv[2] if len(sys.argv) > 2 else 'summary'
    if what == 'modules':
        for m in g.modules:
            print('%4d %-40s locals %s types %s lines %s' % (m['index'], m['name'], m['locals'], m['types'], m['lines']))
    elif what == 'globals':
        for s in g.globals:
            print('%d:%08x %-6s mod %4d %s' % (s['seg'], s['off'], {1: 'static', 2: 'data', 4: 'code'}.get(
                s['kind'], s['kind']), s['mod'], s['name']))
    elif what == 'addrs':
        for seg, off, size, mod in g.addrs():
            print('%d:%08x %7d %s' % (seg, off, size, g.modules[mod]['name'] if mod < len(g.modules) else mod))
    else:
        print('format %d.%d (obj %d.%d) languages %s segments %s; debug %d bytes from %#x' % (
            g.exe_major, g.exe_minor, g.obj_major, g.obj_minor, g.langs, g.segments, len(g.d) - g.start, g.start))
        print('section: locals/types/lines %d bytes, modules %d bytes, globals %d bytes, addrs %d bytes' % (
            g.mod_off - 18, g.gbl_off - g.mod_off, g.addr_off - g.gbl_off, g.sec_size - g.addr_off))
        kinds = {}
        for s in g.globals:
            kinds[s['kind']] = kinds.get(s['kind'], 0) + 1
        print('modules %d; globals %d by kind %s' % (len(g.modules), len(g.globals), kinds))
        withl = sum(1 for m in g.modules if m['locals'][1])
        witht = sum(1 for m in g.modules if m['types'][1])
        withn = sum(1 for m in g.modules if m['lines'][1])
        print('modules with locals %d, types %d, line numbers %d' % (withl, witht, withn))
        a = g.addrs()
        code = sum(s for seg, o, s, m in a if seg == 1)
        print('address map: %d ranges, %d bytes in segment 1' % (len(a), code))


if __name__ == '__main__':
    main()
