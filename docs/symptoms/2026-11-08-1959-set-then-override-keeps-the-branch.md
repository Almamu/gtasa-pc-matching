# Set then override keeps the branch cl would make a sete

Family: flow

**Symptom:** a value picked from two constants is `mov esi, 0x10; jne; mov esi, 0x18` in the original, where Android's
`if (x) flags = A; else flags = B;` gives `xor ecx, ecx; test; sete cl; lea ecx, [ecx*8 + 0x10]`.

**Try:** assign the first constant and override it: `flags = ABA_FLAG_ISPARTIAL; if (!ScriptParams[0]) flags =
ABA_FLAG_ISPARTIAL | ABA_FLAG_ISFINISHAUTOREMOVE;`. In `CRunningScript::ScriptTaskPickUpObject` (46af50, #29) that left
only the copy protection's rewrites (it's `--equivalent`). An `if (x == 0) ... else`, a `?:`, a `bool` local or a
smaller type didn't.
