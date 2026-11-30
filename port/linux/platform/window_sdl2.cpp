// The window layer (platform.h) on SDL2: the game's window, its events, video modes, the cursor and the mouse, where
// osw.cpp has a Win32 window class, MainWndProc, DirectDraw's mode list and DirectInput's mouse.
//
// Keys are translated as osw.cpp's gtaTranslateKey translates Windows' virtual keys: the named keys to RsKeyCodes, and
// the rest to the character MapVirtualKey gives (an upper-case letter, a digit, the unshifted punctuation). The window
// has no GL context yet: the renderer (phase 2) asks for one (SDL_GL_* attributes for GLES 2.0, as Android's driver
// wants) and swaps in PortWindowSwap.
#include "platform.h"

#include <SDL.h>

#include <stdio.h>
#include <string.h>

#include "skeleton/skeleton.h"

namespace {

SDL_Window *window;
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
    return true;
}

void PortWindowShutdown() { SDL_Quit(); }

int PortWindowGetVideoModes(PortVideoMode *modes, int maxModes)
{
    int count = 0;
    int display = window ? SDL_GetWindowDisplayIndex(window) : 0;
    int total = SDL_GetNumDisplayModes(display);
    for (int i = 0; i < total && count < maxModes; i++) {
        SDL_DisplayMode mode;
        if (SDL_GetDisplayMode(display, i, &mode) != 0)
            continue;
        bool seen = false;
        for (int j = 0; j < count; j++)
            seen |= modes[j].width == mode.w && modes[j].height == mode.h;
        if (seen || mode.w < 640 || mode.h < 480)
            continue;
        modes[count].width = mode.w;
        modes[count].height = mode.h;
        modes[count].depth = 32;
        modes[count].fullScreen = true;
        modes[count].refreshRate = mode.refresh_rate;
        count++;
    }
    return count;
}

void *PortWindowCreate(const char *title, int width, int height, bool fullScreen)
{
    Uint32 flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_OPENGL | (fullScreen ? SDL_WINDOW_FULLSCREEN : 0);
    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, flags);
    if (!window)
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
    return window;
}

void PortWindowShow()
{
    if (window)
        SDL_ShowWindow(window);
}

void PortWindowDestroy()
{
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
    (void)vsync;  // the renderer's (phase 2): SDL_GL_SetSwapInterval and SDL_GL_SwapWindow on its context
}

void PortWindowMessageBox(bool error, const char *title, const char *text)
{
    fprintf(stderr, "%s: %s: %s\n", error ? "error" : "warning", title ? title : "", text ? text : "");
    SDL_ShowSimpleMessageBox(error ? SDL_MESSAGEBOX_ERROR : SDL_MESSAGEBOX_WARNING, title, text, window);
}

bool PortWindowIsHeadless() { return false; }
