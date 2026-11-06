# RtAnimInterpolatorInfo has a field the RW36 header doesn't

Family: game

**Symptom:** `RpAnimBlendPluginAttach` fills a structure of 0x30 bytes, with `0x24` third, but `rtanim.h` in `deps/` has
`animKeyFrameSize` commented out, so `interpInfo.animKeyFrameSize` doesn't compile.

**Try:** a structure of this build's layout in the source file, cast at the call to `RtAnimRegisterInterpolationScheme`
(`AnimBlendInterpolatorInfo` in `src/Game/Animation/RpAnimBlend.cpp`).
