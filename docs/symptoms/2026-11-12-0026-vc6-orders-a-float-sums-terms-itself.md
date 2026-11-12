# VC6 orders a float sum's terms itself

Family: floats

**Symptom:** a RenderWare matrix function (`MatrixMultiply`, `MatrixInvertGeneric`, `_rwD3D9MatrixMultiplyTranspose`)
adds its products in an order of the original's own, and loads the other operand of some products first.

**Try:** nothing found yet. Under VC6 the source's order of a sum's terms, brackets round them, and the order of the
terms written exactly as the original's x87 code adds them all give the same bytes; swapping a product's operands moves
some products and not others; `/G6`, `/Op`, `/Oa`, `/Ow`, `/Os` and `/Ox` don't help. Something other than the order in
the source decides it. Two things that did move x87 code in `RtAnimInterpolatorAddAnimTime` (7cd8d0, 422 to 281 bytes):
a loop on a float local instead of a member (VC6 then keeps it on the x87 stack through the loop), and the SDK's
`RtAnimKeyFrameInterpolateMacro` for the call, which passes the time through the x87 stack (`fld`, `push ecx`,
`fstp [esp]`) where the call written out pushes it as an integer.
