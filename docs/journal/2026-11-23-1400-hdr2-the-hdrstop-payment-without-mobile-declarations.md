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
