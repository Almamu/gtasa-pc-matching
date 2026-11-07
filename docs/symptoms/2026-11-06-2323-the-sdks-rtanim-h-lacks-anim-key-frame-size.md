# The SDK's rtanim.h lacks the interpolator info's animKeyFrameSize

Family: data

**Symptom:** a function reading `anim->interpInfo` uses an offset one field off from the SDK header's
`RtAnimInterpolatorInfo`, or an interpolator info in the game's data (`__rpUVAnimLinearInterpolatorInfo`, `8ded84`) is
0x30 bytes with two sizes (`0x20`, `0x20`) before the callbacks where the struct has one. The shipped
`include/d3d9/rtanim.h` has the field commented out (`//RwInt32 animKeyFrameSize;`), but `rtanim.lib`, `rpuvanim.lib`
and the game were built with it: `CreateDummyAnim` (`7cbe00`) reads it at `[edx + 8]`.

**Try:** `src/RenderWare/tool/anim/rtanim.h` is the SDK's header with the field back in and the same `RTANIM_H` guard.
Include it after `rwcore.h` (and `rpworld.h`) and before any SDK header that includes `<rtanim.h>`, such as
`rpuvanim.h` or `rphanim.h`, which then skips its own (#353). `RpAnimBlend.cpp` (#536) declares a struct of its own
with the field instead.
