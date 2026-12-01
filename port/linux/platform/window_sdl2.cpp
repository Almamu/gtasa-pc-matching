// The window layer (platform.h) on SDL2: the game's window, its events, video modes, the cursor and the mouse, where
// osw.cpp has a Win32 window class, MainWndProc, DirectDraw's mode list and DirectInput's mouse.
//
// Keys are translated as osw.cpp's gtaTranslateKey translates Windows' virtual keys: the named keys to RsKeyCodes, and
// the rest to the character MapVirtualKey gives (an upper-case letter, a digit, the unshifted punctuation). The window
// is made for a GL ES 2.0 context with 24-bit depth and 8-bit stencil, as Android's driver wants (Android's Linux
// port, port/linux/platform/SDL.cpp, asks SDL for the same); the renderer creates it and swaps in PortWindowSwap.
//
// The pads are SDL's game controllers, shaped as the DirectInput pad PC's defaults are written for (a PlayStation 2
// pad on a USB adapter, as ControllerConfig.cpp's UpdateJoyInConfigMenus_ButtonDown names its buttons), and SDL's
// other game devices' joysticks as they come (no keyboard's or mouse's control interface, #4644);
// platform/dinput_port.cpp gives them to osw.cpp's pad code (docs/linux-port.md#input). SDL's hot-plug events become
// PORT_EVENT_PADS_CHANGED.
#include "platform.h"

#include <SDL.h>
#if defined(GTASA_PORT_VULKAN)
#include <SDL_vulkan.h>
#endif
#include <pthread.h>

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <vector>

#include "skeleton/skeleton.h"

