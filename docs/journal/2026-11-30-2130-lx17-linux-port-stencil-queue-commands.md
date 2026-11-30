# 2026-11-30: Linux port: the stencil test as the render queue's own commands (lx17, #4633)

Based on #4639 (lx15's stencil shadows), still open when this was made.

**Done:**

- `rq/RenderQueue.h` and `rq/RQCommands.inl` have four new commands after `rqDepthFunc` (`PC:`; Android's game
  draws no stencil, so its queue has none): `rqEnableStencil` (on or off), `rqStencilFunc` (the comparison as an
  `RQDepthFunc`, the reference, the mask), `rqStencilOp` (stencil fail, depth fail, pass, as `RQStencilOp`s) and
  `rqStencilWriteMask`. The command arrays are sized by `RQC_MAX`, so they grow with the table.
- `rq/RQEnums.h` has `RQStencilOp`, D3D9's `D3DSTENCILOP` order from 0; its handlers are in `rq/es2/RQES2State.cpp`
  next to `rqDepthFunc`'s, with `GLStencilOpFromRQ` (INCR/DECR wrap: `GL_INCR_WRAP`/`GL_DECR_WRAP`; the SAT ones
  clamp: `GL_INCR`/`GL_DECR`) and the depth test's `GLDepthFuncFromRQ` for the comparison.
- `barstate.cpp` queues them itself, as it does the depth test's: RenderWare's `RwStencilFunction` and
  `RwStencilOperation` are those enums' orders from 1.
- `renderer/glue/rwmbr_stencil.cpp`/`.h` are gone, and with them the reuse of `rqDebugMarker`'s slot.

**Verified** on Xvfb (Mesa llvmpipe), windowed 800x600, `GTASA_PORT_PLAY=1`: see the PR for the frames (the parked
BMX's stencil shadow behind Grove Street, before and after). The `-DGTASA_PORT_RENDERER=null` build doesn't build
RWMBR. Nothing in `src/`; matching gates: see the PR.
