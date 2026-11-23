# 2026-11-23: #3750 (hdr2) the hdrstop precompiled header's payment, without mobile-only declarations

**Asked:** make #3905 landable. The maintainer held it: part of hdr's 18-symbol payment in loadingscreen.h is mobile
(Pump, IsPaused, Paused, SetChunksToLoad, Pump_SwapBuffers). Remove those, keep bLoadingScene and weather.h's Stored\_
statics, check whether PC has m_nChunksToLoad, and re-pay with PC-plausible backed declarations.

**Notes as I go:**
- Merged origin/main (2c8ed268d) into the branch, no force-push.
- m_nChunksToLoad: PC has none. loadingscreen.cpp's data row 8d093c is m_currDisplayedSplash, m_numChunksLoaded and
  m_chunkBarAppeared, 12 bytes back to back (config/data/Game/FrontEnd/loadingscreen.csv), where Android's definitions
  put `m_nChunksToLoad = 140` between the last two (Android's loadingscreen.cpp:44-46). PC's NewChunkLoaded divides by
  the literal 140 (our loadingscreen.cpp:474). So it goes too.
- After sprite2d.h's TempBufferRenderIndexList (710d50's key) the pool is empty: header-pool.py gives nothing for
  sprite2d.h or dma.h, and for loadingscreen.h only DoPCScreenChange/2 (Android's two arguments; PC's has one). Only
  bLoadingScene (PC's, streaming.cpp) is left there.
- That extern in our sprite2d.h is ours alone: Android's sprite2d.h and the DWARF's have no TempBufferRenderIndexList;
  Android declares it in Sprite.h (:21) and every one of our 16 units that use it includes Sprite.h already.
- So no PC-plausible payment fits with the key in sprite2d.h: at most 7 ahead of it (hdr's split) and 1 after it is 8
  of 18. With the extern gone (Android's sprite2d.h), TempBufferRenderIndexList takes its number from Sprite.h in each
  unit's own text (StencilShadows.cpp includes Sprite.h first), 710d50's key leaves the precompiled header, and the
  `.pch` is 19 short instead of 18: 18 instances and the extern. Then the payment can sit anywhere after weather.h's
  audio headers (col's 4e6f60 limit), and that pool is exactly enough: weather.h's five Stored\_ statics (Android's
  weather.h:87-91, 10), PC_PlantsMgr.h's two `_ProcessEntryCollisionData` (the DWARF's PC_PlantsMgr.h, 2 and 4),
  tag.h's `RenderCB` (Android's tag.h:51, 2) and bLoadingScene (1). tag.h's `CreateTagPipeline` (1) stays out:
  with it the pool is 20, one too many, and bLoadingScene (PC's) is the one to keep. Neither RenderCB nor
  CreateTagPipeline is defined by libGTASA or PC (PC renders tags through RenderTagForPC, 49ce40): both are tag.h
  declarations both builds carried.
- il-dump of the 14 fragile units, by name, against the branch as hdr left it (which matches, merged with main): every
  unit's own symbols +0 but StencilShadows.cpp's, +1 (TempBufferRenderIndexList is its own symbol now, 13244 to
  68986). The precompiled header's symbols after weather.h move by the running total (CPool's GetSlot +14, CRect's
  +14, CSprite2d's +13, bLoadingScene +13, CLoadingScreen::Pause +8, CShopping +12, CTagManager +12, CWeather::Init +6).
- try-func on all 14 fragile units: 0 failed each, 710d50 included.
- Gates on 8845dffc6 (main 2c8ed268d merged): build.py `matches` (23343eaae1b8ec10, the patched exe's sha256 equal),
  try-func --all 0 failed, `--nonmatching --link-only` built, check-relocation 0 bytes differ with no pointer to
  explain them, `link7.py --nonmatching --check` exit 0, gen-ide.py --check exit 0, check-build-tools 0 problems.
  `link7.py --compare`: 807 of 11810 functions out of place in 146 objects, `.bss` 239 of 241 objects as the
  original's, COMDATs from a misplaced run 7: all as hdr's payment had them.

**unc's GetCurrentTime** (journal 2026-11-23-0606-unc-*): the hdrstop arrangement doesn't bear on it. `/Yc` through
the pragma changes when the pool members get instantiated, not what the precompiled header holds or in what order:
both ways AnimBlendAssociation.h comes in through AnimManager.h with no windows.h ahead of it, as precompiled.h leaves
GenericGameStorage.h (and so windows.h) out because windows.h's MoveMemory macro breaks MemoryMgr.h's. What would
give every unit replay.cpp's `GetTickCount` name is windows.h ahead of AnimManager.h in the precompiled header, which
is a header-list change of thousands of symbols in every unit and needs the MoveMemory clash solved first: not free,
so not done here.
- Fragile map on 8845dffc6 (`count-windows.py --shifts -16:15`, against its own matching build): every function
  matches at 0. Room: 4e6f60 -0..+7, 430050 -8..+15, 51a740 -12..+0, 52fe10 -1..+1, 5bd830 -2..+15, 55a780 -0..+1,
  5f8180 -1..+4, 710d50 -16..+5 (hdr's payment: -16..+3), 4e4840 -16..+14; 41da30, 42f3c0, 49b6a0, 518500, 51b120,
  51b850, 4c2610, 4087e0, 6f8170 and 4e6c30 -16..+15. All as hdr's map but 710d50, which has two more.
- Merged main again (739d45ce6: def's #3913, cvc's #3911, unc's #3910, docs) and ran every gate on that tree
  (471fe7e40): build.py `matches` (23343eaae1b8ec10, patched exe's sha256 equal), try-func --all 0 failed,
  `--nonmatching --link-only` built, check-relocation 0 unexplained, link7 --nonmatching --check exit 0, gen-ide.py
  --check exit 0, check-build-tools 0 problems; `link7.py --compare` 807 of 11810 out of place in 146 objects, `.bss`
  239 of 241, COMDATs 7 (main itself not rebuilt here for its own count).

**Learned:** when a precompiled-header key sits where no backed payment can reach, look at whether the key's own
declaration is ours alone. sprite2d.h's extern was a convenience from #666; moving it to Android's home (Sprite.h)
took 710d50's key out of the `.pch`, cost one symbol more, and let the payment sit anywhere after weather.h's audio
headers. il-dump by name against the matching branch, unit by unit, shows it at once: every unit +0, the one that
owns the moved symbol +1 on its own text, and only the precompiled header's symbols after the payment moved.