namespace {

SDL_Window *window;
// the selection window's display (#4686), and whether the renderer draws with Vulkan (a window made for it)
int chosenDisplay;
bool vulkanWindow;
SDL_GLContext context;
bool windowFullScreen;
int wheelSinceRead;
int gameWidth, gameHeight;  // the video mode's, which the renderer scales to the window

// the event pumps (#4742): the thread SDL's video was initialised on, the only one that may read the window system's
// events, and when they were last read (PortNanoseconds; 0 before the first), for PortWindowKeepAlive and the trace's
// long gaps
pthread_t eventThread;
unsigned long long lastPump;
bool pumpTrace;
// the trace's longest gap, and the pump that ended it, said at the end
unsigned long long longestGap;
const char *longestGapUntil;

// a gap between two pumps the trace reports: long enough to be more than a slow frame, well short of the compositors'
// timeouts (Hyprland's and GNOME's pings, X11's _NET_WM_PING: a few seconds)
const unsigned long long PUMP_GAP_TRACE_NS = 200000000ull;

void NotePump(const char *where)
{
    unsigned long long now = PortNanoseconds();
    if (pumpTrace && lastPump && now - lastPump >= PUMP_GAP_TRACE_NS)
        fprintf(stderr, "SDL2: no event pump for %.0f ms, until %s\n", (now - lastPump) / 1e6, where);
    if (lastPump && now - lastPump > longestGap) {
        longestGap = now - lastPump;
        longestGapUntil = where;
    }
    lastPump = now;
}

// where the game's screen is in the window (in the window's coordinates, the mouse's): the largest rectangle of the
// mode's aspect, centred, as the renderer blits it (renderer/glue/rwmbr_os.cpp's OS_ScreenSwapBuffers)
bool GameRect(int *x, int *y, int *width, int *height)
{
    int windowWidth, windowHeight;
    if (!window || gameWidth <= 0 || gameHeight <= 0)
        return false;
    SDL_GetWindowSize(window, &windowWidth, &windowHeight);
    if (windowWidth <= 0 || windowHeight <= 0 || (windowWidth == gameWidth && windowHeight == gameHeight))
        return false;
    *width = windowWidth;
    *height = windowHeight;
    if ((long long)windowWidth * gameHeight > (long long)windowHeight * gameWidth)
        *width = (int)((long long)windowHeight * gameWidth / gameHeight);
    else
        *height = (int)((long long)windowWidth * gameHeight / gameWidth);
    *x = (windowWidth - *width) / 2;
    *y = (windowHeight - *height) / 2;
    return true;
}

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

// ---- $GTASA_PORT_TEST_PAD: a virtual game controller driven from a file, for tests on a virtual display ----
//
// SDL's virtual joystick API (SDL_JoystickAttachVirtualEx) makes a game controller with SDL's button and axis order;
// lines read from the named file or FIFO set it: "axis <n> <-32768..32767>", "button <n> <0|1>"; "detach" unplugs it
// and "attach" plugs it in again (a new device, as a real pad plugged in again is). "attach <type>" plugs in another
// virtual joystick of an SDL joystick type (unknown, gamecontroller, wheel, arcadestick, flightstick, dancepad,
// guitar, drumkit, arcadepad, throttle: SDL_JoystickType's names), with 19 buttons, an axis and a hat, as the keyboard
// interface of #4644 has; $GTASA_PORT_TEST_PAD_EXTRA lists such types (comma-separated) to attach at start. With
// $GTASA_PORT_TEST_PAD set, only virtual pads are enumerated, so a test never opens a real device.
bool testPads;  // $GTASA_PORT_TEST_PAD is set
SDL_Joystick *testPad;
int testPadFile = -1;
std::string testPadLine;

const char *const joystickTypeNames[] = {"unknown",    "gamecontroller", "wheel",   "arcadestick", "flightstick",
                                         "dancepad",   "guitar",         "drumkit", "arcadepad",   "throttle"};

const char *JoystickTypeName(SDL_JoystickType type)
{
    return type >= 0 && type < (int)(sizeof(joystickTypeNames) / sizeof(joystickTypeNames[0]))
               ? joystickTypeNames[type]
               : "?";
}

// the device index of an attached joystick's instance id, or -1
int DeviceIndexOf(SDL_JoystickID id)
{
    int total = SDL_NumJoysticks();
    for (int i = 0; i < total; i++) {
        if (SDL_JoystickGetDeviceInstanceID(i) == id)
            return i;
    }
    return -1;
}

void AttachTestJoystick(const char *typeName)
{
    int type = -1;
    for (int i = 0; i < (int)(sizeof(joystickTypeNames) / sizeof(joystickTypeNames[0])); i++) {
        if (!strcmp(typeName, joystickTypeNames[i]))
            type = i;
    }
    if (type < 0) {
        fprintf(stderr, "test pad: no joystick type %s\n", typeName);
        return;
    }
    SDL_VirtualJoystickDesc desc;
    memset(&desc, 0, sizeof(desc));
    desc.version = SDL_VIRTUAL_JOYSTICK_DESC_VERSION;
    desc.type = (Uint16)type;
    desc.naxes = 1;
    desc.nbuttons = 19;
    desc.nhats = 1;
    desc.name = "GTASA_PORT_TEST_PAD_EXTRA";
    if (SDL_JoystickAttachVirtualEx(&desc) < 0)
        fprintf(stderr, "test pad: %s\n", SDL_GetError());
    else
        fprintf(stderr, "test pad: attached a virtual joystick of type %s\n", typeName);
}

void AttachTestPad()
{
    SDL_VirtualJoystickDesc desc;
    memset(&desc, 0, sizeof(desc));
    desc.version = SDL_VIRTUAL_JOYSTICK_DESC_VERSION;
    desc.type = SDL_JOYSTICK_TYPE_GAMECONTROLLER;
    desc.naxes = SDL_CONTROLLER_AXIS_MAX;
    desc.nbuttons = SDL_CONTROLLER_BUTTON_DPAD_RIGHT + 1;
    desc.name = "GTASA_PORT_TEST_PAD";
    int device = SDL_JoystickAttachVirtualEx(&desc);
    if (device < 0 || !(testPad = SDL_JoystickOpen(device)))
        fprintf(stderr, "test pad: %s\n", SDL_GetError());
}

void DetachTestPad()
{
    if (!testPad)
        return;
    int device = DeviceIndexOf(SDL_JoystickInstanceID(testPad));
    SDL_JoystickClose(testPad);
    testPad = NULL;
    if (device >= 0 && SDL_JoystickDetachVirtual(device) != 0)
        fprintf(stderr, "test pad: %s\n", SDL_GetError());
}

void StartTestPads()
{
    const char *path = getenv("GTASA_PORT_TEST_PAD");
    if (!path || !*path)
        return;
    testPads = true;
    if (const char *extra = getenv("GTASA_PORT_TEST_PAD_EXTRA")) {
        std::string list = extra;
        size_t start = 0;
        while (start <= list.size()) {
            size_t end = list.find(',', start);
            if (end == std::string::npos)
                end = list.size();
            if (end > start)
                AttachTestJoystick(list.substr(start, end - start).c_str());
            start = end + 1;
        }
    }
    AttachTestPad();
    testPadFile = open(path, O_RDONLY | O_NONBLOCK);
    if (testPadFile < 0)
        fprintf(stderr, "test pad: %s: %s\n", path, strerror(errno));
}

pthread_mutex_t screenshotLock = PTHREAD_MUTEX_INITIALIZER;
std::string screenshotPath;

void RequestScreenshot(const char *path)
{
    pthread_mutex_lock(&screenshotLock);
    screenshotPath = path;
    pthread_mutex_unlock(&screenshotLock);
}

// a test pad file's `key <SDL key name> <0|1>`: a key pressed or released, as from the keyboard, for runs with no X
// server to send keys through (the offscreen driver on a GPU); names with spaces as SDL_GetKeyFromName takes them
// with underscores (Left_Shift) (#4681)
void PushTestKey(const char *line)
{
    char name[32];
    int down;
    if (sscanf(line, "key %31s %d", name, &down) != 2)
        return;
    for (char *c = name; *c; c++)
        if (*c == '_')
            *c = ' ';
    SDL_Event event;
    memset(&event, 0, sizeof(event));
    event.type = down ? SDL_KEYDOWN : SDL_KEYUP;
    event.key.state = down ? SDL_PRESSED : SDL_RELEASED;
    event.key.keysym.sym = SDL_GetKeyFromName(name);
    event.key.keysym.scancode = SDL_GetScancodeFromKey(event.key.keysym.sym);
    if (event.key.keysym.sym == SDLK_UNKNOWN)
        fprintf(stderr, "test pad: no key %s\n", name);
    else
        SDL_PushEvent(&event);
}

// a test pad file's "mode <n>", taken by osw_linux.cpp's loop (PortTakeTestModeRequest)
int testMode = -1;

void ReadTestPad()
{
    if (testPadFile < 0)
        return;
    char buffer[256];
    ssize_t length;
    while ((length = read(testPadFile, buffer, sizeof(buffer))) > 0) {
        testPadLine.append(buffer, length);
        size_t end;
        while ((end = testPadLine.find('\n')) != std::string::npos) {
            char what[16], type[16];
            int which, value;
            std::string line = testPadLine.substr(0, end);
            testPadLine.erase(0, end + 1);
            int fields = sscanf(line.c_str(), "%15s %d %d", what, &which, &value);
            if (getenv("GTASA_PORT_TRACE"))
                fprintf(stderr, "test pad: %s\n", line.c_str());
            if (fields == 3 && !strcmp(what, "axis") && testPad)
                SDL_JoystickSetVirtualAxis(testPad, which, (Sint16)value);
            else if (fields == 3 && !strcmp(what, "button") && testPad)
                SDL_JoystickSetVirtualButton(testPad, which, (Uint8)value);
            else if (fields >= 1 && !strcmp(what, "screenshot"))
                RequestScreenshot(line.c_str() + strlen("screenshot "));
            else if (fields >= 1 && !strcmp(what, "key"))
                PushTestKey(line.c_str());
            else if (fields >= 2 && !strcmp(what, "mode"))
                testMode = which;
            else if (fields >= 1 && !strcmp(what, "detach"))
                DetachTestPad();
            else if (sscanf(line.c_str(), "attach %15s", type) == 1)
                AttachTestJoystick(type);
            else if (fields >= 1 && !strcmp(what, "attach") && !testPad)
                AttachTestPad();
        }
    }
}

// ---- pads ----

struct Pad
{
    SDL_Joystick *joystick;
    SDL_GameController *controller;  // or NULL: a joystick SDL has no mapping for
    SDL_JoystickID id;
};

std::vector<Pad> pads;

void ClosePads()
{
    for (size_t i = 0; i < pads.size(); i++) {
        if (pads[i].controller)
            SDL_GameControllerClose(pads[i].controller);
        else
            SDL_JoystickClose(pads[i].joystick);
    }
    pads.clear();
}

// a game controller's buttons as DirectInput numbers a PlayStation 2 pad's on a USB adapter, from 0: what PC's
// InitDefaultControlConfigJoyPad and the menus' button names are written for (1 circle, 2 cross, 3 square, 4 triangle,
// 5 L2, 6 R2, 7 L1, 8 R1, 9 select, 10 L3, 11 R3, 12 start, 13-16 the d-pad's up, right, down and left)
const SDL_GameControllerButton controllerButtons[] = {
    SDL_CONTROLLER_BUTTON_B,         SDL_CONTROLLER_BUTTON_A,          SDL_CONTROLLER_BUTTON_X,
    SDL_CONTROLLER_BUTTON_Y,         SDL_CONTROLLER_BUTTON_INVALID,    SDL_CONTROLLER_BUTTON_INVALID,
    SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_CONTROLLER_BUTTON_BACK,
    SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_CONTROLLER_BUTTON_START,
    SDL_CONTROLLER_BUTTON_DPAD_UP,   SDL_CONTROLLER_BUTTON_DPAD_RIGHT, SDL_CONTROLLER_BUTTON_DPAD_DOWN,
    SDL_CONTROLLER_BUTTON_DPAD_LEFT,
};
const int NUM_CONTROLLER_BUTTONS = sizeof(controllerButtons) / sizeof(controllerButtons[0]);

// the triggers are buttons 5 and 6 (L2, R2) past CapturePad's 0.3 of their travel
const int TRIGGER_PRESSED = 32767 * 3 / 10;

// Whether SDL's joystick at a device index is one DirectInput's DI8DEVCLASS_GAMECTRL would give (#4644): a game
// controller SDL has a mapping for, or a joystick of a game device's type (a gamepad, wheel, flight or arcade stick,
// throttle, dance pad, guitar, drum kit). SDL lists every input device with joystick-like controls, so a keyboard's or
// mouse's HID "System Control"/"Consumer Control" interface shows up as a joystick of unknown type: it isn't offered.
// With the test pads only virtual devices are (no real device is opened). Else why it isn't, for the log.
const char *NotAGameController(int index)
{
    if (testPads && !SDL_JoystickIsVirtual(index))
        return "not a virtual pad ($GTASA_PORT_TEST_PAD)";
    if (SDL_IsGameController(index))
        return NULL;
    if (SDL_JoystickGetDeviceType(index) != SDL_JOYSTICK_TYPE_UNKNOWN)
        return NULL;
    return "not a game controller and of unknown type (a keyboard's or mouse's control interface?)";
}

bool IsPad(SDL_JoystickID id)
{
    for (size_t i = 0; i < pads.size(); i++) {
        if (pads[i].id == id)
            return true;
    }
    return false;
}

}  // namespace

