// The window layer RWMBR's glue calls (port/linux/platform/platform.h's PortWindow*), in the clang-built Windows exe
// (#4688): the window is the one PC's osw.cpp makes (RwEngineOpen's displayID), and the GL context is WGL's on it.
//
// Windows has no GL ES. The GL ES 2 backend (rq/es2, glue/rwmbr_gl.cpp) draws on a desktop GL context instead, of the
// compatibility profile wglCreateContext gives: GL 4.1 and later take GLSL ES 1.00 shaders (#version 100, the
// ES2_compatibility of OpenGL 4.1's core) and have every GL ES 2 and 3.0 function the backend calls under the same
// name, which gl_win32.cpp (written by tools/modernrender.py) loads. Nothing of opengl32.dll or the pixel format
// functions is imported: they're looked up when the renderer is chosen, so a D3D9 start never loads them.
//
// The video modes are the desktop's (EnumDisplaySettings), each listed as a full-screen one as D3D9's are; a mode is
// shown in a window without borders over the whole monitor, the back buffer scaled to it (rwmbr_gl.cpp's swap), so
// the display's own mode never changes.
#include <windows.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../linux/platform/platform.h"

// ---- what platform.h declares for the Linux layer that the renderer's units read ----

bool portRateTrace;
unsigned long long portRateQueueWait;
unsigned portRateQueueFlushes, portRateQueueFinishes;

bool PortTakeScreenshotRequest(char *, unsigned) { return false; }
bool PortWindowIsHeadless() { return false; }
void PortWindowUseVulkan(bool) {}

namespace {

HWND window;
HDC deviceContext;
HGLRC context;
HMODULE openGL;

// opengl32.dll's and gdi32.dll's, looked up in PortWindowCreateGLContext
HGLRC(WINAPI *createContext)(HDC);
BOOL(WINAPI *deleteContext)(HGLRC);
BOOL(WINAPI *makeCurrent)(HDC, HGLRC);
PROC(WINAPI *getProcAddress)(LPCSTR);
int(WINAPI *choosePixelFormat)(HDC, const PIXELFORMATDESCRIPTOR *);
BOOL(WINAPI *setPixelFormat)(HDC, int, const PIXELFORMATDESCRIPTOR *);
BOOL(WINAPI *swapBuffers)(HDC);
BOOL(WINAPI *swapInterval)(int);  // WGL_EXT_swap_control's
int interval = -1;

template <typename Function>
bool Find(Function &function, HMODULE module, const char *name)
{
    function = (Function)GetProcAddress(module, name);
    return function != NULL;
}

}  // namespace

// From render_null.cpp's PortDeviceSystem, at RwEngineOpen: the window PC made, its displayID
void PortWindowSetHandle(void *handle) { window = (HWND)handle; }

// ---- video modes ----

int PortWindowGetVideoModes(PortVideoMode *modes, int maxModes)
{
    int count = 0;
    DEVMODEA mode;
    memset(&mode, 0, sizeof(mode));
    mode.dmSize = sizeof(mode);
    DEVMODEA desktop = mode;
    EnumDisplaySettingsA(NULL, ENUM_CURRENT_SETTINGS, &desktop);
    for (DWORD i = 0; count < maxModes && EnumDisplaySettingsA(NULL, i, &mode); i++) {
        if (mode.dmBitsPerPel != 32 || mode.dmPelsWidth < 640 || mode.dmPelsHeight < 480 ||
            mode.dmPelsWidth > desktop.dmPelsWidth || mode.dmPelsHeight > desktop.dmPelsHeight)
            continue;
        bool known = false;
        for (int j = 0; j < count; j++)
            if (modes[j].width == (int)mode.dmPelsWidth && modes[j].height == (int)mode.dmPelsHeight)
                known = true;
        if (known)
            continue;
        PortVideoMode &added = modes[count++];
        added.width = mode.dmPelsWidth;
        added.height = mode.dmPelsHeight;
        added.depth = 32;
        added.fullScreen = true;
        added.refreshRate = mode.dmDisplayFrequency;
    }
    // the desktop's own, when the list has nothing (a display driver that lists no modes)
    if (count == 0 && maxModes > 0) {
        modes[0].width = desktop.dmPelsWidth;
        modes[0].height = desktop.dmPelsHeight;
        modes[0].depth = 32;
        modes[0].fullScreen = true;
        modes[0].refreshRate = desktop.dmDisplayFrequency;
        count = 1;
    }
    // by width then height, as a D3D9 adapter lists them
    for (int i = 1; i < count; i++)
        for (int j = i; j > 0 && (modes[j].width < modes[j - 1].width ||
                                  (modes[j].width == modes[j - 1].width && modes[j].height < modes[j - 1].height));
             j--) {
            PortVideoMode swap = modes[j];
            modes[j] = modes[j - 1];
            modes[j - 1] = swap;
        }
    return count;
}

