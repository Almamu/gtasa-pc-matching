# Six nops as loop padding

Family: tools

**Symptom:** a function that's right but for its loop padding, which is `90` six times in the original and `8D 9B 00 00 00 00`
(`lea ebx, [ebx]`) here. Seen in `InteriorGroup_c::ContainsInteriorType` (`595250`). Every other 6-byte padding in that chunk is the `lea`.

**Try:** leave it a draft, as with [some-of-the-original-isnt-what-cl-emits](2026-11-06-2358-some-of-the-original-isnt-what-cl-emits.md).
`__asm { _emit 0x90 ... }` in front of the loop doesn't help: the `__asm` block adds a frame slot for `this` and a stack reload, and the
padding's still there.