bool PortWindowInitialise()
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return false;
    }
    if (SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) != 0)
        fprintf(stderr, "SDL_InitSubSystem (pads): %s\n", SDL_GetError());
    eventThread = pthread_self();
    pumpTrace = getenv("GTASA_PORT_TRACE") != NULL;
    StartTestPads();
    // the game reads keys, not text (osw.cpp has no WM_CHAR): no input method in between
    SDL_StopTextInput();
    if (getenv("GTASA_PORT_TRACE")) {
        SDL_version linked;
        SDL_GetVersion(&linked);
        fprintf(stderr, "SDL2: %d.%d.%d, video driver %s\n", linked.major, linked.minor, linked.patch,
                SDL_GetCurrentVideoDriver());
    }
    return true;
}

void PortWindowShutdown()
{
    if (pumpTrace && longestGapUntil)
        fprintf(stderr, "SDL2: longest gap between event pumps %.0f ms, until %s\n", longestGap / 1e6, longestGapUntil);
    ClosePads();
    if (testPad)
        SDL_JoystickClose(testPad);
    testPad = NULL;
    if (testPadFile >= 0)
        close(testPadFile);
    testPadFile = -1;
    SDL_Quit();
}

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
    int display = window ? SDL_GetWindowDisplayIndex(window) : chosenDisplay;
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
    Uint32 flags = SDL_WINDOW_HIDDEN | (fullScreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
    if (vulkanWindow)
        // the Vulkan backend's (#4685, #4687): its surface on the window, made by the backend
        flags |= SDL_WINDOW_VULKAN;
    else {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
        SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
        flags |= SDL_WINDOW_OPENGL;
    }
    // the test runs' offscreen driver (a GPU with no display): its window's EGL surface is a pbuffer made at the size
    // the window is created at and never resized, so a later mode (800x600 windowed, the desktop's 1024x768 full
    // screen) would draw into a 640x480 corner (#4701). The window is made at the desktop's size, the largest mode,
    // then sized as asked: the surface holds any mode, and the drawable size is the window's, its lower left corner,
    // where the swap draws and a window screenshot reads
    const char *driver = SDL_GetCurrentVideoDriver();
    SDL_DisplayMode desktop;
    const bool offscreen = driver && strcmp(driver, "offscreen") == 0 &&
                           SDL_GetDesktopDisplayMode(chosenDisplay, &desktop) == 0 &&
                           (desktop.w > width || desktop.h > height);
    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED_DISPLAY(chosenDisplay),
                              SDL_WINDOWPOS_CENTERED_DISPLAY(chosenDisplay),
                              offscreen && desktop.w > width ? desktop.w : width,
                              offscreen && desktop.h > height ? desktop.h : height, flags);
    if (!window)
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
    else if (offscreen) {
        SDL_SetWindowSize(window, width, height);
        if (getenv("GTASA_PORT_TRACE"))
            fprintf(stderr, "SDL2: offscreen surface %dx%d for a %dx%d window\n", desktop.w > width ? desktop.w : width,
                    desktop.h > height ? desktop.h : height, width, height);
    }
    windowFullScreen = fullScreen;
    return window;
}

