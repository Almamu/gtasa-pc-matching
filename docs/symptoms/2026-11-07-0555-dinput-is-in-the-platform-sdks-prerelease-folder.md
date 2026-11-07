# `dinput.h` is in the Platform SDK's `prerelease` folder

Family: tools

**Symptom:** `#include <dinput.h>` fails with C1083, as `tools/vc7.py` only has `PLATFORMSDK/Include` on the path, and
`deps/dx90bsdk` isn't on it at all.

**Try:** `#include <windows.h>` and `#include <prerelease/dinput.h>`, with `DIRECTINPUT_VERSION` at `0x0800`.
`CControllerConfigManager` holds two `DIJOYSTATE2` (`0x110` bytes each) and `ReinitControls` a `DIDEVCAPS`, and both came out the original's size.
