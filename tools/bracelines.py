r"""Line records of a module that the engine brief does not show: in practice the closing-brace lines that carry
their own record (the epilogue / a loop's jump). Draft each as '@N }' on its own line from the start
(fields.c needed 62 of them found only by modcheck).
  python -I tools/bracelines.py "E:\WLIBS\fonts\fonts.c" work/brief_fonts.txt"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import linediff  # noqa: E402


def main():
    mod, brief = sys.argv[1], sys.argv[2]
    shown = set()
    for l in open(brief, encoding='latin-1'):
        m = re.match(r'L(\d+)\s', l)
        if m:
            shown.add(int(m.group(1)))
    exe = os.path.join('..', 'game', 'official_131', 'ORION2.EXE')
    recs = [n for n, off in linediff.entries(exe, mod)]
    hidden = sorted(set(n for n in recs if n not in shown and n < 100000))
    print('%d records, %d lines not in the brief:' % (len(recs), len(hidden)))
    print(' '.join(str(n) for n in hidden))


if __name__ == '__main__':
    main()
