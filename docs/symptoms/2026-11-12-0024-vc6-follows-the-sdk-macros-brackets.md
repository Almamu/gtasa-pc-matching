# VC6 follows the SDK macros' brackets: use the macro where RenderWare's source would

Family: floats

**Symptom:** a RenderWare function built with VC6 has the original's instructions but in another order or form around
plain member reads: float members copied through integer registers where the original uses `fld`/`fstp`
(`RwCameraStreamWrite`, 808d00, 64 bytes off), products loading the other operand first (`RwMatrixRotate`, 7f1fd0, 53
bytes; `RwMatrixScale`'s `rwCOMBINEPRECONCAT`, 7f22c0), or `fld 1; fsub m` where the original has `fld m; fsubr 1` and
the stores in another order (`RwMatrixQueryRotate`, 7f2720). Swapping operands, `*=` and bracketing single statements
didn't help, as rw16 also saw: VC6 compiles `scale * m` and `m * scale` alike.

**Try:** the SDK's macro for what the code does, whose brackets (`((_camera)->nearPlane)`,
`(o)->x = (((a)->x) * ( (s)))`) change VC6's code like redundant brackets change cl 13's. `RwCameraGetNearClipPlane`,
`RwCameraGetFarClipPlane` and `RwCameraGetFogDistance` for the three planes matched `RwCameraStreamWrite`;
`RwV3dScale(&unitAxis, axis, recip)` matched `RwMatrixRotate`, and `RwV3dScale` per row fixed `RwMatrixScale`'s
pre-concatenation; `RwMatrixSetIdentityMacro(&m)` followed by `RwV3dSub(&m.right, &m.right, &matrix->right)` for each
axis matched `MatrixQueryRotate`'s subtraction from the identity (VC6 folds the identity's constants through the local).
