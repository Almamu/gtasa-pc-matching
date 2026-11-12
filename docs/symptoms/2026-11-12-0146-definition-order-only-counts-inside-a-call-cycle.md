# Definition order only decides a callee's inline cost inside a call cycle

Family: calls

**Symptom:** a same-file callee is moved after its caller, as
[2026-11-12-0102](2026-11-12-0102-a-callee-defined-after-its-caller-is-inlined-before-its-own-inlines.md) suggests, but
the logging compiler still gives it its compiled cost (`cost78` well above 0) and the call stays out of line.

**What it is:** cl compiles a callee before its caller whatever order they're defined in. Only when the two are in a call
cycle does one of them have to be compiled first, and that's when the definition order counts: the callee that isn't
compiled yet is scored `go=1 cost78=0 early=-1`. A three-function test at `/O2` shows both: with `f` calling `g` and
`h`, and `h` calling `f` back, all three defined in that order, `f -> g` scores `cost78=65` (`g` already compiled, though
defined after `f`) and `f -> h` scores `cost78=0`. `RenderWaterRectangle` and `SplitWaterRectangleAlongYLine` (#1685)
call each other, which is why the order worked there.

Seen not to work, as there's no cycle:
- `D3D9RenderPreLit` calling `D3D9RenderNotLit` (CustomCarEnvMapPipeline.cpp, #837): `cost78=82 early=77 weighted=77`
  against inlT 74 with NotLit defined before or after PreLit.
- `CQuadTreeNode::FindSector` (#1803) and `sub_710ba0` (StencilShadows.cpp, #1525): those issues had already found that
  moving the callee changes nothing.

And a cycle that scores `cost78=0` but still isn't inlined: `COctTree::empty -> RemoveChildren` (#702), where
RemoveChildren's `delete` reaches `~COctTree`, which calls `empty` again. cl gives `go=1` and emits a call, with no `ERR:`
line, in every order tried.

**Try:** before moving a definition, check whether the callee can reach its caller again (directly, through a
destructor, a `delete`, or a callback the file defines). If it can't, its position in the file won't change its score:
look at the call site's weight instead.
