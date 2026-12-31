"""Flatten ORION2.EXE's LE image: both objects at their link bases with every fixup applied, as one raw file for
Ghidra (base = object 1 base), plus a JSON map.   python -I tools/le_flat.py [EXE] [OUTDIR]
Output: OUTDIR/ORION2_FLAT.bin (0x10000 .. end of object 2), OUTDIR/ORION2_FLAT_map.json."""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import le_info  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')


def flatten(path):
    d = open(path, 'rb').read()
    mz, le = le_info.find_le(d)
    h = le_info.header(d, le)
    objs = le_info.objects(d, le, h)
    base0 = objs[0]['base']
    end = max(o['base'] + o['vsize'] for o in objs)
    img = bytearray(end - base0)
    page_va = {}                                      # logical page -> virtual address
    for o in objs:
        for k in range(o['num_pages']):
            pg = o['page_index'] + k
            off, flags = le_info.page_file_offset(d, le, h, pg, mz)
            assert flags == 0, 'iterated / zero pages not handled'
            size = h['page_size'] if pg < h['num_pages'] else h['last_page_bytes']
            size = min(size, o['vsize'] - k * h['page_size'])
            va = o['base'] + k * h['page_size']
            img[va - base0:va - base0 + size] = d[off:off + size]
            page_va[pg] = va
    fpt = le + h['fixup_page_table']
    recs = le + h['fixup_records']
    count = 0
    fixups = []                                   # (source va, target va, source type, page), in table order
    for pg in range(1, h['num_pages'] + 1):
        a, b = struct.unpack_from('<II', d, fpt + 4 * (pg - 1))
        q, stop = recs + a, recs + b
        while q < stop:
            src, flg = d[q], d[q + 1]
            q += 2
            if src & 0x20:
                cnt = d[q]; q += 1
                offs = None
            else:
                offs = [struct.unpack_from('<h', d, q)[0]]; q += 2
            assert flg & 3 == 0, 'only internal references expected'
            if flg & 0x40:
                tobj = struct.unpack_from('<H', d, q)[0]; q += 2
            else:
                tobj = d[q]; q += 1
            stype = src & 0xf
            if stype == 2:                            # 16-bit selector: no offset
                toff = 0
            elif flg & 0x10:
                toff = struct.unpack_from('<I', d, q)[0]; q += 4
            else:
                toff = struct.unpack_from('<H', d, q)[0]; q += 2
            add = 0
            if flg & 0x04:                            # additive value
                if flg & 0x20:
                    add = struct.unpack_from('<I', d, q)[0]; q += 4
                else:
                    add = struct.unpack_from('<H', d, q)[0]; q += 2
            if offs is None:
                offs = list(struct.unpack_from('<%dh' % cnt, d, q)); q += 2 * cnt
            target = objs[tobj - 1]['base'] + toff + add
            for so in offs:
                va = page_va[pg] + so
                i = va - base0
                if stype == 7:                        # 32-bit offset
                    struct.pack_into('<I', img, i, target & 0xffffffff)
                elif stype == 8:                      # 32-bit self-relative
                    struct.pack_into('<i', img, i, target - (va + 4))
                else:
                    raise SystemExit('fixup source type %d at %#x not handled' % (stype, va))
                fixups.append((va, target, stype, pg))
                count += 1
    info = dict(exe=os.path.basename(path), base=base0, size=len(img), entry=objs[h['eip_object'] - 1]['base'] + h['eip'],
                stack=objs[h['esp_object'] - 1]['base'] + h['esp'], fixups=count,
                objects=[dict(n=o['n'], base=o['base'], vsize=o['vsize'], code=bool(o['flags'] & 4)) for o in objs])
    info['fixup_list'] = fixups
    return img, info


def main():
    exe = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE')
    out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, 'work', 'flat')
    os.makedirs(out, exist_ok=True)
    img, info = flatten(exe)
    info.pop('fixup_list')
    open(os.path.join(out, 'ORION2_FLAT.bin'), 'wb').write(img)
    json.dump(info, open(os.path.join(out, 'ORION2_FLAT_map.json'), 'w'), indent=1)
    print(json.dumps(info))


if __name__ == '__main__':
    main()
