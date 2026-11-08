# The DirectX 9 headers can be included by their path in deps

Family: tools

**Symptom:** RenderWare's D3D9 driver code needs `D3DCAPS9`, `D3DFORMAT` and the device interfaces, and `d3d9.h`
isn't on the include path (`tools/vc7.py` has `VC7/INCLUDE` and `PLATFORMSDK/Include`, `build.py` adds `src/` and the
RenderWare SDK), so earlier files retyped the parts they used.

**Try:** `#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"` from `src/RenderWare/driver/d3d9/d3d9device.h`
(#341). It compiles with `rwcore.h` before it, finds `d3d9types.h` and `d3d9caps.h` beside it, and `build.py`'s
dependency hash follows the relative path, so editing nothing in deps doesn't cost a recompile. `_RwD3D9DeviceCaps` is
then a plain `D3DCAPS9` (`MaxTextureWidth` at `0x58`, `TextureCaps` at `0x3c`, as the asm reads them).
