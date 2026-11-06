# Android's RenderWare platform code is OpenGL

Family: game

**Symptom:** a RenderWare function from an `mbr` (platform) file, like `_rxWorldDevicePluginAttach` in
`world/pipe/p2/mbr/wrldpipe.cpp`, is a one-liner in `gtasa-android/src/RWMBR` (`return _rpOpenGLLightPluginAttach();`), while
the asm here calls `_rpD3D9LightPluginAttach` and `_rpD3D9UsageFlagPluginAttach`, saves `_rwD3D9DeviceGetRestoreCallback()` in a
global and installs `D3D9WorldRestoreCallback` with `_rwD3D9DeviceSetRestoreCallback`. Android's `mbr` files are its OpenGL
driver, and PC's are D3D9.

**Try:** take only the function's name and signature from Android, and write the body from the asm, with the D3D9 driver's
names from the asm's labels and the declarations `rwcore.h` has (`rwD3D9DeviceRestoreCallBack`, the get/set pair). Those it
doesn't have (`_rpD3D9LightPluginAttach`, `_rpD3D9UsageFlagPluginAttach`) can be declared in the `.c`. Written that way,
`result = (a() && b());` then the callback swap, it matched at once with `/O2 /G5` (#342).