void PortWindowSetVideoMode(const PortVideoMode &mode)
{
    if (!window)
        return;
    if (mode.fullScreen) {
        // the monitor the window is on, covered by a window without borders
        MONITORINFO monitor;
        monitor.cbSize = sizeof(monitor);
        GetMonitorInfoA(MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY), &monitor);
        SetWindowLongA(window, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(window, HWND_TOP, monitor.rcMonitor.left, monitor.rcMonitor.top,
                     monitor.rcMonitor.right - monitor.rcMonitor.left, monitor.rcMonitor.bottom - monitor.rcMonitor.top,
                     SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    } else {
        RECT rect = {0, 0, mode.width, mode.height};
        DWORD style = WS_OVERLAPPEDWINDOW | WS_VISIBLE;
        AdjustWindowRect(&rect, style, FALSE);
        SetWindowLongA(window, GWL_STYLE, style);
        SetWindowPos(window, HWND_TOP, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                     SWP_NOMOVE | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    }
}

void PortWindowGetDrawableSize(int *width, int *height)
{
    RECT rect = {0, 0, 640, 480};
    if (window)
        GetClientRect(window, &rect);
    *width = rect.right - rect.left > 0 ? rect.right - rect.left : 1;
    *height = rect.bottom - rect.top > 0 ? rect.bottom - rect.top : 1;
}

// ---- the GL context ----

bool PortWindowCreateGLContext()
{
    if (context)
        return true;
    if (!window) {
        fprintf(stderr, "renderer: no window for the GL context\n");
        return false;
    }
    HMODULE gdi = GetModuleHandleA("gdi32.dll");
    openGL = LoadLibraryA("opengl32.dll");
    if (!gdi || !openGL || !Find(createContext, openGL, "wglCreateContext") ||
        !Find(deleteContext, openGL, "wglDeleteContext") || !Find(makeCurrent, openGL, "wglMakeCurrent") ||
        !Find(getProcAddress, openGL, "wglGetProcAddress") || !Find(choosePixelFormat, gdi, "ChoosePixelFormat") ||
        !Find(setPixelFormat, gdi, "SetPixelFormat") || !Find(swapBuffers, gdi, "SwapBuffers")) {
        fprintf(stderr, "renderer: no opengl32.dll\n");
        return false;
    }
    deviceContext = GetDC(window);
    PIXELFORMATDESCRIPTOR format;
    memset(&format, 0, sizeof(format));
    format.nSize = sizeof(format);
    format.nVersion = 1;
    format.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    format.iPixelType = PFD_TYPE_RGBA;
    format.cColorBits = 32;
    format.cAlphaBits = 8;
    format.cDepthBits = 24;
    format.cStencilBits = 8;
    format.iLayerType = PFD_MAIN_PLANE;
    int index = choosePixelFormat(deviceContext, &format);
    if (!index || !setPixelFormat(deviceContext, index, &format)) {
        fprintf(stderr, "renderer: no GL pixel format on the window\n");
        return false;
    }
    context = createContext(deviceContext);
    if (!context || !makeCurrent(deviceContext, context)) {
        fprintf(stderr, "renderer: no GL context\n");
        return false;
    }
    typedef const unsigned char *(WINAPI * GetStringFunction)(unsigned);
    GetStringFunction getString = (GetStringFunction)GetProcAddress(openGL, "glGetString");
    const char *version = getString ? (const char *)getString(0x1F02 /* GL_VERSION */) : NULL;
    // GLSL ES 1.00 and GL ES 3.0's functions: GL 4.1's ES2_compatibility, or the extension on an older one
    int major = version ? atoi(version) : 0;
    const char *dot = version ? strchr(version, '.') : NULL;
    int minor = dot ? atoi(dot + 1) : 0;
    if (major < 4 || (major == 4 && minor < 1)) {
        fprintf(stderr, "renderer: OpenGL %s: the GL ES shaders need OpenGL 4.1\n", version ? version : "?");
        makeCurrent(NULL, NULL);
        deleteContext(context);
        context = NULL;
        return false;
    }
    swapInterval = (BOOL(WINAPI *)(int))getProcAddress("wglSwapIntervalEXT");
    if (getenv("GTASA_PORT_TRACE"))
        fprintf(stderr, "renderer: WGL context, OpenGL %s\n", version);
    return true;
}

void PortWindowGLMakeCurrent(bool current)
{
    if (context)
        makeCurrent(current ? deviceContext : NULL, current ? context : NULL);
}

void *PortWindowGLGetProcAddress(const char *name)
{
    void *function = getProcAddress ? (void *)getProcAddress(name) : NULL;
    // wglGetProcAddress gives what's past GL 1.1 (and some drivers return 1, 2, 3 or -1 for none); GL 1.1's are
    // opengl32.dll's own exports
    if ((size_t)function <= 3 || function == (void *)-1)
        function = openGL ? (void *)GetProcAddress(openGL, name) : NULL;
    return function;
}

void PortWindowSwap(bool vsync)
{
    if (swapInterval && interval != (vsync ? 1 : 0)) {
        interval = vsync ? 1 : 0;
        swapInterval(interval);
    }
    swapBuffers(deviceContext);
}
