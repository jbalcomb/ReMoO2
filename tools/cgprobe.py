"""Code-generation probe: compile a small C snippet with Watcom 10.6 at the game modules' options and print the
disassembly - for micro-experiments on register / stack-slot choices (trials/t55_slot_experiment.txt,
trials/t7_firepts_notes.txt).
  python -I tools/cgprobe.py SNIPPET.c [-O"options"]      (prints wdisasm output of the snippet's object)
Import use:  from cgprobe import disasm; text = disasm(c_source)"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import winhost  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
WAT = os.path.abspath(os.path.join(ROOT, '..', 'toolchain', 'watcom106'))
WORK = os.path.join(ROOT, 'work', 'cgprobe')


def disasm(source, opts='-oaxs -3r -zq -bt=dos'):
    os.makedirs(WORK, exist_ok=True)
    open(os.path.join(WORK, 'p.c'), 'w').write(source)
    env = dict(os.environ, WATCOM=winhost.winpath(WAT), PATH=os.path.join(WAT, 'binnt') + ';' + os.environ['PATH'],
               INCLUDE=winhost.winpath(os.path.join(WAT, 'h')))
    r = winhost.run([os.path.join(WAT, 'binnt', 'wcc386.exe')] + opts.split() + ['p.c', '-fo=p.obj'], cwd=WORK,
                       env=env, capture_output=True, text=True)
    if r.returncode:
        return r.stdout + r.stderr
    return winhost.run([os.path.join(WAT, 'binnt', 'wdisasm.exe'), 'p.obj'], cwd=WORK, env=env,
                          capture_output=True, text=True).stdout


if __name__ == '__main__':
    o = [a[2:] for a in sys.argv[2:] if a.startswith('-O')]
    print(disasm(open(sys.argv[1]).read(), *(o[:1])))