void PortWindowSetDisplay(int display)
{
    chosenDisplay = display >= 0 && display < SDL_GetNumVideoDisplays() ? display : 0;
}

int PortWindowGetNumDisplays()
{
    int count = SDL_GetNumVideoDisplays();
    return count > 0 ? count : 1;
}

void PortWindowGetDisplayName(int display, char *name, unsigned size)
{
    const char *sdlName = SDL_GetDisplayName(display);
    SDL_DisplayMode desktop;
    if (SDL_GetDesktopDisplayMode(display, &desktop) == 0)
        snprintf(name, size, "%d: %s (%dx%d)", display + 1, sdlName ? sdlName : "Display", desktop.w, desktop.h);
    else
        snprintf(name, size, "%d: %s", display + 1, sdlName ? sdlName : "Display");
}

void PortWindowUseVulkan(bool vulkan) { vulkanWindow = vulkan; }

void PortWindowSetVideoMode(const PortVideoMode &mode)
{
    if (!window)
        return;
    bool fullScreen = mode.fullScreen && !getenv("GTASA_PORT_WINDOWED");
    if (!fullScreen) {
        if (windowFullScreen)
            SDL_SetWindowFullscreen(window, 0);
        SDL_SetWindowSize(window, mode.width, mode.height);
        int display = SDL_GetWindowDisplayIndex(window);
        SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED_DISPLAY(display), SDL_WINDOWPOS_CENTERED_DISPLAY(display));
    } else if (!windowFullScreen && SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP) != 0)
        fprintf(stderr, "SDL_SetWindowFullscreen: %s\n", SDL_GetError());
    windowFullScreen = fullScreen;
    gameWidth = mode.width;
    gameHeight = mode.height;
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

