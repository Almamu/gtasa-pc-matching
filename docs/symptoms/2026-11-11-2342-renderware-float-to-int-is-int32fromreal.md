# RenderWare's float to int conversions are rwplcore.h's int32fromreal

Family: x87

**Symptom:** a RenderWare draft built with VC6 (#1832) calls `__ftol` where the original converts in line with
`fnstcw`, `or ah, 0ch`, `fldcw`, `fistp` and `fldcw` again, after storing the value to a stack slot and loading it back
(`fstp [esp + n]`, `fld [esp + n]`). The frame is smaller than the original's by the two control words and the result.
Seen in `RwImageSetGamma` (`803fe0`, baimage.c) and `RwImageResample` (`80c600`, baresamp.c), where Android casts with
`(RwInt32)`.

**Try:** the SDK's own macros from rwplcore.h, which an MSC build defines as the `int32fromreal` inline with that `_asm`
block: `RwInt32FromRealMacro(x)` for a plain conversion, `RwRealToFixed(x)` for `x * 65536.0f` converted, and
`RwRGBAFromRwRGBAReal(o, i)` for four quantized channels (`* 255.0 + 0.5`). With them `RwImageSetGamma` matched as it was
otherwise written. A cast is right only where the original calls `__ftol`.
