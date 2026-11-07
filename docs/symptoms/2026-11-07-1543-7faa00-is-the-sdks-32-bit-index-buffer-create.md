# 7faa00 is the SDK's _rwD3D9IndexBuffer32bitsCreate, and three d3d9device labels were wrong

Family: game

**Symptom:** [where rwcore.lib's D3D9 objects are](2026-11-07-1054-rwcores-d3d9-driver-objects-in-the-game.md) says the
game lacks `d3d9device.obj`'s `_rwD3D9IndexBuffer32bitsCreate` and that its `RwD3D9IndexBufferCreate` (7faa00) differs.
It's the other way round: 7faa00 (label `_RwD3D9IndexBufferCreate_?`, nothing calls it) has `_rwD3D9IndexBuffer32bitsCreate`'s
bytes exactly (`D3DFMT_INDEX32`, `shl edx, 2`), and the SDK's 16-bit `RwD3D9IndexBufferCreate` isn't in the game, as the
game has its own at 4c9970, which calls `gtaD3D9IndexBufferCreate`. The label at 7f8300, `__rwD3D9TestState`, is
`_rwD3D9BeginScene` (its one caller is `rwD3D9RasterRenderGeneric`, 4ca5a0), and the bss labels `pD3D_presentationParams`
and `winHandle` are the SDK's `Present` and `WindowHandle`.

**Try:** #341's part 3 renamed them across `asm/` to the SDK object's symbols (`__rwD3D9IndexBuffer32bitsCreate`,
`__rwD3D9BeginScene`, `_Present`, `_WindowHandle`), as the name check failed on the last two.