// a pump at most every 100 ms (a few of the loading screens' frames at vsync), so it costs next to nothing
void PortWindowKeepAlive(const char *where)
{
    if (!pthread_equal(pthread_self(), eventThread) || PortNanoseconds() - lastPump < 100000000ull)
        return;
    SDL_PumpEvents();
    NotePump(where);
}

bool PortWindowPollEvent(PortEvent *event)
{
    NotePump("MessageLoop");
    ReadTestPad();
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
        case SDL_MOUSEMOTION: {
            // WM_MOUSEMOVE's position is in the client area, which on PC is the mode's size
            event->type = PORT_EVENT_MOUSE_MOVE;
            event->x = sdl.motion.x;
            event->y = sdl.motion.y;
            int x, y, width, height;
            if (GameRect(&x, &y, &width, &height)) {
                event->x = (int)((long long)(event->x - x) * gameWidth / width);
                event->y = (int)((long long)(event->y - y) * gameHeight / height);
            }
            return true;
        }
        case SDL_MOUSEWHEEL:
            // DirectInput's lZ is in WHEEL_DELTA units (120 a notch)
            wheelSinceRead += sdl.wheel.y * 120;
            break;
        // hot-plug (#4641): a pad offered to the game was unplugged, or a game controller that isn't one yet was
        // plugged in (SDL also sends these for the devices there at start, which are pads already)
        case SDL_JOYDEVICEADDED:
            if (NotAGameController(sdl.jdevice.which) ||
                IsPad(SDL_JoystickGetDeviceInstanceID(sdl.jdevice.which))) {
                if (getenv("GTASA_PORT_TRACE"))
                    fprintf(stderr, "SDL2: joystick %s plugged in, not a new pad\n",
                            SDL_JoystickNameForIndex(sdl.jdevice.which));
                break;
            }
            fprintf(stderr, "SDL2: %s plugged in\n", SDL_JoystickNameForIndex(sdl.jdevice.which));
            event->type = PORT_EVENT_PADS_CHANGED;
            return true;
        case SDL_JOYDEVICEREMOVED:
            if (!IsPad(sdl.jdevice.which))
                break;
            fprintf(stderr, "SDL2: a pad was unplugged\n");
            event->type = PORT_EVENT_PADS_CHANGED;
            return true;
        }
    }
    return false;
}

