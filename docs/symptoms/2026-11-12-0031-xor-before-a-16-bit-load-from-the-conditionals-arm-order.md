# xor before a 16-bit load comes from the conditional's arm order

Family: flow

**Symptom:** a 16-bit member that a conditional expression picks against a call's int result is loaded as
`xor eax, eax; mov ax, [member]` in the original, where cl gives a plain `mov ax, [member]` (the rest the same, with
everything after it shifted by two bytes). Casts, locals of other widths and an if/else don't produce the xor. Seen in
`CAETwinLoopSoundEntity::PlayTwinLoopSound` (4f2cb0, #136): `StartPercent = m_StartPercentFirst == -1 ?
GetRandomNumberInRange(0, 99) : m_StartPercentFirst;`.

**Try:** turn the test round so the member is the first arm: `m_StartPercentFirst != -1 ? m_StartPercentFirst :
GetRandomNumberInRange(0, 99)`. That gave the xor at both sites and matched.
