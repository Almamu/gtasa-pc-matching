# 2026-12-11: the Windows exes read pads through SDL2's game controllers, as the ports do (pad1, #5638, #4427)

The user's decision (2026-12-11): "let's go with the sdl layer on windows too". The Windows exes read pads with PC's
DirectInput 8 code, by the driver's numbers. An Xbox pad through DirectInput (SDL_GameControllerDB's Windows line for
045e:028e) has both triggers on one Z axis (`lefttrigger:+a2,righttrigger:-a2`) and its right stick on Rx/Ry; PC's
`CapturePad` reads buttons only for the triggers and the right stick from Z/Rz only when both exist, so LT, RT and the
right stick did nothing. Its Start isn't JOY12, so it couldn't pause (#5571); pads were found once in WinMain (no
hot-plug), and `CPad`'s shake was never played anywhere.

**The change.** The ports' SDL pad layer is shared, not copied:

- `port/linux/platform/pads_sdl2.cpp` (with `pads.h`): the pad code moved out of `window_sdl2.cpp` as it was (the
  PlayStation 2 adapter layout, the triggers as buttons 5 and 6, the "game controllers only" rule, the user's
  `gamecontrollerdb.txt`, the hot-plug decision), plus `PortPadRumble` and, for Windows, `PortPadsStart` (loads the
  delay-loaded `SDL2.dll`, needs 2.0.22 or later, `SDL_HINT_JOYSTICK_THREAD`, starts `SDL_INIT_GAMECONTROLLER` only),
  `PortPadsPump` (SDL's events once a frame from WinMain's loop and `MessageLoop`) and `PortPadsStop` (`diRelease`).
- `port/linux/platform/dinput_pads.cpp`: the pad devices moved out of `dinput_port.cpp` (the ports' DirectInput now
  hands its pads to it), with the rest of the real `IDirectInputDevice8A`/`IDirectInput8A` vtables stubbed on Windows
  and `DISCL_FOREGROUND` kept there (SDL has no window of its own to drop events by focus).
- `src/Game/win/PadDevices.cpp`: `ReenumeratePads` and `ReloadSavedPadBindings`, moved out of `osw_linux.cpp`, and the
  new `ProcessPadShake`. `nPadsEnumerated`, diPadEnum's static on PC, is a global in both osw files.
- `osw.cpp`: `diPadEnum` and `initPads` take `PortPadDirectInput()` while `PortPadsActive()`, else DirectInput's own
  (PC's code, the fallback). `CapturePad`, `diPadSetRanges` and `diPadInit` are untouched, so CPad and
  ControllerConfig see the same buttons and axes as on the ports.
- `Frontend.cpp`: `PadStartJustDown` holds on Windows too while the pads are SDL's.
- SDL 2.32.10's VC development package (libsdl.org's GitHub release, sha256 af3479...8a6e) in `windows-libs.targets`,
  `SDL2.lib` linked with `/DELAYLOAD:SDL2.dll`, `SDL2.dll` copied next to the exe, its zlib licence in the release zips.

**Rumble** is new on every platform: PC never consumed `ShakeDur`/`ShakeFreq`. `ProcessPadShake` (after `CapturePad(0)`
in `CPad::UpdatePads`) starts the motors at `ShakeFreq` × 257 for a new shake's duration and counts `ShakeDur` down in
real time, stopping the motors at its end and while the menu is open.

**Checked** on the user's Windows 11 laptop (GTX 1050), D3D9, x86, with `port/linux/tools/scene-hook.patch` and a
test-only hook (not committed) that attaches SDL's virtual game controller and drives it from a file:

- both exes build with `tools/windows.py` (x86 and x64, 0 errors); the x64 exe loads `SDL2.dll` from its folder (and
  XInput through it);
- the menus by the pad alone (d-pad, A, Y), Controller Setup's Joypad configuration and Redefine controls' JOYn names;
- play (a save loaded): the left stick runs CJ, R1 aims, the right stick turns the aim, R2/R2/L2 step the weapon
  forward, forward, back (`held: JOY6` / `held: JOY5`), Start opens and closes the pause menu;
- firing the pistol: `SDL2: pad 0 rumble 32896/32896 for 240 ms`, the virtual pad's Rumble callback with those values,
  then 0/0 230 ms later;
- hot-plug (`pads: 0 attached`, `pads: 1 attached`) and a second pad (`pads: 2 attached`);
- without `SDL2.dll`: `pads: no SDL2.dll (error 126): PC's DirectInput pads`, and the game runs.
- The i386 Linux port after the move (Xvfb, bwrap, `$GTASA_PORT_TEST_PAD`): the pad enumerates, d-pad presses reach
  the game, detach/attach give `pads: 0 attached`/`pads: 1 attached`; ctest passes.

Not checked: a real Xbox/PlayStation pad on Windows (the laptop has none plugged in), and the Linux port's rumble in a
run (the same code as Windows').
