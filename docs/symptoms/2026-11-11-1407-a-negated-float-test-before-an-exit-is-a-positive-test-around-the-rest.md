# A negated float test before an exit is a positive test around the rest

Family: floats

**Symptom:** a match has `if (!(x > c)) continue;` or `if (!(d <= r)) return;`, because the plain `x <= c` or `d > r` takes
the other flags (`2026-11-08-1940-not-less-than-is-not-greater-or-equal.md`, `2026-11-09-0841-not-greater-is-je-less-or-equal-is-jp.md`).
Seen in `IKChain_c::MoveBonesToTarget` (`6178b0`, three `continue`s), `CPlayerPed::EvaluateTarget` and
`EvaluateNeighbouringTarget` (`60d020`, `60d1c0`, `return`s), and the last test of `CCarEnterExit::IsRoomForPedToLeaveCar`
(`6504c0`, `ZCeiling == 0.0f || !(ZCeiling < ZFloor)`).

**Try:** the test written the way it reads, `if (x > c) { ... }` or `if (d <= r) { ... }`, with what follows nested inside
it, or the whole condition turned round with no negation (`if (ZCeiling != 0.0f && ZCeiling < ZFloor) return false; else
return true;`). All four matched byte for byte (#755, #834, #713). In `EvaluateNeighbouringTarget` the nesting also made
Android's `-ABS(OrientationDiff)` match in both directions, which the early-return form needed `-(-OrientationDiff)` for.
The `else` in `IsRoomForPedToLeaveCar` is needed: without it the block layout changes (165 bytes).
