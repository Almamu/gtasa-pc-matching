# 2026-11-23: #3750 (hdr) landing tpl's `#pragma hdrstop` precompiled header

**Asked:** land tpl's branch `tpl-pch-hdrstop-wip` (journal 2026-11-23-0930-tpl-*): merge main into it, find a backed
payment for StencilShadows.cpp's RenderStencilShadowVolumes (710d50), which still differs with the 18 symbols paid in
the precompiled header, and check every fragile function, `.bss` and the VS.NET 2002 project.

**Baseline** (main 73a51dc49, built in this worktree: `matches`): `link7.py --compare` 811 of 11810 functions out of
place, in 147 of 470 objects. The branch merged with main (0fd9dd462): try-func on StencilShadows.cpp, 710d50 alone
differs.

**Notes as I go:**
- 710d50's top-of-file map on the merged branch (`count-windows.py --only StencilShadows --shifts -32:31`): matches at
  -32..-4 and +7..+21, as tpl had.
- il-dump of StencilShadows.cpp, main against the branch: the named symbols that differ are 4, all +11: CRect's
  4-float constructor (12625), `TempBufferRenderIndexList` (13240) and two CSprite2d members, which come in through
  loadingscreen.h's `#include "../Renderer/sprite2d.h"`, the last header of the precompiled header. They sit after
  weather.h's 10 and tag.h's 1 and before loadingscreen.h's 7. `TempBufferRenderIndexList` is 710d50's key in the
  precompiled header (2026-11-21-1049's table), so the payment put the key 11 on: fmc's lesson
  (2026-11-23-0600-*) again. The instances' 18 were numbered at the very end of main's `.pch`, after it.
- weather.h's and tag.h's 11 taken out and 11 scratch externs put right after loadingscreen.h's sprite2d.h include:
  710d50 matches. Split x before the include and 11 - x after it: matches for x = 0..7, differs for 8..11. So at most 7
  of the 18 can come ahead of the key.
- What Android's loadingscreen.h has after its includes that ours lacks: `extern "C" bool bLoadingScene;` ("defined in
  streaming.cpp"), `void Pump_SwapBuffers();` ("defined in Main.cpp"), and the in-class inline `Pump()` (the DWARF's
  loadingscreen.h has `static void Pump();` between NewChunkLoaded and SetChunksToLoad). As declarations only they're 3,
  so 10 after the key and 8 ahead: one short. With Pump's Android body they're 7 (14 after the key), and 4 go ahead:
  two of weather.h's five `Stored_` statics (Stored_OldWeatherType and Stored_NewWeatherType, Android's first two), tag.h's
  CreateTagPipeline out. il-dump: `TempVertexBuffer` 68985 as main's, `TempBufferRenderIndexList` 13244 (+4).
  `bLoadingScene` is plain `extern bool` here: PC's is `?bLoadingScene@@3_NA`, C++ linkage, and our streaming.cpp
  defines it so.
