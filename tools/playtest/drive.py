"""drive.py DISPLAY "STEPS": keys and clicks for the game window (640x480 shown at 192,200 of the virtual screen).
Steps: t (a key), enter, esc, @X,Y (left click there), wN (wait N seconds), =NAME (picture shots/NAME.png); 0.7 s between steps."""
import ctypes as C, subprocess, sys, time
X = C.CDLL('libX11.so.6'); T = C.CDLL('libXtst.so.6')
X.XOpenDisplay.restype = C.c_void_p; X.XStringToKeysym.restype = C.c_ulong; X.XKeysymToKeycode.restype = C.c_ubyte
d = C.c_void_p(X.XOpenDisplay((':%s' % sys.argv[1]).encode())); fl = lambda: X.XFlush(d)
def key(n):
    k = X.XKeysymToKeycode(d, C.c_ulong(X.XStringToKeysym({'enter': 'Return', 'esc': 'Escape'}.get(n, n).encode())))
    for v in (1, 0): T.XTestFakeKeyEvent(d, C.c_uint(k), v, C.c_ulong(0)); fl(); time.sleep(.08)
def click(x, y):
    T.XTestFakeMotionEvent(d, -1, 192 + x, 200 + y, C.c_ulong(0)); fl(); time.sleep(.35)
    for v in (1, 0): T.XTestFakeButtonEvent(d, 1, v, C.c_ulong(0)); fl(); time.sleep(.12)
for s in sys.argv[2].split():
    if s[0] == 'w' and s[1:].replace('.', '').isdigit(): time.sleep(float(s[1:])); continue
    if s[0] == '=':
        subprocess.run(['ffmpeg', '-loglevel', 'error', '-y', '-f', 'x11grab', '-video_size', '640x480', '-i', ':%s+192,200' % sys.argv[1], '-frames:v', '1', 'shots/%s-%s.png' % (sys.argv[3], s[1:])]); continue
    if s[0] == '@': click(*map(int, s[1:].split(',')))
    else: key(s)
    time.sleep(.7)
