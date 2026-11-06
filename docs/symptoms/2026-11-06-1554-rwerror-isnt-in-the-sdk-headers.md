# RWERROR isn't in the SDK's headers

Family: tools

**Symptom:** RenderWare's error sites store a plugin ID and `_rwerror`'s result in a local `RwError` and call `RwErrorSet`
with it (`mov dword ptr [esp + 8], 2`, `call _rwerror`, `call RwErrorSet`), but `RWERROR` is only in `rpdbgerr.h`, which
includes an `rpplugin.h` the SDK doesn't ship, so it can't be included.

**Try:** define release `RWERROR` as `rpdbgerr.h` has it, with `rwPLUGIN_ID` for the file's plugin: the world plugin's is
`rwID_WORLDPLUGIN` (2), as in `bamatlst.c` (#340). The error codes (`E_RW_NOMEM` 0x80000013, `E_RW_BADVERSION` 0x80000004)
are in `rwplcore.h`, and the memory hints are `rwMEMHINT*` with the chunk or plugin ID (0x01030008 is
`rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_MATLIST`).
