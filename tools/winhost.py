"""Run the Windows-hosted Watcom tools (WCC386, WASM, WLINK, WLIB, WDISASM) on the host: directly on Windows, through
Wine on Linux. The Linux side uses the project's own Wine prefix (default: ../wineprefix beside the repo, override
with MOO2_WINEPREFIX), where the drive letters of the original engine build are permanent drive mappings instead of
the Windows build's SUBST drives and junction:
  C:\\watcom -> toolchain/watcom100a (symlink inside drive_c)      E:, F:, L: -> src/
The tools see the same Windows paths as on Windows (F:\\WLIBS\\special\\random.c, c:\\watcom\\h\\time.h), so the paths
recorded in the objects' debug info are unchanged.
  python tools/winhost.py setup     create / check the prefix and the drive mappings (Linux)
  python tools/winhost.py check     check only (exit 1 if anything is missing or points elsewhere)"""
import os
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
IS_WIN = os.name == 'nt'
PREFIX = os.path.abspath(os.environ.get('MOO2_WINEPREFIX') or os.path.join(ROOT, '..', 'wineprefix'))
SRC = os.path.join(ROOT, 'src')
WATCOM100A = os.path.realpath(os.path.join(ROOT, '..', 'toolchain', 'watcom100a'))
DRIVES = {'e:': SRC, 'f:': SRC, 'l:': SRC}       # the engine build's drives (L: for l:\simtex\wsimtex.h)
# environment variables never passed from a script's env dict to Wine: Wine sets these for the Windows side itself
_WINE_OWNED = {'PATH', 'SYSTEMROOT', 'TEMP', 'TMP', 'COMSPEC', 'WINDIR'}


def winpath(p):
    """A host path as the Windows tools see it (Linux: Wine's Z: drive = /)."""
    p = os.path.abspath(p)
    return p if IS_WIN else 'Z:' + p.replace('/', '\\')


def is_winpath(p):
    return len(p) >= 2 and p[1] == ':' and p[0].isalpha()


def hostpath(p):
    """A Windows path (F:\\WLIBS\\allocate, Z:\\home\\...) as a host path. Linux: through the prefix's dosdevices
    links, matching each component case-insensitively as Windows does."""
    if IS_WIN or not is_winpath(p):
        return p
    base = os.path.realpath(os.path.join(PREFIX, 'dosdevices', p[:2].lower()))
    for part in [x for x in p[2:].replace('/', '\\').split('\\') if x]:
        hit = os.path.join(base, part)
        if not os.path.exists(hit) and os.path.isdir(base):
            hit = next((os.path.join(base, n) for n in os.listdir(base) if n.lower() == part.lower()), hit)
        base = hit
    return base


def wine_env(env=None):
    """The environment for a Wine run: the host's (Wine needs HOME, USER, ...) minus anything that could add
    compiler options or headers, plus the script's variables (Windows values pass through unchanged)."""
    e = {k: v for k, v in os.environ.items()
         if k.upper() not in ('WATCOM', 'INCLUDE', 'LIB', 'WCC386', 'WCL386', 'WLINK_LNK', 'WINEPATH')}
    for k, v in (env or {}).items():
        if k.upper() not in _WINE_OWNED:
            e[k] = v
    e.update(WINEPREFIX=PREFIX, WINEDEBUG='-all', WINEDLLOVERRIDES='mscoree,mshtml=')
    return e


def run(cmd, env=None, cwd=None, **kw):
    """subprocess.run for a Windows program. cmd[0] may be a host path or a Windows path (c:\\watcom\\binnt\\...);
    cwd may be a Windows path (F:\\WLIBS\\allocate). Same keyword arguments as subprocess.run."""
    if IS_WIN:
        return subprocess.run(cmd, env=env, cwd=cwd, **kw)
    if not os.path.isdir(os.path.join(PREFIX, 'dosdevices')):
        raise SystemExit('Wine prefix %s missing: python tools/winhost.py setup' % PREFIX)
    if cwd and is_winpath(cwd):
        # E:, F: and L: all map to src/, and Wine names a Unix working directory by the FIRST drive that maps to it
        # (E:) - the engine modules' debug info records their build drive (F:\WLIBS\..., E:\WLIBS\fonts\...), so
        # set the Windows current directory explicitly: cmd /c "cd /d F:\WLIBS\sound && wcc386 ...".
        bad = [a for a in [cwd] + list(cmd) if any(c in a for c in '"&|<>^%')]
        if bad:
            raise SystemExit('winhost.run: cannot pass %r through cmd /c' % bad[0])
        line = 'cd /d %s && %s' % (cwd, ' '.join('"%s"' % a if ' ' in a else a for a in cmd))
        return subprocess.run(['wine', 'cmd', '/c', line], env=wine_env(env), cwd=hostpath(cwd), **kw)
    return subprocess.run(['wine'] + list(cmd), env=wine_env(env), cwd=hostpath(cwd) if cwd else None, **kw)


def _links():
    """(link path, wanted target) for every mapping the engine build needs."""
    out = [(os.path.join(PREFIX, 'drive_c', 'watcom'), WATCOM100A)]
    out += [(os.path.join(PREFIX, 'dosdevices', d), t) for d, t in DRIVES.items()]
    return out


def check():
    """Problems with the prefix / mappings ([] = ready). On Windows: c:\\watcom must be the junction."""
    if IS_WIN:
        ok = os.path.realpath('c:\\watcom').lower() == WATCOM100A.lower()
        return [] if ok else ['c:\\watcom must be a junction to %s (mklink /J)' % WATCOM100A]
    bad = []
    if not os.path.isdir(os.path.join(PREFIX, 'drive_c')):
        return ['Wine prefix %s missing (python tools/winhost.py setup)' % PREFIX]
    for link, want in _links():
        if not os.path.islink(link):
            bad.append('%s is not a link to %s' % (link, want))
        elif os.path.realpath(link) != os.path.realpath(want):
            bad.append('%s points to %s, not %s' % (link, os.path.realpath(link), want))
    return bad


def setup():
    if IS_WIN:
        raise SystemExit('setup is for Linux; on Windows: subst (build_src.py) + mklink /J C:\\watcom')
    if not os.path.isdir(os.path.join(PREFIX, 'drive_c')):
        subprocess.run(['wineboot', '-i'], env=wine_env(), check=True,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    for link, want in _links():
        if os.path.lexists(link):
            if os.path.realpath(link) != os.path.realpath(want):
                raise SystemExit('%s exists and points to %s - not touching it' % (link, os.path.realpath(link)))
            continue
        os.symlink(want, link)
        print('linked', link, '->', want)


if __name__ == '__main__':
    what = sys.argv[1] if len(sys.argv) > 1 else 'check'
    if what == 'setup':
        setup()
    problems = check()
    for p in problems:
        print('winhost:', p)
    if not problems:
        print('winhost: ready' + ('' if IS_WIN else ' (Wine prefix %s)' % PREFIX))
    sys.exit(1 if problems else 0)
