"""LE (linear executable) census of a DOS/4GW-bound Watcom program: stub chain, LE header, object table, page map,
fixup totals, entry / name tables, debug-info pointer.   python -I tools/le_info.py ../game/official_131/ORION2.EXE"""
import re
import struct
import sys


def find_le(d):
    """(mz_offset, le_offset) of the application image: the MZ whose e_lfanew points at an 'LE' signature."""
    for m in re.finditer(rb'MZ', d):
        o = m.start()
        if o + 0x40 > len(d):
            break
        lfa = struct.unpack_from('<I', d, o + 0x3c)[0]
        if 0 < lfa < 0x100000 and d[o + lfa:o + lfa + 2] == b'LE':
            return o, o + lfa
    raise SystemExit('no LE image')


HDR = [  # (offset, name) of the u32 / u16 fields used below
    (0x08, 'cpu', 'H'), (0x0a, 'os', 'H'), (0x0c, 'module_version', 'I'), (0x10, 'module_flags', 'I'),
    (0x14, 'num_pages', 'I'), (0x18, 'eip_object', 'I'), (0x1c, 'eip', 'I'), (0x20, 'esp_object', 'I'),
    (0x24, 'esp', 'I'), (0x28, 'page_size', 'I'), (0x2c, 'last_page_bytes', 'I'), (0x30, 'fixup_size', 'I'),
    (0x38, 'loader_size', 'I'), (0x40, 'object_table', 'I'), (0x44, 'num_objects', 'I'),
    (0x48, 'page_map', 'I'), (0x50, 'resource_table', 'I'), (0x54, 'num_resources', 'I'),
    (0x58, 'resident_names', 'I'), (0x5c, 'entry_table', 'I'), (0x68, 'fixup_page_table', 'I'),
    (0x6c, 'fixup_records', 'I'), (0x70, 'import_modules', 'I'), (0x74, 'num_import_modules', 'I'),
    (0x80, 'data_pages', 'I'), (0x84, 'num_preload_pages', 'I'), (0x88, 'nonresident_names', 'I'),
    (0x8c, 'nonresident_len', 'I'), (0x94, 'auto_data_object', 'I'), (0x98, 'debug_info', 'I'),
    (0x9c, 'debug_len', 'I'),
]


def header(d, le):
    return {n: struct.unpack_from('<' + t, d, le + o)[0] for o, n, t in HDR}


def objects(d, le, h):
    out = []
    for i in range(h['num_objects']):
        vsize, base, flags, pidx, npages, _ = struct.unpack_from('<6I', d, le + h['object_table'] + 24 * i)
        out.append(dict(n=i + 1, vsize=vsize, base=base, flags=flags, page_index=pidx, num_pages=npages))
    return out


def page_file_offset(d, le, h, page, mz=0):
    """File offset of logical page `page` (1-based). LE page map entry: 3-byte big-endian page number + flags.
    data_pages counts from the application's own MZ stub `mz` (the DOS/4GW binder puts its loader in front)."""
    e = d[le + h['page_map'] + 4 * (page - 1):le + h['page_map'] + 4 * page]
    num = (e[0] << 16) | (e[1] << 8) | e[2]
    return mz + h['data_pages'] + (num - 1) * h['page_size'], e[3]


def names(d, off, limit=None):
    out = []
    while off < len(d) and d[off] and (limit is None or len(out) < limit):
        n = d[off]
        out.append((d[off + 1:off + 1 + n].decode('latin-1'), struct.unpack_from('<H', d, off + 1 + n)[0]))
        off += n + 3
    return out


def fixup_count(d, le, h):
    """Number of fixup records over all pages (only counts; source / target kinds tallied)."""
    fpt = le + h['fixup_page_table']
    recs = le + h['fixup_records']
    total = 0
    kinds = {}
    for p in range(h['num_pages']):
        a, b = struct.unpack_from('<II', d, fpt + 4 * p)
        q = recs + a
        end = recs + b
        while q < end:
            src, flg = d[q], d[q + 1]
            q += 2
            if src & 0x20:
                cnt = d[q]; q += 1
            else:
                cnt = 0; q += 2
            tgt = flg & 3
            kinds[(src & 0xf, tgt)] = kinds.get((src & 0xf, tgt), 0) + 1
            if tgt == 0:                      # internal reference
                q += 2 if flg & 0x40 else 1   # object number
                if (src & 0xf) != 2:          # not a 16-bit selector fixup: target offset
                    q += 4 if flg & 0x10 else 2
            else:
                raise SystemExit('import fixups not handled (kind %d)' % tgt)
            if src & 0x20:
                q += 2 * cnt
                total += cnt
            else:
                total += 1
    return total, kinds


def main():
    d = open(sys.argv[1], 'rb').read()
    mz, le = find_le(d)
    h = header(d, le)
    print('file %d bytes; app MZ stub at %#x, LE header at %#x' % (len(d), mz, le))
    for k, v in h.items():
        print('  %-20s %#x (%d)' % (k, v, v))
    print('objects:')
    for o in objects(d, le, h):
        off, fl = page_file_offset(d, le, h, o['page_index'], mz) if o['num_pages'] else (0, 0)
        kind = ('CODE' if o['flags'] & 4 else 'DATA') + (' 32bit' if o['flags'] & 0x2000 else ' 16bit')
        print('  obj %d base %#010x vsize %#9x (%8d) flags %#06x %-11s pages %d..%d file %#x' % (
            o['n'], o['base'], o['vsize'], o['vsize'], o['flags'], kind, o['page_index'],
            o['page_index'] + o['num_pages'] - 1, off))
    print('resident names:', names(d, le + h['resident_names'], 20))
    if h['nonresident_names']:
        print('nonresident names:', names(d, h['nonresident_names'], 20))
    n, kinds = fixup_count(d, le, h)
    print('fixup records: %d  by (source type, target kind): %s' % (n, sorted(kinds.items())))
    end = mz + h['data_pages'] + (h['num_pages'] - 1) * h['page_size'] + h['last_page_bytes']
    print('pages end at %#x; file ends %#x' % (end, len(d)))
    if d[-14:-12] == bytes((0x86, 0x83)):                       # Watcom debug master header (signature 0x8386) at the end
        size = struct.unpack_from('<I', d, len(d) - 4)[0]
        print('Watcom debug info: %d bytes from %#x (format %d.%d, object %d.%d)%s' % (
            size, len(d) - size, d[-12], d[-11], d[-10], d[-9],
            ' - starts right after the pages' if len(d) - size == end else ''))


if __name__ == '__main__':
    main()
