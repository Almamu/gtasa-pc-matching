# 2026-12-09: every display mode on Windows, the desktop's size and refresh rate at a first start (ws1, #5554)

The user (2026-12-09): "can we start working on the widescreen issues?" This is the first step of #5554, independent of
the widescreen setting that follows: the modes the game offers.

**Done.**

- **What PC did.** `osw.cpp`'s `Resolutions` (the start-up dialog's list) kept a full-screen mode of 640x480 and up
  only if its height to width ratio was exactly 4:3, 5:4, 5:3 or 16:10, so a 16:9 display (1280x720, 1366x768,
  1600x900, 1920x1080, 2560x1440, 3840x2160) or a 21:9 one had none of its own sizes. `GetVideoModeStringArray_` (the
  menu's Display Setup list) applied the same aspect test and also dropped any mode bigger than 640x480 whose front
  buffer left less than 45 MB of `ddrawGetAvailableVidMem`'s total, which DirectDraw caps and some drivers misreport.
  With no saved resolution (a first start, `m_PrefsResolutionDisp == 0`) the dialog chose 800x600x32, and every
  full-screen mode was set at its **lowest** refresh rate of 60 Hz and up (`GetRefreshRate`), so a 144 Hz display ran
  the game at 60.
- **Now.** Both lists offer every full-screen mode of 640x480 and up (`IsOfferedVideoMode`), as the Linux and macOS
  ports already did; the dialog labels 4:3 and narrower `(FULLSCREEN)` and anything wider `(WIDESCREEN)`. A first start
  takes the desktop's size (RenderWare's D3D9 driver lists the desktop as its one windowed mode; else the primary
  display's metrics) at 32 bits, else 800x600x32. `GetRefreshRate` takes the desktop's rate when the mode has it, else
  the mode's highest under it, else PC's choice. The renderer sets of the Windows exe (OpenGL, Vulkan) share D3D9's
  list and take the same rate (window_win32.cpp's `PortWindowSetRefreshRate`).
- **The ports.** Their list was already complete; a first start now takes the desktop's size there too
  (`PortWindowGetDesktopSize`, SDL's desktop mode; the headless window's 800x600), else 800x600. The dialog labels match
  Windows'. `side-by-side.py` pins its runs to 800x600 through settings.ini's `VideoMode`, as its frames are compared
  at that size.
- **Checked.** The SDL2 port on a 1920x1080 Xvfb with no user files: the window is 1920x1080 full screen and
  settings.ini says `VideoMode=1920x1080x32`. The Windows exes are built by the gates.

**Next.** The widescreen setting itself: Hor+ field of view (#5554's second step).
