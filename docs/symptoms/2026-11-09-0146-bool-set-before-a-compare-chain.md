# A bool set before a compare chain, then cleared

Family: flow

**Symptom:** the original loads `mov bl, 1` between the first `cmp` and `je` of an `||` chain, and the arm then clears
it (`xor bl, bl`) unless a test passes, where ours sets it in the else arm and with a `mov bl, 1` in the then arm
(CCamera::UpdateTargetEntity, 50c360, the cinema camera's InObbeCamCanGoIntoUpdateLoop).

**Try:** set the bool first and clear it in the arm: `InObbe = true; if (mode == MOVIECAM8 || mode == MOVIECAM7) { if
(state != PED_ARRESTED) InObbe = false; ... }`, with the chain's tests in the asm's order. Android's `if (state ==
PED_ARRESTED) InObbe = true; ... else InObbe = true;`, an if/else and a plain assignment all came out otherwise. In the
same function, `mov [esp+N], 1; jmp past` straight after a condition, where Android has `if (A) flag = true; else if
(B) {...}`, came from `if (A) flag = true; if (!flag && B) {...}`.
