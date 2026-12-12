"""A hidden window of the game programs' class (BlackLoaderWindow, d3d/host.cpp), so the launcher takes the game as running
(save_actions.cpp game_running): tools/launcher_busy.ps1. Usage: python -I tools/fake_game_window.py <seconds>"""
import ctypes
import ctypes.wintypes as wt
import sys
import time

u = ctypes.windll.user32
k = ctypes.windll.kernel32
WNDPROC = ctypes.WINFUNCTYPE(ctypes.c_ssize_t, wt.HWND, wt.UINT, wt.WPARAM, wt.LPARAM)
u.DefWindowProcW.restype = ctypes.c_ssize_t
u.DefWindowProcW.argtypes = [wt.HWND, wt.UINT, wt.WPARAM, wt.LPARAM]
u.CreateWindowExW.restype = wt.HWND
u.CreateWindowExW.argtypes = [wt.DWORD, wt.LPCWSTR, wt.LPCWSTR, wt.DWORD, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_int,
                              wt.HWND, wt.HMENU, wt.HINSTANCE, wt.LPVOID]
k.GetModuleHandleW.restype = wt.HMODULE


class WNDCLASSW(ctypes.Structure):
    _fields_ = [('style', wt.UINT), ('proc', WNDPROC), ('cls', ctypes.c_int), ('wnd', ctypes.c_int), ('inst', wt.HINSTANCE),
                ('icon', wt.HICON), ('cursor', wt.HANDLE), ('brush', wt.HBRUSH), ('menu', wt.LPCWSTR), ('name', wt.LPCWSTR)]


proc = WNDPROC(lambda h, m, w, l: u.DefWindowProcW(h, m, w, l))
wc = WNDCLASSW(0, proc, 0, 0, k.GetModuleHandleW(None), None, None, None, None, 'BlackLoaderWindow')
if not u.RegisterClassW(ctypes.byref(wc)):
    sys.exit('RegisterClassW failed')
h = u.CreateWindowExW(0, 'BlackLoaderWindow', 'fake game', 0, 0, 0, 10, 10, None, None, wc.inst, None)
if not h:
    sys.exit('CreateWindowExW failed')
print('window', h, flush=True)
time.sleep(float(sys.argv[1]) if len(sys.argv) > 1 else 30)