void PortWindowWarpMouse(int x, int y)
{
    if (!window)
        return;
    int left, top, width, height;
    if (GameRect(&left, &top, &width, &height)) {
        x = left + (int)((long long)x * width / gameWidth);
        y = top + (int)((long long)y * height / gameHeight);
    }
    SDL_WarpMouseInWindow(window, x, y);
}

void PortWindowShowCursor(bool show) { SDL_ShowCursor(show ? SDL_ENABLE : SDL_DISABLE); }

void PortWindowSetRelativeMouse(bool relative)
{
    if (SDL_SetRelativeMouseMode(relative ? SDL_TRUE : SDL_FALSE) != 0)
        fprintf(stderr, "SDL_SetRelativeMouseMode: %s\n", SDL_GetError());
    // what moved before the switch isn't the game's to read
    SDL_GetRelativeMouseState(NULL, NULL);
    if (getenv("GTASA_PORT_TRACE"))
        fprintf(stderr, "SDL2: mouse %s\n", relative ? "relative (DirectInput exclusive)" : "free");
}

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

int PortPadEnumerate()
{
    ClosePads();
    int total = SDL_NumJoysticks();
    for (int i = 0; i < total; i++) {
        if (const char *why = NotAGameController(i)) {
            fprintf(stderr, "SDL2: skipped joystick %d, %s (%04x:%04x, type %s): %s\n", i, SDL_JoystickNameForIndex(i),
                    SDL_JoystickGetDeviceVendor(i), SDL_JoystickGetDeviceProduct(i),
                    JoystickTypeName(SDL_JoystickGetDeviceType(i)), why);
            continue;
        }
        Pad pad;
        pad.controller = SDL_IsGameController(i) ? SDL_GameControllerOpen(i) : NULL;
        pad.joystick = pad.controller ? SDL_GameControllerGetJoystick(pad.controller) : SDL_JoystickOpen(i);
        if (!pad.joystick) {
            fprintf(stderr, "SDL2: pad %d: %s\n", i, SDL_GetError());
            continue;
        }
        pad.id = SDL_JoystickInstanceID(pad.joystick);
        pads.push_back(pad);
        fprintf(stderr, "SDL2: pad %d: %s (%04x:%04x, type %s), %s\n", (int)pads.size() - 1,
                SDL_JoystickName(pad.joystick), SDL_JoystickGetVendor(pad.joystick),
                SDL_JoystickGetProduct(pad.joystick), JoystickTypeName(SDL_JoystickGetType(pad.joystick)),
                pad.controller ? "a game controller" : "a joystick");
    }
    return (int)pads.size();
}

bool PortPadGetInfo(int index, PortPadInfo *info)
{
    if (index < 0 || index >= (int)pads.size())
        return false;
    const Pad &pad = pads[index];
    memset(info, 0, sizeof(*info));
    const char *name = SDL_JoystickName(pad.joystick);
    snprintf(info->name, sizeof(info->name), "%s", name ? name : "Joystick");
    info->vendor = SDL_JoystickGetVendor(pad.joystick);
    info->product = SDL_JoystickGetProduct(pad.joystick);
    if (pad.controller) {
        // the sticks as the adapter's X, Y (left) and Z, Rz (right): the pair osw.cpp's CapturePad reads for the
        // right stick
        info->axes = 1u << PORT_PAD_AXIS_X | 1u << PORT_PAD_AXIS_Y | 1u << PORT_PAD_AXIS_Z | 1u << PORT_PAD_AXIS_RZ;
        info->buttons = NUM_CONTROLLER_BUTTONS;
        info->povs = 0;
    } else {
        int axes = SDL_JoystickNumAxes(pad.joystick);
        for (int i = 0; i < axes && i < PORT_PAD_AXES; i++)
            info->axes |= 1u << i;
        info->buttons = SDL_JoystickNumButtons(pad.joystick);
        if (info->buttons > PORT_PAD_BUTTONS)
            info->buttons = PORT_PAD_BUTTONS;
        info->povs = SDL_JoystickNumHats(pad.joystick) > 0 ? 1 : 0;
    }
    return true;
}

