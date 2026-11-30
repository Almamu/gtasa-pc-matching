// The window layer (platform.h) on SDL2: the game's window, its events, video modes, the cursor and the mouse, where
// osw.cpp has a Win32 window class, MainWndProc, DirectDraw's mode list and DirectInput's mouse.
//
// Keys are translated as osw.cpp's gtaTranslateKey translates Windows' virtual keys: the named keys to RsKeyCodes, and
// the rest to the character MapVirtualKey gives (an upper-case letter, a digit, the unshifted punctuation). The window
// is made for a GL ES 2.0 context with 24-bit depth and 8-bit stencil, as Android's driver wants (Android's Linux
// port, port/linux/platform/SDL.cpp, asks SDL for the same); the renderer creates it and swaps in PortWindowSwap.
#include "platform.h"

#include <SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "skeleton/skeleton.h"

namespace {

SDL_Window *window;
SDL_GLContext context;
bool windowFullScreen;
int wheelSinceRead;

int TranslateKey(const SDL_Keysym &key)
{
    switch (key.sym) {
    case SDLK_ESCAPE: return rsESC;
    case SDLK_F1: return rsF1;
    case SDLK_F2: return rsF2;
    case SDLK_F3: return rsF3;
    case SDLK_F4: return rsF4;
    case SDLK_F5: return rsF5;
    case SDLK_F6: return rsF6;
    case SDLK_F7: return rsF7;
    case SDLK_F8: return rsF8;
    case SDLK_F9: return rsF9;
    case SDLK_F10: return rsF10;
    case SDLK_F11: return rsF11;
    case SDLK_F12: return rsF12;
    case SDLK_INSERT: return rsINS;
    case SDLK_DELETE: return rsDEL;
    case SDLK_HOME: return rsHOME;
    case SDLK_END: return rsEND;
    case SDLK_PAGEUP: return rsPGUP;
    case SDLK_PAGEDOWN: return rsPGDN;
    case SDLK_UP: return rsUP;
    case SDLK_DOWN: return rsDOWN;
    case SDLK_LEFT: return rsLEFT;
    case SDLK_RIGHT: return rsRIGHT;
    case SDLK_KP_DIVIDE: return rsNUMPAD_FRW_SLASH;
    case SDLK_KP_MULTIPLY: return rsNUMPAD_STAR;
    case SDLK_KP_PLUS: return rsNUMPAD_PLUS_SIGN;
    case SDLK_KP_MINUS: return rsNUMPAD_MINUS;
    case SDLK_KP_PERIOD: return rsNUMPAD_DOT;
    case SDLK_KP_1: return rsNUMPAD_ONE;
    case SDLK_KP_2: return rsNUMPAD_TWO;
    case SDLK_KP_3: return rsNUMPAD_THREE;
    case SDLK_KP_4: return rsNUMPAD_FOUR;
    case SDLK_KP_5: return rsNUMPAD_FIVE;
    case SDLK_NUMLOCKCLEAR: return rsNUMLOCK;
    case SDLK_KP_6: return rsNUMPAD_SIX;
    case SDLK_KP_7: return rsNUMPAD_SEVEN;
    case SDLK_KP_8: return rsNUMPAD_EIGHT;
    case SDLK_KP_9: return rsNUMPAD_NINE;
    case SDLK_KP_0: return rsNUMPAD_ZERO;
    case SDLK_KP_ENTER: return rsNUMPAD_ENTER;
    case SDLK_SCROLLLOCK: return rsSCROLL_LOCK;
    case SDLK_PAUSE: return rsPAUSE_BREAK;
    case SDLK_BACKSPACE: return rsBACKSP;
    case SDLK_TAB: return rsTAB;
    case SDLK_CAPSLOCK: return rsCAPSLK;
    case SDLK_RETURN: return rsENTER;
    // the shift keys go through gtaTranslateShiftKey, as on Windows XP and later (osw.cpp's WM_KEYDOWN)
    case SDLK_LSHIFT: case SDLK_RSHIFT: return rsNULL;
    case SDLK_LCTRL: return rsLCTRL;
    case SDLK_RCTRL: return rsRCTRL;
    case SDLK_LALT: return rsLALT;
    case SDLK_RALT: return rsRALT;
    case SDLK_LGUI: return rsLEFT_WINDOW_KEY;
    case SDLK_RGUI: return rsRIGHT_WINDOW_KEY;
    case SDLK_APPLICATION: return rsRIGHT_CLICK_MENU;
    default:
        if (key.sym >= 'a' && key.sym <= 'z')
            return key.sym - 'a' + 'A';
        if (key.sym > 0 && key.sym < 255)
            return key.sym;
        return rsNULL;
    }
}

}  // namespace

bool PortWindowInitialise()
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return false;
    }
    if (getenv("GTASA_PORT_TRACE")) {
        SDL_version linked;
        SDL_GetVersion(&linked);
        fprintf(stderr, "SDL2: %d.%d.%d, video driver %s\n", linked.major, linked.minor, linked.patch,
                SDL_GetCurrentVideoDriver());
    }
    return true;
}

