# A flag set by an `if` where Android ORs or assigns a comparison

Family: order

**Symptom:** the original keeps a `bool` in a stack slot with `mov byte ptr [esp+64h], 0` / `jbe` /
`mov byte ptr [esp+64h], 1` and, in a loop, `test al, al` / `je` / `mov byte ptr [esp+64h], 1` after each call; Android's
`b = time > t;` and `b |= f();` give `seta` and `or`. `CPickup::Update` (`457410`, #47: the mines' `bMineExplodes` and
`bTouchingSomeOne`).

**Try:** `b = false; if (time > t) b = true;` and `if (pVeh && pVeh->IsSphereTouchingVehicle(...)) b = true;`. The
function stays a draft for its registers, but both loops then had the original's instructions.