bool PortPadGetState(int index, PortPadState *state)
{
    memset(state, 0, sizeof(*state));
    state->pov = 0xffffffffu;
    if (index < 0 || index >= (int)pads.size() || !SDL_JoystickGetAttached(pads[index].joystick))
        return false;
    const Pad &pad = pads[index];
    if (pad.controller) {
        SDL_GameController *c = pad.controller;
        state->axes[PORT_PAD_AXIS_X] = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_LEFTX);
        state->axes[PORT_PAD_AXIS_Y] = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_LEFTY);
        state->axes[PORT_PAD_AXIS_Z] = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_RIGHTX);
        state->axes[PORT_PAD_AXIS_RZ] = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_RIGHTY);
        for (int i = 0; i < NUM_CONTROLLER_BUTTONS; i++)
            if (controllerButtons[i] != SDL_CONTROLLER_BUTTON_INVALID &&
                SDL_GameControllerGetButton(c, controllerButtons[i]))
                state->buttons[i] = 0x80;
        if (SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > TRIGGER_PRESSED)
            state->buttons[4] = 0x80;
        if (SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > TRIGGER_PRESSED)
            state->buttons[5] = 0x80;
        return true;
    }
    SDL_Joystick *j = pad.joystick;
    int axes = SDL_JoystickNumAxes(j);
    for (int i = 0; i < axes && i < PORT_PAD_AXES; i++)
        state->axes[i] = SDL_JoystickGetAxis(j, i);
    int buttons = SDL_JoystickNumButtons(j);
    for (int i = 0; i < buttons && i < PORT_PAD_BUTTONS; i++)
        if (SDL_JoystickGetButton(j, i))
            state->buttons[i] = 0x80;
    if (SDL_JoystickNumHats(j) > 0) {
        static const unsigned hatAngles[16] = {
            // SDL_HAT_ bits: up 1, right 2, down 4, left 8
            0xffffffffu, 0, 9000, 4500, 18000, 0xffffffffu, 13500, 0xffffffffu,
            27000, 31500, 0xffffffffu, 0xffffffffu, 22500, 0xffffffffu, 0xffffffffu, 0xffffffffu,
        };
        state->pov = hatAngles[SDL_JoystickGetHat(j, 0) & 15];
    }
    return true;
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
    // on the thread whose context is current (the render queue's): the flip's rwRASTERFLIPWAITVSYNC, which PC's
    // psCameraShowRaster passes with the frame limiter on (D3D9's _rwD3D9RasterShowRaster resets the device with
    // D3DPRESENT_INTERVAL_ONE for it). Adaptive where the driver has it (a late frame swaps at once rather than a whole
    // refresh later), else every refresh (#4654)
    static int vsyncSet = -1;
    if (vsyncSet != (vsync ? 1 : 0)) {
        vsyncSet = vsync ? 1 : 0;
        int interval = 0;
        if (vsync)
            interval = SDL_GL_SetSwapInterval(-1) == 0 ? -1 : 1;
        if (interval != -1 && SDL_GL_SetSwapInterval(interval) != 0)
            fprintf(stderr, "SDL2: swap interval %d: %s\n", interval, SDL_GetError());
        else if (getenv("GTASA_PORT_TRACE"))
            fprintf(stderr, "SDL2: swap interval %d\n", interval);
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
#if defined(GTASA_PORT_VULKAN)
    if (window && vulkanWindow) {
        SDL_Vulkan_GetDrawableSize(window, width, height);
        return;
    }
#endif
    if (window)
        SDL_GL_GetDrawableSize(window, width, height);
}

#if defined(GTASA_PORT_VULKAN)
bool PortWindowVulkanInstanceExtensions(unsigned *count, const char **names)
{
    return window && SDL_Vulkan_GetInstanceExtensions(window, count, names);
}

bool PortWindowCreateVulkanSurface(void *instance, void *surface)
{
    if (window && SDL_Vulkan_CreateSurface(window, (VkInstance)instance, (VkSurfaceKHR *)surface))
        return true;
    fprintf(stderr, "SDL_Vulkan_CreateSurface: %s\n", SDL_GetError());
    return false;
}
#endif

