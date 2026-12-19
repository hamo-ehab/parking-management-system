import ctypes, time
x11 = ctypes.CDLL("libX11.so.6")
xtst = ctypes.CDLL("libXtst.so.6")
x11.XOpenDisplay.restype = ctypes.c_void_p
dpy = x11.XOpenDisplay(b":0")
print("dpy:", hex(dpy) if dpy else None)
root = x11.XDefaultRootWindow(ctypes.c_void_p(dpy))
x11.XDefaultRootWindow.argtypes = [ctypes.c_void_p]
x11.XDefaultRootWindow.restype = ctypes.c_ulong
root = x11.XDefaultRootWindow(ctypes.c_void_p(dpy))
print("root:", hex(root))
def where():
    r = ctypes.c_ulong(); c = ctypes.c_ulong()
    rr = ctypes.c_int(); wr = ctypes.c_int(); wx = ctypes.c_int(); wy = ctypes.c_int(); mask = ctypes.c_uint()
    x11.XQueryPointer(ctypes.c_void_p(dpy), ctypes.c_ulong(root), ctypes.byref(r), ctypes.byref(c), ctypes.byref(rr), ctypes.byref(wr), ctypes.byref(wx), ctypes.byref(wy), ctypes.byref(mask))
    return (rr.value, wr.value, c.value, hex(mask.value))
print("before:", where())
xtst.XTestFakeMotionEvent.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_ulong]
r = xtst.XTestFakeMotionEvent(ctypes.c_void_p(dpy), -1, 300, 300, 0)
x11.XFlush(ctypes.c_void_p(dpy))
time.sleep(0.3)
print("after XTestFakeMotionEvent rc=", r, "->", where())
x11.XWarpPointer.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_ulong, ctypes.c_int, ctypes.c_int, ctypes.c_uint, ctypes.c_uint, ctypes.c_int, ctypes.c_int]
x11.XWarpPointer(ctypes.c_void_p(dpy), 0, ctypes.c_ulong(root), 0, 0, 0, 0, 400, 350)
x11.XFlush(ctypes.c_void_p(dpy))
time.sleep(0.3)
print("after XWarpPointer ->", where())
