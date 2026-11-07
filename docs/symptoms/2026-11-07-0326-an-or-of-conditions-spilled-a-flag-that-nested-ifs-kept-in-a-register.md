# An `||` spilled a flag that nested `if`s keep in a register

Family: locals

**Symptom:** the frame is 4 bytes too big and a `bool` goes through a stack slot, with `mov byte ptr [esp + 28h], bl` and later
`mov bl, byte ptr [esp + 28h]`, as in `FxSystem_c::Update` with `if (dist >= cullDist || !IsVisible()) culled = true;`.

**Try:** nest the tests, setting the flag in both places: `if (dist < cullDist) { if (!IsVisible()) culled = true; } else culled =
true;`. The flag stayed in `bl`, a float went to the argument's old slot, and the function matched.
