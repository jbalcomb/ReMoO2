"""Patch every assembled stand-in object (tools/omf_patch.py): original module name, original symbol names,
statics as local publics, Watcom debug COMENT.   python -I tools/standin_patch.py"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf_patch  # noqa: E402

D = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'work', 'standin')
names = json.load(open(os.path.join(D, 'names.json')))
statics = set(names['statics'])
linked = {l.split()[1][:-4] for l in open(os.path.join(D, 'link.lnk')) if l.startswith('file ') and
          not l.split()[1].startswith('..') and l.split()[1] != 'order.obj'}       # the stand-ins actually linked (recovered modules excluded)
if not linked <= set(names['modules']):
    sys.exit('standin_patch.py: linked stand-ins without names: %s' % sorted(linked - set(names['modules'])))
n = 0
for stem, mod in names['modules'].items():
    if stem not in linked:
        continue
    p = os.path.join(D, stem + '.obj')
    b = open(p, 'rb').read()
    open(p, 'wb').write(omf_patch.patch(b, mod, names['rename'], statics, gorder=names.get('gorder'),
                                        lines=names.get('lines', {}).get(stem)))
    n += 1
print('patched %d objects' % n)
