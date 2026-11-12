# Any declaration Camera.cpp gains ahead of it flips Process_DW_CamManCam

Family: tools

**Symptom:** a copy of a getter Camera.cpp would emit if it read a global through Android's inline (`CRenderer::GetLodDistanceScale`
at `5099b0`, `CPostEffects::SpeedFXDisableForThisFrame` at `5099e0`) matches once the getter is declared and used, but the full
build then differs by 113 bytes in `CCam::Process_DW_CamManCam` (`51b120`): its stack slots move, as with nunt4's three
`TimeCycle.h` setters. Two inline declarations, one in `Renderer.h` and one in `PostEffects.h`, are enough, wherever they sit in
the header, as Camera.cpp includes both well ahead of the function.

**Try:** leave such a getter out of the header and its copy in asm, and say so: `Process_DW_CamManCam` has no pad to re-tune, and
its slot order only came right at the declaration count it has. A getter that's already declared (`CCutsceneMgr::UsesLodMultiplier`,
`5099f0`) costs nothing and goes in. When scanning for functions with no row in `config/matched`, count the addresses in its
`funclets` column as matched too: the `eh_unwind_*` slots of matched functions are recorded there, not as rows of their own.

**Also (2026-11-12, dc4):** a body for matrix.h's `CMatrix::Scale(float, float, float)`, which only had a declaration, flips
it the same way (113 bytes), with the #1259 and #1602 pads. Its copy (`5a2e60`) stays in asm.
