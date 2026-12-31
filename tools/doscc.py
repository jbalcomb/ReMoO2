r"""Compile one engine module with the DOS-HOSTED Watcom 10.0a compiler (WATCOM\BINB\WCC386.EXE from the 10.0a CD,
run through WATCOM\BIN\W32RUN.EXE) inside DOSBox-X - for OQ8: the NT-hosted compiler normalizes every include path,
the original records F:\WLIBS\\wsimtex.h for three modules. DOSBox-X runs on a private Windows desktop (never shown,
cannot take focus; the Master of Magic harness method) and exits when the compile is done. On Linux it runs with
SDL's dummy video / audio drivers (no window) ; set DOSBOX_X to the program if it is not on the PATH.
Mounts: C: = work\dosc\c (c:\watcom\binb, bin, h), F: and E: = src (F:\WLIBS\...), G: = work\dosc\out.
SETUP (work/ is not in git): from WATCOM_C10A.ISO (in toolchain/dl/watcom100a.7z) extract WATCOM\BINB\WCC386.EXE to
work\dosc\c\watcom\binb, WATCOM\BIN\W32RUN.EXE + DOS4GW.EXE to work\dosc\c\watcom\bin, and copy
toolchain\watcom100a\H to work\dosc\c\watcom\h. DOSBox-X: masterofmagic\toolchain\dosbox-x (Release SDL2).
memsize 32 (W32RUN page-faults with 128 MB). Other compilers: DOSCC_PATH / DOSCC_WATCOM / DOSCC_INCLUDE (the
10.6 DOS-hosted BINW tree staged as work\dosc\c\w106: C:\W106\BINW, c:\w106, c:\w106\h), DOSCC_MEM = memsize,
DOSCC_ENV = extra 'K=V;K=V' SET lines (e.g. WCGMEMORY=2048: the code generator's memory budget in KB).
  python -I tools/doscc.py 'F:\WLIBS\allocate\swap.c' [CWD] [NAME] [OPTIONS]
     CWD / NAME: the DOS working directory and the source name passed (default: the module's directory and its
     file name); prints the compiler output; the object lands in work\dosc\out\<stem>.obj."""
import ntpath
import os
import shutil
import subprocess
import sys
import time

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
if os.name == 'nt':
    EXE = os.path.join(ROOT, '..', '..', 'masterofmagic', 'toolchain', 'dosbox-x', 'x', 'bin', 'x64', 'Release SDL2',
                       'dosbox-x.exe')
else:
    EXE = os.environ.get('DOSBOX_X') or shutil.which('dosbox-x') or 'dosbox-x'
DOSC = os.path.join(ROOT, 'work', 'dosc')
DESKTOP = 'MoO2DosCC'
OPTS = '-d2 -5r -zq -bt=dos'

if os.name == 'nt':
    import ctypes
    import ctypes.wintypes as wt
    u32 = ctypes.WinDLL('user32', use_last_error=True)
    k32 = ctypes.WinDLL('kernel32', use_last_error=True)
    u32.CreateDesktopW.restype = wt.HANDLE
    u32.OpenDesktopW.restype = wt.HANDLE
    GENERIC_ALL = 0x10000000

    class STARTUPINFOW(ctypes.Structure):
        _fields_ = [('cb', wt.DWORD), ('lpReserved', wt.LPWSTR), ('lpDesktop', wt.LPWSTR), ('lpTitle', wt.LPWSTR),
                ('dwX', wt.DWORD), ('dwY', wt.DWORD), ('dwXSize', wt.DWORD), ('dwYSize', wt.DWORD),
                ('dwXCountChars', wt.DWORD), ('dwYCountChars', wt.DWORD), ('dwFillAttribute', wt.DWORD),
                ('dwFlags', wt.DWORD), ('wShowWindow', wt.WORD), ('cbReserved2', wt.WORD),
                ('lpReserved2', ctypes.c_void_p), ('hStdInput', wt.HANDLE), ('hStdOutput', wt.HANDLE),
                ('hStdError', wt.HANDLE)]

    class PROCESS_INFORMATION(ctypes.Structure):
        _fields_ = [('hProcess', wt.HANDLE), ('hThread', wt.HANDLE), ('dwProcessId', wt.DWORD),
                    ('dwThreadId', wt.DWORD)]


