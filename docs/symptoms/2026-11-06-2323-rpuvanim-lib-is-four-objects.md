# rpuvanim.lib is four objects, and #353's last function is rtanim's

Family: game

**Symptom:** `config/functions.csv` lists 44 functions under `RenderWare/plugin/uvanim/rpuvanim.cpp` (`7cb940`-`7ccc80`).

**Try:** the SDK's `rpuvanim.lib` has `rpuvanim.obj` (`7cb940`-`7cc530`, 27 functions), `param.obj` (`7cc560`-`7cc760`),
`stdkey.obj` (`7cc810`-`7cc9d0`) and `linear.obj` (`7cc9f0`-`7ccc50`), each with the game's bytes for all its functions
once the relocations are masked, and their symbols name the placeholders: `sub_7cc760` is
`RpUVAnimParamKeyFrameDataInitFromMatrix`, `sub_7cc810` `RpUVAnimKeyFrameInit`, `sub_7ccc50`
`RpUVAnimLinearKeyFrameDataInitFromMatrix` and `UVAnimRead_internal` the static `CreateDummyAnim`, as in Android's
source. `RtAnimAnimationFreeListCreateParams` (`7ccc80`) is the first function of `rtanim.lib`'s `rtanim.obj`, so it
went to `src/RenderWare/tool/anim/rtanim.c`. The data labels `UVAnimOffset` and `__rpUVAnimParamInterpolatorInf` were
renamed to the objects' `_RpUVAnimMaterialGlobals` and `__rpUVAnimParamInterpolatorInfo`, and `unk_c978f4`'s 8 bytes
split into the free list and `rpUVAnimModule` (`unk_c978f8`) (#353).