void PortWindowShutdown() { SDL_Quit(); }

namespace {

// the sizes PC's mode list offers on a Windows desktop (4:3, 5:4, 16:10 and the wide ones a D3D9 adapter lists), for
// displays that list fewer modes than that: Wayland and Xvfb give only the desktop's
const int standardSizes[][2] = {
    {640, 480},   {800, 600},   {1024, 768},  {1152, 864},  {1280, 720},  {1280, 768},  {1280, 800},
    {1280, 960},  {1280, 1024}, {1360, 768},  {1366, 768},  {1440, 900},  {1600, 900},  {1600, 1200},
    {1680, 1050}, {1920, 1080}, {1920, 1200}, {2560, 1440}, {2560, 1600}, {3840, 2160},
};

void AddMode(PortVideoMode *modes, int &count, int maxModes, int width, int height, int refreshRate)
{
    if (width < 640 || height < 480 || count >= maxModes)
        return;
    for (int i = 0; i < count; i++)
        if (modes[i].width == width && modes[i].height == height)
            return;
    // in a D3D9 adapter's order: by width, then height
    int at = count;
    while (at > 0 && (modes[at - 1].width > width || (modes[at - 1].width == width && modes[at - 1].height > height)))
        at--;
    for (int i = count; i > at; i--)
        modes[i] = modes[i - 1];
    modes[at].width = width;
    modes[at].height = height;
    modes[at].depth = 32;
    modes[at].fullScreen = true;
    modes[at].refreshRate = refreshRate;
    count++;
}

}  // namespace

// The display's own modes, and the standard sizes up to the desktop's. Every one is full-screen as on PC, where the
// game only offers exclusive modes; the window shows it on the desktop's full screen (SDL_WINDOW_FULLSCREEN_DESKTOP),
// with no mode change, and the renderer scales the game's back buffer to it. $GTASA_PORT_WINDOWED keeps it a window of
// the mode's size instead.
int PortWindowGetVideoModes(PortVideoMode *modes, int maxModes)
{
    int count = 0;
    int display = window ? SDL_GetWindowDisplayIndex(window) : 0;
    SDL_DisplayMode desktop;
    if (SDL_GetDesktopDisplayMode(display, &desktop) != 0) {
        fprintf(stderr, "SDL_GetDesktopDisplayMode: %s\n", SDL_GetError());
        desktop.w = 800;
        desktop.h = 600;
        desktop.refresh_rate = 60;
    }
    int total = SDL_GetNumDisplayModes(display);
    for (int i = 0; i < total; i++) {
        SDL_DisplayMode mode;
        if (SDL_GetDisplayMode(display, i, &mode) == 0)
            AddMode(modes, count, maxModes, mode.w, mode.h, mode.refresh_rate);
    }
    for (unsigned i = 0; i < sizeof(standardSizes) / sizeof(standardSizes[0]); i++)
        if (standardSizes[i][0] <= desktop.w && standardSizes[i][1] <= desktop.h)
            AddMode(modes, count, maxModes, standardSizes[i][0], standardSizes[i][1], desktop.refresh_rate);
    if (getenv("GTASA_PORT_TRACE")) {
        fprintf(stderr, "SDL2: desktop %dx%d, %d display modes; the game's:", desktop.w, desktop.h, total);
        for (int i = 0; i < count; i++)
            fprintf(stderr, " %dx%d", modes[i].width, modes[i].height);
        fprintf(stderr, "\n");
    }
    return count;
}

void *PortWindowCreate(const char *title, int width, int height, bool fullScreen)
{
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    Uint32 flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_OPENGL | (fullScreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, flags);
    if (!window)
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
    windowFullScreen = fullScreen;
    return window;
}

void PortWindowSetVideoMode(const PortVideoMode &mode)
{
    if (!window)
        return;
    bool fullScreen = mode.fullScreen && !getenv("GTASA_PORT_WINDOWED");
    if (!fullScreen) {
        if (windowFullScreen)
            SDL_SetWindowFullscreen(window, 0);
        SDL_SetWindowSize(window, mode.width, mode.height);
        SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    } else if (!windowFullScreen && SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP) != 0)
        fprintf(stderr, "SDL_SetWindowFullscreen: %s\n", SDL_GetError());
    windowFullScreen = fullScreen;
    if (getenv("GTASA_PORT_TRACE"))
        fprintf(stderr, "SDL2: mode %dx%d, %s\n", mode.width, mode.height, fullScreen ? "full screen" : "windowed");
}

void PortWindowShow()
{
    if (window)
        SDL_ShowWindow(window);
}

void PortWindowDestroy()
{
    if (context)
        SDL_GL_DeleteContext(context);
    context = NULL;
    if (window)
        SDL_DestroyWindow(window);
    window = NULL;
}

void PortWindowSetTitle(const char *title)
{
    if (window)
        SDL_SetWindowTitle(window, title);
}

