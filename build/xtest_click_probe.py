import ctypes, time, subprocess
x11 = ctypes.CDLL("libX11.so.6")
xtst = ctypes.CDLL("libXtst.so.6")
x11.XOpenDisplay.restype = ctypes.c_void_p
dpy = x11.XOpenDisplay(b":0")
x11.XDefaultRootWindow.argtypes = [ctypes.c_void_p]
x11.XDefaultRootWindow.restype = ctypes.c_ulong
root = x11.XDefaultRootWindow(ctypes.c_void_p(dpy))
def where():
    r = ctypes.c_ulong(); c = ctypes.c_ulong()
    rr = ctypes.c_int(); wr = ctypes.c_int(); wx = ctypes.c_int(); wy = ctypes.c_int(); mask = ctypes.c_uint()
    x11.XQueryPointer(ctypes.c_void_p(dpy), ctypes.c_ulong(root), ctypes.byref(r), ctypes.byref(c), ctypes.byref(rr), ctypes.byref(wr), ctypes.byref(wx), ctypes.byref(wy), ctypes.byref(mask))
    return (rr.value, wr.value, c.value, hex(mask.value))
x11.XWarpPointer.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_ulong, ctypes.c_int, ctypes.c_int, ctypes.c_uint, ctypes.c_uint, ctypes.c_int, ctypes.c_int]
def warp(x, y):
    x11.XWarpPointer(ctypes.c_void_p(dpy), 0, ctypes.c_ulong(root), 0, 0, 0, 0, x, y)
    x11.XFlush(ctypes.c_void_p(dpy))
    x11.XSync(ctypes.c_void_p(dpy), 0)
    time.sleep(0.25)
def click():
    xtst.XTestFakeButtonEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint, ctypes.c_int, ctypes.c_ulong]
    xtst.XTestFakeButtonEvent(ctypes.c_void_p(dpy), 1, 1, 0)
    x11.XFlush(ctypes.c_void_p(dpy)); x11.XSync(ctypes.c_void_p(dpy), 0)
    time.sleep(0.06)
    xtst.XTestFakeButtonEvent(ctypes.c_void_p(dpy), 1, 0, 0)
    x11.XFlush(ctypes.c_void_p(dpy)); x11.XSync(ctypes.c_void_p(dpy), 0)
    time.sleep(0.4)
print("start:", where())
print("parking pids:", subprocess.run(["pgrep","-x","parking"], capture_output=True, text=True).stdout.split())
warp(1161, 684)
print("after warp to guide Next:", where())
