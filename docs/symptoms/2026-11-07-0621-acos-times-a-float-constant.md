# acos times a float constant

Family: floats

**Symptom:** the original calls `acos` as a function (`sub esp, 8`, `fstp qword ptr [esp]`, `call sub_822394`) and then
multiplies by a `dword` constant (`fmul dword ptr [_radToDeg]`, 57.29578f). `acos(dot) * 180.0f / rwPI` keeps the call but
folds the constant to a `qword` 57.29577951..., and `acosf(dot)` gives the right constant but turns into the `__CIacos`
intrinsic, with no call to `sub_822394`.

**Try:** convert the result to float before the product: `(RwReal)acos(dot) * 180.0f / rwPI` matched in
`CameraElAzPosFromLTM` (skeleton.cpp), with `_acos` going to `sub_822394`. VC7's `math.h` has no `float acos(float)`
overload, so the float has to come from a cast or a float local.
