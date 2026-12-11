// The pads, shared by the Linux and macOS ports and the Windows exes (#4427, pad1): SDL2's game controllers and
// joysticks (pads_sdl2.cpp), or none (window_null.cpp, the headless port), each shaped as a DirectInput 8 game
// controller, which dinput_pads.cpp gives to osw.cpp's pad code (diPadEnum, diPadSetRanges, CapturePad): the axes in
// DIJOYSTATE2's order, the buttons numbered as DirectInput numbers them, one POV hat.
//
// The ports' window layer is SDL's, so these are part of it (platform.h includes this). The Windows exes keep their
// Win32 window, keyboard and DirectInput mouse, and take only SDL's game controller subsystem from SDL2.dll, loaded
// when it's there (PortPadsStart); without it PC's own DirectInput pads are read, as before.
#pragma once

union SDL_Event;

enum { PORT_PAD_AXIS_X, PORT_PAD_AXIS_Y, PORT_PAD_AXIS_Z, PORT_PAD_AXIS_RX, PORT_PAD_AXIS_RY, PORT_PAD_AXIS_RZ,
       PORT_PAD_AXIS_SLIDER0, PORT_PAD_AXIS_SLIDER1, PORT_PAD_AXES };
enum { PORT_PAD_BUTTONS = 32 };

struct PortPadInfo
{
    char name[128];
    unsigned short vendor, product;
    unsigned axes;  // a bit for each PORT_PAD_AXIS_ it has
    int buttons, povs;
    bool gameController;  // an SDL game controller, its buttons in PC's PlayStation 2 adapter layout (Start is JOY12)
};

struct PortPadState
{
    int axes[PORT_PAD_AXES];                  // -32768 to 32767
    unsigned char buttons[PORT_PAD_BUTTONS];  // 0x80 held
    unsigned pov;                             // hundredths of a degree clockwise from up, or 0xffffffff centred
};

// the pads attached now, which the next calls number from 0 (DirectInput's EnumDevices): game controllers only, as
// DI8DEVCLASS_GAMECTRL gives them (not a keyboard's or mouse's HID control interface SDL lists as a joystick, #4644)
int PortPadEnumerate();
bool PortPadGetInfo(int pad, PortPadInfo *info);
// false once it has been unplugged
bool PortPadGetState(int pad, PortPadState *state);
// The pad's motors, 0 to 65535 each (the low-frequency, heavy one and the high-frequency, light one), for `ms`
// milliseconds, or stopped with 0, 0: SDL_GameControllerRumble (SDL_JoystickRumble for a joystick with motors). A pad
// with no motors ignores it
void PortPadRumble(int pad, unsigned short low, unsigned short high, unsigned ms);

// The DirectInput 8 object whose CreateDevice and EnumDevices give these pads as DI8DEVCLASS_GAMECTRL devices
// (dinput_pads.cpp): the ports' DirectInput hands its pads to it, and the Windows exes' diPadEnum and initPads use it
// in place of DirectInput's own while PortPadsActive
struct IDirectInput8A;
IDirectInput8A *PortPadDirectInput();

// ---- SDL2's (pads_sdl2.cpp) ----

// $GTASA_PORT_TEST_PAD's runs: only SDL's virtual joysticks are offered, so a test never opens a real device
void PortPadsSetVirtualOnly(bool virtualOnly);
// An SDL event: true when it's a hot-plug that changes the pads offered (a pad unplugged, or a game controller plugged
// in), after which the game finds its pads again (ReenumeratePads)
bool PortPadsHotplugEvent(const SDL_Event *event);
// the pads let go of (before SDL_Quit)
void PortPadsClose();
// SDL_JoystickType's names, for the log and the test pads' "attach <type>"
extern const char *const portJoystickTypeNames[];
extern const int portJoystickTypeCount;

// Whether the pads are SDL's: always on the ports (with SDL2), and on Windows once PortPadsStart has loaded SDL2.dll
bool PortPadsActive();
#ifdef _WIN32
// The Windows exes: SDL2.dll loaded (delay-loaded: the exe starts without it) and SDL's game controller subsystem
// started, with its joystick thread, so its device notifications don't go through the game's message loop. False,
// with a line in the log saying why, when SDL2.dll isn't there or is older than 2.26: PC's DirectInput pads then
bool PortPadsStart();
// SDL's events, once a frame from the main loop: true when a hot-plug changed the pads (PortPadsHotplugEvent)
bool PortPadsPump();
void PortPadsStop();
#endif
