"""Compare a relinked LE executable with the original's WLINK output (ORION2.EXE from the app stub at 0x26654,
without the appended Watcom debug info): stub, LE header field by field, object table, page map, loader /
fixup sections, data pages.   python -I tools/link_compare.py work/standin/standin.exe"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import le_info  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')


def section(d, le, h, a, b):
    return d[le + a:le + b]


def main():
    orig = open(os.path.join(ROOT, '..', 'game', 'official_131', 'ORION2.EXE'), 'rb').read()
    mz, le0 = le_info.find_le(orig)
    o = orig[mz:]
    n = open(sys.argv[1], 'rb').read()
    lo, ln = le_info.find_le(o)[1], le_info.find_le(n)[1]
    print('stub (bytes before the LE header): %s (%d vs %d)' % ('SAME' if o[:lo] == n[:ln] else 'DIFF', lo, ln))
    ho, hn = le_info.header(o, lo), le_info.header(n, ln)
    for k in ho:
        if ho[k] != hn[k]:
            print('  header %-20s orig %#x  ours %#x' % (k, ho[k], hn[k]))
    raw_o, raw_n = o[lo:lo + 0xc4], n[ln:ln + 0xc4]
    print('LE header bytes 0..0xc4: %s' % ('SAME' if raw_o == raw_n else 'DIFF at ' + str([i for i in range(0xc4) if raw_o[i] != raw_n[i]][:12])))
    parts = [('object table', 'object_table', 'page_map'), ('page map', 'page_map', 'resident_names'),
             ('resident names + entry', 'resident_names', 'fixup_page_table'),
             ('fixup page table', 'fixup_page_table', 'fixup_records'), ('fixup records', 'fixup_records', 'import_modules')]
    for label, a, b in parts:
        so, sn = section(o, lo, ho, ho[a], ho[b]), section(n, ln, hn, hn[a], hn[b])
        if so == sn:
            print('%-24s SAME (%d bytes)' % (label, len(so)))
        else:
            first = next((i for i in range(min(len(so), len(sn))) if so[i] != sn[i]), min(len(so), len(sn)))
            print('%-24s DIFF (%d vs %d bytes, first difference at +%#x)' % (label, len(so), len(sn), first))
    po = o[ho['data_pages']:ho['data_pages'] + (ho['num_pages'] - 1) * ho['page_size'] + ho['last_page_bytes']]
    pn = n[hn['data_pages']:hn['data_pages'] + (hn['num_pages'] - 1) * hn['page_size'] + hn['last_page_bytes']]
    if po == pn:
        print('data pages               SAME (%d bytes)' % len(po))
    else:
        diffs = [i for i in range(min(len(po), len(pn))) if po[i] != pn[i]]
        print('data pages               DIFF: %d vs %d bytes, %d bytes differ, first at page offset %s' % (
            len(po), len(pn), len(diffs), [hex(x) for x in diffs[:6]]))
    end_o = ho['data_pages'] + (ho['num_pages'] - 1) * ho['page_size'] + ho['last_page_bytes']
    end_n = hn['data_pages'] + (hn['num_pages'] - 1) * hn['page_size'] + hn['last_page_bytes']
    whole = o[:end_o] == n[:end_n]
    print('WHOLE LE FILE (stub .. last page): %s' % ('IDENTICAL' if whole else 'differs'))
    return 0 if whole else 1


if __name__ == '__main__':
    sys.exit(main())