void *PortWindowGLGetProcAddress(const char *name) { return SDL_GL_GetProcAddress(name); }

// $GTASA_PORT_RENDER_CHECK: the window and its GL ES 2.0 context, as the renderer makes them, one cleared frame, and
// out, before the data folder is looked for (no game files needed): the CI's check that the GL ES context starts
// (Mesa's llvmpipe on SDL's offscreen driver on Linux, .github/workflows/linux-port.yml). With $GTASA_RENDERER=vulkan,
// in a build with the Vulkan backend, the Vulkan renderer's (render_check_vulkan.cpp, #4718)
int PortWindowRenderCheck()
{
#if defined(GTASA_PORT_VULKAN)
    const char *renderer = getenv("GTASA_RENDERER");
    if (renderer && strcmp(renderer, "vulkan") == 0) {
        vulkanWindow = true;
        return PortWindowVulkanRenderCheck();
    }
#endif
    typedef const unsigned char *(*GetStringFunction)(unsigned);
    typedef void (*ClearColorFunction)(float, float, float, float);
    typedef void (*ClearFunction)(unsigned);
    typedef unsigned (*GetErrorFunction)();
    if (!PortWindowInitialise())
        return 1;
    int status = 1;
    if (PortWindowCreate("gtasa-pc render check", 640, 480, false) && PortWindowCreateGLContext()) {
        PortWindowGLMakeCurrent(true);
        GetStringFunction getString = (GetStringFunction)SDL_GL_GetProcAddress("glGetString");
        ClearColorFunction clearColor = (ClearColorFunction)SDL_GL_GetProcAddress("glClearColor");
        ClearFunction clear = (ClearFunction)SDL_GL_GetProcAddress("glClear");
        GetErrorFunction getError = (GetErrorFunction)SDL_GL_GetProcAddress("glGetError");
        if (getString && clearColor && clear && getError) {
            const unsigned names[] = {0x1f00, 0x1f01, 0x1f02, 0x8b8c};  // GL_VENDOR, _RENDERER, _VERSION, GLSL's
            const char *labels[] = {"vendor", "renderer", "version", "shading language"};
            for (int i = 0; i < 4; i++) {
                const unsigned char *text = getString(names[i]);
                fprintf(stderr, "render check: GL %s: %s\n", labels[i], text ? (const char *)text : "(none)");
            }
            clearColor(0.0f, 0.0f, 0.0f, 1.0f);
            clear(0x4000 | 0x100 | 0x400);  // colour, depth, stencil
            PortWindowSwap(false);
            unsigned error = getError();
            int pointWidth, pointHeight, pixelWidth, pixelHeight;
            SDL_GetWindowSize(window, &pointWidth, &pointHeight);
            SDL_GL_GetDrawableSize(window, &pixelWidth, &pixelHeight);
            fprintf(stderr, "render check: window %dx%d, drawable %dx%d, GL error 0x%x, video driver %s\n", pointWidth,
                    pointHeight, pixelWidth, pixelHeight, error, SDL_GetCurrentVideoDriver());
            status = error == 0 && getString(0x1f02) ? 0 : 1;
        } else
            fprintf(stderr, "render check: no glGetString/glClear from the context\n");
        PortWindowGLMakeCurrent(false);
    }
    PortWindowDestroy();
    PortWindowShutdown();
    fprintf(stderr, "render check: %s\n", status == 0 ? "ok" : "failed");
    return status;
}

void PortWindowMessageBox(bool error, const char *title, const char *text)
{
    fprintf(stderr, "%s: %s: %s\n", error ? "error" : "warning", title ? title : "", text ? text : "");
    SDL_ShowSimpleMessageBox(error ? SDL_MESSAGEBOX_ERROR : SDL_MESSAGEBOX_WARNING, title, text, window);
}

bool PortWindowIsHeadless() { return false; }

int PortTakeTestModeRequest()
{
    int mode = testMode;
    testMode = -1;
    return mode;
}

bool PortTakeScreenshotRequest(char *path, unsigned size)
{
    pthread_mutex_lock(&screenshotLock);
    bool wanted = !screenshotPath.empty();
    if (wanted) {
        snprintf(path, size, "%s", screenshotPath.c_str());
        screenshotPath.clear();
    }
    pthread_mutex_unlock(&screenshotLock);
    return wanted;
}
