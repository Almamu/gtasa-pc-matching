# One call of an inlined function stays a call

Family: calls

**Symptom:** The original inlines a small function everywhere but one call: `sub_710ba0` (find an entity's stencil shadow)
is inlined into `sub_7116E0`, `sub_711730` and `CStencilShadows__ListEntities`' sector passes, but called from that
function's vehicle loop (`push ebx / call 710ba0 / add esp, 4`). cl 13 inlines it there in every form tried: `inline` or
not, defined before the caller or after it (cl compiles the whole file before inlining), and with the sector passes
written out, a `__forceinline` helper or taken out.

**Try:** Put the body in an inline the other callers use, and make `sub_710ba0` a wrapper around it, defined between
`#pragma auto_inline(off)` and `#pragma auto_inline(on)`. The pragma keeps the wrapper itself from being inlined, and its
own body still inlines the helper, so all five functions match. It's a FAKEMATCH (#1525). `#pragma inline_depth(0)` before
the call stops every inline in the function instead.
