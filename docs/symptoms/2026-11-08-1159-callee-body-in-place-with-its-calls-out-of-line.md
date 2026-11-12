# A callee's body in place, with that callee's own inlines left as calls

Family: calls

**Symptom:** the original has `SplitWaterRectangleAlongYLine`'s body inside `RenderWaterRectangle` (`6ec5d0`) and
`RenderHighDetailWaterRectangle` (`6eb810`), but there it calls `CRenPar::Interpolate` out of line (`6e5280`), while the
function's own copy (`6ed6d0`, never called) inlines Interpolate. Marked `inline`, cl refuses it (the logging compiler
gives `cost78=703` with its Interpolates already inlined, `early=-1`); `__forceinline` takes it but inlines the
Interpolates too.

**Try:** unsolved. Writing the body out by hand gives the right calls: `RenderWaterRectangle` then comes within 5 bytes,
the original keeping the split line in a local it reloads for the second `RenderWaterRectangle` (a local in the source
makes cl merge the two branches instead). Both stay drafts.

**Solved (2026-11-12, fm13):** define the callee after its caller, as Android does: see
[2026-11-12-0102](2026-11-12-0102-a-callee-defined-after-its-caller-is-inlined-before-its-own-inlines.md).
RenderWaterRectangle matches that way; RenderHighDetailWaterRectangle gets the calls but stays a draft for its frame.
