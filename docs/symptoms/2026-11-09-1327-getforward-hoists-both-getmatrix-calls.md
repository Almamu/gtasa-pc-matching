# GetForward() hoists both GetMatrix calls

Family: order

**Symptom:** a sum of two products each through an out-of-line `GetMatrix()`: the original makes both calls first
(`call`, `mov ebx, eax`, `call`) and then does all the float work (`fmul [eax + 14h]`, `fmul [ebx + 10h]`, `faddp`),
where yours calls, multiplies, spills the product to a new stack slot, calls again and `fadd`s it back, with a frame 4
bytes bigger. `CPhoneInfo::Update` (454340, #46), with Android's `vecDiff.x * pEntity->GetMatrix().xy + vecDiff.y *
pEntity->GetMatrix().yy`.

**Try:** reach the members through the vector accessor, `GetMatrix().GetForward().x` and `GetMatrix().GetForward().y`.
That matched at once; swapping the products or the operands of each changed nothing.
