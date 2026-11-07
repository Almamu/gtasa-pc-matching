# An fsub of two constants is a const float

Family: floats

**Symptom:** `fld dword ptr [1.0]`, `fsub dword ptr [0.05]` and the result stored to a stack slot, where two literals would
have been folded into one. Locals assigned a literal fold too, so `float MinLight = 0.05f;` gives `fmul [0.95]`.

**Try:** a file-scope `static const float` with that value: it stays in `.rdata` and isn't folded. It took
`sub_553e40` (`CRenderer::SetupVehiclePedLights`) to a match. If the operand's in `.data` instead, it's a plain `static float`, as
with `CRenderer::ConstructRenderList`'s 80, 250 and 2.2.
