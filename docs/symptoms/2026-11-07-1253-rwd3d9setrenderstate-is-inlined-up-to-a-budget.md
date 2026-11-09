# The 9044 compiler stops inlining RwD3D9SetRenderState partway through a function

Family: calls

**Symptom:** `_rwD3D9RenderStateOpen` and `_rwD3D9RenderStateReset` (`d3d9rendst.c`, #341) set some thirty render states
in a row. The original has `RwD3D9SetRenderState`'s body (the cache compare, the `changed` flag, the append to
`RenderStateChanges`) for the first fifteen or so and `call _RwD3D9SetRenderState` for the rest (from `D3DRS_STENCILMASK`
on), where cl 13 at `/O2 /G5 /d2inlS100` inlines every one: 0xaf0 bytes against 0x640, and 0xc30 against 0x710.
`_rwD3D9RWSetRenderState` likewise inlines the address and blend setters and calls the others, where cl inlines more.

**Try:** nothing found: it reads as the 9044 compiler's inlining budget per function running out. They stay drafts.
Some of the same file's setters write the cache with no compare (`RenderStateCache[s].value = v` and the `changed` test
only), where the state is known to have changed; that's a macro of its own (`RENDERSTATESETCHANGED` in the file), not
an inlined `RwD3D9SetRenderState`.