bool PortWindowPollEvent(PortEvent *event)
{
    SDL_Event sdl;
    while (SDL_PollEvent(&sdl)) {
        memset(event, 0, sizeof(*event));
        switch (sdl.type) {
        case SDL_QUIT:
            event->type = PORT_EVENT_QUIT;
            return true;
        case SDL_WINDOWEVENT:
            switch (sdl.window.event) {
            case SDL_WINDOWEVENT_FOCUS_GAINED:
            case SDL_WINDOWEVENT_FOCUS_LOST:
                event->type = PORT_EVENT_FOCUS;
                event->down = sdl.window.event == SDL_WINDOWEVENT_FOCUS_GAINED;
                return true;
            case SDL_WINDOWEVENT_MINIMIZED:
            case SDL_WINDOWEVENT_RESTORED:
                event->type = PORT_EVENT_MINIMISED;
                event->down = sdl.window.event == SDL_WINDOWEVENT_MINIMIZED;
                return true;
            case SDL_WINDOWEVENT_SIZE_CHANGED:
                // full screen, the window is the desktop's size and the camera keeps the mode's
                if (windowFullScreen)
                    break;
                event->type = PORT_EVENT_RESIZE;
                event->x = sdl.window.data1;
                event->y = sdl.window.data2;
                return true;
            }
            break;
        case SDL_KEYDOWN:
        case SDL_KEYUP:
            if (sdl.key.repeat)
                break;
            event->type = PORT_EVENT_KEY;
            event->down = sdl.type == SDL_KEYDOWN;
            event->key = TranslateKey(sdl.key.keysym);
            return true;
        case SDL_MOUSEMOTION:
            event->type = PORT_EVENT_MOUSE_MOVE;
            event->x = sdl.motion.x;
            event->y = sdl.motion.y;
            return true;
        case SDL_MOUSEWHEEL:
            // DirectInput's lZ is in WHEEL_DELTA units (120 a notch)
            wheelSinceRead += sdl.wheel.y * 120;
            break;
        }
    }
    return false;
}

void PortWindowWarpMouse(int x, int y)
{
    if (window)
        SDL_WarpMouseInWindow(window, x, y);
}

void PortWindowShowCursor(bool show) { SDL_ShowCursor(show ? SDL_ENABLE : SDL_DISABLE); }

void PortWindowGetMouseState(PortMouseState *state)
{
    Uint32 buttons = SDL_GetRelativeMouseState(&state->dx, &state->dy);
    state->wheel = wheelSinceRead;
    wheelSinceRead = 0;
    memset(state->buttons, 0, sizeof(state->buttons));
    // DirectInput's order: left, right, middle, then the two X buttons
    state->buttons[0] = (buttons & SDL_BUTTON_LMASK) ? 0x80 : 0;
    state->buttons[1] = (buttons & SDL_BUTTON_RMASK) ? 0x80 : 0;
    state->buttons[2] = (buttons & SDL_BUTTON_MMASK) ? 0x80 : 0;
    state->buttons[3] = (buttons & SDL_BUTTON_X1MASK) ? 0x80 : 0;
    state->buttons[4] = (buttons & SDL_BUTTON_X2MASK) ? 0x80 : 0;
}

bool PortWindowIsShiftDown(bool right)
{
    const Uint8 *keys = SDL_GetKeyboardState(NULL);
    return keys[right ? SDL_SCANCODE_RSHIFT : SDL_SCANCODE_LSHIFT] != 0;
}

void PortWindowSwap(bool vsync)
{
    if (!context)
        return;
    static int interval = -2;
    if (interval != (vsync ? 1 : 0)) {
        interval = vsync ? 1 : 0;
        SDL_GL_SetSwapInterval(interval);
    }
    SDL_GL_SwapWindow(window);
}

bool PortWindowCreateGLContext()
{
    if (!window)
        return false;
    if (!context) {
        context = SDL_GL_CreateContext(window);
        if (!context) {
            fprintf(stderr, "SDL_GL_CreateContext: %s\n", SDL_GetError());
            return false;
        }
    }
    return true;
}

void PortWindowGLMakeCurrent(bool current)
{
    if (SDL_GL_MakeCurrent(window, current ? context : NULL) != 0)
        fprintf(stderr, "SDL_GL_MakeCurrent: %s\n", SDL_GetError());
}

void PortWindowGetDrawableSize(int *width, int *height)
{
    *width = *height = 0;
    if (window)
        SDL_GL_GetDrawableSize(window, width, height);
}

void *PortWindowGLGetProcAddress(const char *name) { return SDL_GL_GetProcAddress(name); }

void PortWindowMessageBox(bool error, const char *title, const char *text)
{
    fprintf(stderr, "%s: %s: %s\n", error ? "error" : "warning", title ? title : "", text ? text : "");
    SDL_ShowSimpleMessageBox(error ? SDL_MESSAGEBOX_ERROR : SDL_MESSAGEBOX_WARNING, title, text, window);
}

bool PortWindowIsHeadless() { return false; }
