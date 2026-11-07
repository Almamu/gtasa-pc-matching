# Some of the original's code isn't what cl emits for it

Family: tools

**Symptom:** a function that's right but for encodings which `cl` picks the same way everywhere else. All of these were seen in
the original's bytes, against code whose instructions and registers are the same as ours:

- `COnscreenTimer::AddCounter` (`44cda0`) has `68 0A 00 00 00`, a 5-byte `push 10`, and `lea esi, [ecx + eax + 40h]`.
  `AddCounterCounter`, next to it and the same in source, has `6A 0A` and `lea esi, [eax + ecx + 40h]`, and matches.
- `CStuntJumpManager::Init` (`49ca50`) has `mov [esp], eax` as `89 04 24`, where `cl` gives `89 44 24 00` for a frame slot at 0.
  It ends a byte early, at `49caaf`, and the byte there is a stray `51`: the label `sub_49CAAF` starts on it, but that "function"
  would be unbalanced with its `push ecx`, and reads its flags at `[esp + 8]` as if it weren't there. The real `??_G` starts at
  `49cab0`, with the same first instructions as ours.
- `CPool<CStuntJump>::Empty` (`49c9a0`) has a 2-byte `lea ebx, [ebx]` as its loop padding, where `cl` has a 6-byte one, and its
  fill after the `ret` is `F6 FF 68 7C` and nops, which isn't padding.
- The base and index swaps of [pool-flag-reads-have-two-register-orders](2026-11-06-2348-pool-flag-reads-have-two-register-orders.md)
  and [pool-delete-lea-operands](2026-11-06-2259-pool-delete-lea-operands.md) look like the same thing.

**Try:** don't spend tries on these. Every change seen keeps what the code does, and some leave junk behind or move what follows
by a byte, which a compiler doesn't do, so something rewrote these after compiling. That's **unconfirmed**: what did it and how
many functions it touched aren't known. Counting the swaps across the pools' `New` (6 of 48) would be a place to start. Keep
such a function as a draft, with what differs, or `FAKEMATCH` it with `_emit` if the count ever matters.
