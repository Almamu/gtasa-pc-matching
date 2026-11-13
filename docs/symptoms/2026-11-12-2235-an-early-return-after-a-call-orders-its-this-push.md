# An explicit return after a call keeps `push this` ahead of `mov ecx`

Family: calls

**Symptom:** at two calls of the same member function (same object, same `this` argument) in different arms of an
if/else-if chain that all fall through to one `return`, cl sets ecx before the last push (`mov ecx, offset g_fx; push
edi`), where the original pushes first (`push edi; mov ecx, offset g_fx`). The other arms' calls, made once each, come
out in the original's order. `CVehicle::AddWheelDirtAndWater` (6d2d50), its two `g_fx.AddWheelSpray` calls.

**Try:** end the first arm with its own `return` (Android lets it fall through to the shared one): in 6d2d50 a
`return NO_BURNING_RUBBER;` after the first spray gave both calls the original's order. The same return after the last
spray instead changes the function's size. This extends #1924's note (cl orders `mov ecx` before the last push at a call
shared between branches).
