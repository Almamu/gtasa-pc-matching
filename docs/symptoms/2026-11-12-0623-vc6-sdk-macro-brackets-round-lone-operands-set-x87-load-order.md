# VC6: brackets round a product's lone operands (as the SDK macros write them) set which operand x87 loads first

Family: floats

**Symptom:** a RenderWare float product loads the other operand first: the original has `fld [member]; fmul st(2)`
(member loaded, multiplied by a value already on the FPU stack) where VC6 gives `fld st(1); fmul [member]`, or
`fld [at.z]; fmul [up.y]` against VC6's `fld [up.y]; fmul [at.z]`. Swapping the operands changes nothing under VC6.
Seen in `VectorMultVectors` (7ed7d0, 13 instructions), `RtSlerpGetMatrix` (7ebf40, the rotation angle loaded before
`rep movsd`), `RwMatrixRotateOneMinusCosineSine` (7f1d00) and `MatrixInvertGeneric` (7f2160).

**Try:** write each product the way the SDK's vector macros expand, every operand bracketed: `((matrix->up.x) *
(scale))` (RwV3dScaleMacro / RwV3dIncrementScaledMacro), or bracket the one member, `(spSlerp->angle) * nDelta`. That
matched VectorMultVectors and RtSlerpGetMatrix (FAKEMATCH #1937, #1936) and gave every float instruction of
RwMatrixRotateOneMinusCosineSine. Where the SDK has a macro for the whole expression, use it instead:
`-RwV3dDotProduct(&src->pos, &src->right)` matched RwMatrixInvert's inlined MatrixInvertOrthoNormalized with no
FAKEMATCH. `helpers/rw3a/allprod.py` brackets every product of a region at once; `unwrap.py` then searches each
product's form.
