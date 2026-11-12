# VC6 pushes a call's arguments in each branch when each branch makes the call

Family: flow

**Symptom:** a RenderWare function built with VC6 (#1832) ends in a call after an if/else. The original pushes that
call's arguments at the end of each branch, then jumps to one shared block that does the rest (stores scheduled after
the pushes, then the `call`); VC6 joins the branches first and pushes once, so the stores come before the pushes and the
function is a few bytes shorter. Seen in d3d9vertexshaderutils.c's `_rwD3D9VSGetWorldViewMultiplyTransposeMatrix`
(7649d0) and `_rwD3D9VSGetWorldNormalizedViewMultiplyTransposeMatrix` (764b50), whose drafts set the last column and
called `D3DXMatrixTranspose` once after the `if`, and `_rwD3D9VSGetPointInLocalSpace` (764e70), which stored
`D3D9ActiveInverseTransform` once after its inner if/else.

**Try:** write the tail in each branch, as the file's matched functions already do (`D3DXMatrixTranspose` in both arms
of `_rwD3D9VSGetWorldMultiplyTransposeMatrix`). VC6 merges the common suffix itself and keeps the per-branch pushes.
All three matched that way, with two more changes the asm called for: the `RwMatrixMultiply`s take `matrix` last (the
original computes `worldView * matrix`, not `matrix * worldView`), `worldViewMatrix` is declared in the block that
uses it (with it at function scope VC6 kept the flags in a register for the orthonormal test where the original reloads
them), and the point is copied field by field (a struct assignment, `RwV3dAssign` or `memcpy` swaps eax and ecx).
