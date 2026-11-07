# The functions filed under rtbmp.cpp are five SDK objects

Family: game

**Symptom:** #355 (`RenderWare/tool/bmp/rtbmp.cpp`) lists 43 functions from `7ce990` to `7ec780`, but only two are in the
SDK's `rtbmp.obj` (`rtbmp.lib`): `RtBMPImageWrite` and `BMPWriteRow` (labelled `BMPWriteBits?`). Its other two,
`RtBMPImageRead` and `BMPImageSetSpan`, were filed under rtanim (#354). The rest are, in order, `rtdict.obj`'s eighteen
(`7ced40`-`7cf5ff`), `rtpng.obj`'s seven (`7cf600`-`7cfdff`, the libpng 1.0.12 it calls follows), `rtquat.obj`'s eight
(`7eb5c0`-`7ebd4f`), `rtslerp.obj`'s seven (`sub_7ebd50` to `sub_7ec5e0`: `RtSlerpCreate`, `RtSlerpInitialize`,
`RtSlerpDestroy`, `RtSlerpGetMatrix`, `RtSlerpSetLerp`, `RtQuatSetupSlerpCache`, `RtQuatSetupSlerpArgandCache`, with the
same sizes in the same order as the SDK object's and Android's `rtslerp.cpp`), and `RwStreamSetFreeListCreateParams`,
`bastream.obj`'s first function.

**Try:** they're compiled in `src/RenderWare/tool/{bmp,dict,png,quat,slerp}/` (#355). The `functions.csv` rows still say
`rtbmp.cpp`; `try-func.py` takes only the size from there.
