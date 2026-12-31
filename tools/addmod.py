"""Append a module's debug name to src/RECOVERED.txt (no shell escaping of the backslashes; skips duplicates).
  python -I tools/addmod.py "D:\\MOX\\OTHERS\\ESCROLL.C" """
import os
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
p = os.path.join(ROOT, 'src', 'RECOVERED.txt')
name = sys.argv[1]
lines = open(p).read().splitlines()
if name.upper() in (l.strip().upper() for l in lines):
    print('already listed:', name)
else:
    with open(p, 'a', newline='\n') as f:
        f.write(name + '\n')
    print('added:', name)
