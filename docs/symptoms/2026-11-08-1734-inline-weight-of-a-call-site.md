# The logging compiler on game code: an operator inlined at one site and called at another

Family: calls

**Symptom:** the original calls an inline's out-of-line copy at one site (`call 40fe60`, `operator-(const CVector &,
const CVector &)`) and inlines it elsewhere in the same function, where `cl` inlines both.

**Try:** `tools/logging-cl.py` works on game files (`/nologo /c /O2 /Gy /GX /MT /Isrc /Ideps/rw36/RW36/Graphics/rwsdk/include/d3d9
/d2Fgbuild/x.log /Fobuild/x.obj src/...`, about a minute for Ped.cpp). In `CPed::PositionPedOutOfCollision` (5e0820, #23)
it scores `CPlaceable::SetPosition` at `weighted` 44-60 in the side tests (inlined, as in the original) and 82-368 in
the earlier and rarer ones (called, as in the original), so `weighted` grows as a block gets rarer; the car-node
`operator-` scores `early=14 weighted=29`, well under the 74 that keeps it out. Reversing the comparison, setting the
flag before it, adding a test to it and making its `else if` a plain `if` didn't move it: still a draft.
