"""Compare the library modules linked into ORION2.EXE with the modules of a Watcom library: for every game module
the debug address map names (code segment 1), find the library module of the same name and compare its code bytes,
skipping the bytes its fixups set.   python -I tools/libmatch.py EXE LIB [LIB ...] [-v]"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import le_info  # noqa: E402
import omf32  # noqa: E402
import wdbg  # noqa: E402


def code_image(path):
    """Object 1 (code) of the LE image as bytes, page by page."""
    d = open(path, 'rb').read()
    mz, le = le_info.find_le(d)
    h = le_info.header(d, le)
    o = le_info.objects(d, le, h)[0]
    img = bytearray()
    for pg in range(o['page_index'], o['page_index'] + o['num_pages']):
        off, _ = le_info.page_file_offset(d, le, h, pg, mz)
        img += d[off:off + h['page_size']]
    return bytes(img[:o['vsize']])


def stem(name):
    return os.path.splitext(name.replace('\\', '/').rsplit('/', 1)[-1])[0].lower()


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('-')]
    verbose = '-v' in sys.argv
    exe, libs = args[0], args[1:]
    img = code_image(exe)
    g = wdbg.Dbg(exe)
    ranges = {}
    for seg, off, size, mod in g.addrs():
        if seg == 1:
            ranges.setdefault(mod, []).append((off, size))
    libmods = {}
    for lib in libs:
        for m in omf32.modules(open(lib, 'rb').read()):
            libmods.setdefault(stem(m.name), m)
    exact = close = differ = missing = 0
    for mod, rs in sorted(ranges.items()):
        name = g.modules[mod]['name']
        if ':' in name:                          # game / engine sources (have a drive letter): not library
            continue
        lm = libmods.get(stem(name))
        if lm is None:
            missing += 1
            if verbose:
                print('  -- %-14s not in the library' % name)
            continue
        # each code segment separately: the linker places a module's segments apart (cstrt386: BEGTEXT at the
        # start of the code object, _TEXT at the entry point); take the best-fitting range for each
        diff = n = 0
        for i in lm.code_segs():
            code, mask = bytes(lm.data[i]), lm.mask[i]
            if not code:
                continue
            fits = [sum(1 for k in range(len(code)) if not mask[k] and img[o + k] != code[k])
                    for o, s in rs if s >= len(code)]
            diff += min(fits) if fits else len(code)
            n += len(code)
        if diff == 0:
            exact += 1
            tag = 'SAME'
        elif diff * 20 < n:
            close += 1
            tag = 'close (%d of %d bytes differ)' % (diff, n)
        else:
            differ += 1
            tag = 'DIFFERENT (%d of %d bytes)' % (diff, n)
        if verbose or tag != 'SAME':
            print('  %-14s %s' % (name, tag))
    print('library modules: %d identical, %d close, %d different, %d not in %s' % (
        exact, close, differ, missing, ', '.join(os.path.basename(x) for x in libs)))


if __name__ == '__main__':
    main()
