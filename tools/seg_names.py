"""Real segment names for the stand-in segments: for each synthetic segment (BEGTEXT, C01.., D00.., B.., STACK) of
tools/standin.py, the Watcom library modules contributing to it and the name/class of their OBJ segment of the
same size.   python -I tools/seg_names.py"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import libmatch  # noqa: E402
import omf32  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
W = os.path.join(ROOT, '..', 'toolchain', 'watcom106', 'LIB386')
lib = {}
for f in (os.path.join('DOS', 'CLIB3R.LIB'), 'MATH387R.LIB', 'MATH3R.LIB', 'PLIB3R.LIB'):
    for m in omf32.modules(open(os.path.join(W, f), 'rb').read()):
        lib.setdefault(libmatch.stem(m.name), m)
votes = collections.defaultdict(collections.Counter)
for fn in sorted(os.listdir(os.path.join(ROOT, 'work', 'standin'))):
    if not fn.endswith('.asm'):
        continue
    txt = open(os.path.join(ROOT, 'work', 'standin', fn)).read()
    mname = txt.split('\n', 1)[0].replace('; stand-in for ', '').split(' (')[0]
    lm = lib.get(libmatch.stem(mname))
    if not lm:
        continue
    for seg, body in re.findall(r"^(\w+) segment byte \w+ use32 '\w+'\n(.*?)^\1 ends", txt, re.S | re.M):
        if seg.startswith('$$'):
            continue
        n = sum(len(x.split(',')) for x in re.findall(r'^\s+db (.*)$', body, re.M))
        n += 4 * len(re.findall(r'^\s+dd ', body, re.M))
        n += sum(int(x) for x in re.findall(r'^\s+db (\d+) dup', body, re.M))
        cand = [s[0] + '/' + s[2] for s in lm.segs[1:] if s and s[1] == n]
        if cand:
            votes[seg][cand[0]] += 1
for seg in sorted(votes):
    print('%-8s %s' % (seg, votes[seg].most_common(4)))
