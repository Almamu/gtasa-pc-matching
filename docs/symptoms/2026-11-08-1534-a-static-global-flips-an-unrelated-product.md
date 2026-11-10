# A file static flips an unrelated product's operands

Family: floats

**Symptom:** in `CBike::ProcessControlInputs` (`6be310`, #274), the mouse steering's
`fSteer += NewMouseControllerState.m_AmountMoved.x * flt_871304;` comes out as `fld flt_871304; fmul [mouse.x]` where the
original loads the mouse first, the same one-spot difference as `CQuadBike::ProcessControlInputs`'s draft. It depends
on how a global used much further down (`unk_c1c804`, the steering's signed square, only used by this function) is
declared: as `static float` the product flips; as `extern float` the product comes out right, but the store to it is
then scheduled before the next load of a member (`mov al, [esi+424h]`), where the original stores after it.

**Try:** nothing found yet: the operand order of the product, a cast, the static's place in the file, a function-local
static and the constants as function-local statics all leave it flipped. Left as a draft.

**Solved (#273, 2026-11-09):** in `CAutomobile::ProcessControlInputs` (`6ad690`) the same product,
`fSteer += mouse.x * fConst_87105c`, flipped the same way with the steering's square in a `static float` and came out
right with it `extern` (and then the store moved, as here). Reading the mouse through the pad's inline getter,
`CPad::GetPad(CtrlNum)->GetAmountMouseMoved().x` (it returns the `RwV2d` by value), in both the `!= 0.0f` test and the
product, with the static kept, matched the whole function. Bike.cpp's and QuadBike.cpp's drafts read
`NewMouseControllerState.m_AmountMoved` directly too: try the getter there.