def run_hidden(argv, cwd, timeout=120):
    if os.name != 'nt':                             # Linux: no window, no sound device
        env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
        try:
            subprocess.run(argv, cwd=cwd, env=env, timeout=timeout, stdin=subprocess.DEVNULL,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        except subprocess.TimeoutExpired:
            raise SystemExit('DOSBox-X did not finish in %d s (killed)' % timeout)
        return
    cmd = ' '.join('"%s"' % a if a == argv[0] or ' ' in a or a.endswith('.conf') else a for a in argv)
    h = u32.OpenDesktopW(DESKTOP, 0, False, GENERIC_ALL) or u32.CreateDesktopW(DESKTOP, None, None, 0, GENERIC_ALL,
                                                                                None)
    if not h:
        raise OSError('desktop: %d' % ctypes.get_last_error())
    si = STARTUPINFOW()
    si.cb = ctypes.sizeof(si)
    si.lpDesktop = DESKTOP
    pi = PROCESS_INFORMATION()
    if not k32.CreateProcessW(None, ctypes.create_unicode_buffer(cmd), None, None, False, 0, None, cwd,
                              ctypes.byref(si), ctypes.byref(pi)):
        raise OSError('CreateProcess: %d' % ctypes.get_last_error())
    r = k32.WaitForSingleObject(pi.hProcess, timeout * 1000)
    if r != 0:
        k32.TerminateProcess(pi.hProcess, 1)
        raise SystemExit('DOSBox-X did not finish in %d s (killed)' % timeout)
    k32.CloseHandle(pi.hProcess)
    k32.CloseHandle(pi.hThread)


def _ci(d, name):
    """d/name in any letter case (DOS writes SWAP.OBJ; a Linux mount is case-sensitive), or None."""
    if not os.path.isdir(d):
        return None
    return next((os.path.join(d, n) for n in os.listdir(d) if n.lower() == name.lower()), None)


def compile_dos(mod, cwd=None, name=None, opts=OPTS):
    stem = ntpath.splitext(ntpath.basename(mod))[0]   # module names are Windows paths: ntpath on any host
    cwd = cwd or ntpath.dirname(mod)
    name = name or ntpath.basename(mod)
    out = os.path.join(DOSC, 'out')
    os.makedirs(out, exist_ok=True)
    for f in (stem + '.obj', 'cc.txt', 'done.txt'):
        while _ci(out, f):
            os.remove(_ci(out, f))
    gcl = os.path.join(ROOT, 'src', 'gcl520')      # Greenleaf stand-in headers (c:\gcl520\h, the modem modules)
    if os.path.isdir(gcl):
        shutil.copytree(gcl, os.path.join(DOSC, 'c', 'gcl520'), dirs_exist_ok=True)
    conf = os.path.join(DOSC, 'doscc.conf')
    open(conf, 'w', newline='\r\n').write('\n'.join([
        '[sdl]', 'output=surface', '[dosbox]', 'memsize=' + os.environ.get('DOSCC_MEM', '32'), '[cpu]', 'core=dynamic', 'cycles=max', '[dos]',
        'lfn=false', '[autoexec]',
        'mount c "%s"' % os.path.join(DOSC, 'c'), 'mount f "%s"' % os.path.join(ROOT, 'src'),
        'mount e "%s"' % os.path.join(ROOT, 'src'), 'mount g "%s"' % out,
        'set PATH=' + os.environ.get('DOSCC_PATH', 'C:\\WATCOM\\BINB;C:\\WATCOM\\BIN'),
        'set WATCOM=' + os.environ.get('DOSCC_WATCOM', 'c:\\watcom'),
        'set INCLUDE=' + os.environ.get('DOSCC_INCLUDE', 'c:\\watcom\\h;c:\\gcl520\\h'),
    ] + ['set ' + kv for kv in os.environ.get('DOSCC_ENV', '').split(';') if kv] + [
        cwd[:2], 'cd %s' % (cwd[2:] or '\\'),
        'wcc386 %s -fo=G:\\%s.obj %s > G:\\cc.txt' % (opts, stem, name),
        'echo done > G:\\done.txt', 'exit', '']))
    if not os.path.isfile(EXE):
        raise SystemExit('DOSBox-X not found: %s' % EXE)
    run_hidden([EXE, '-conf', conf, '-nopromptfolder', '-fastlaunch', '-exit'], os.path.dirname(EXE))
    cc = _ci(out, 'cc.txt')
    txt = open(cc, encoding='latin-1').read() if cc else '(no compiler output)'
    return _ci(out, stem + '.obj'), txt


def main():
    mod = sys.argv[1]
    cwd = sys.argv[2] if len(sys.argv) > 2 else None
    name = sys.argv[3] if len(sys.argv) > 3 else None
    opts = sys.argv[4] if len(sys.argv) > 4 else OPTS
    t = time.time()
    obj, txt = compile_dos(mod, cwd, name, opts)
    print(txt.strip())
    print('object:', obj, '(%.1f s)' % (time.time() - t))


if __name__ == '__main__':
    main()
