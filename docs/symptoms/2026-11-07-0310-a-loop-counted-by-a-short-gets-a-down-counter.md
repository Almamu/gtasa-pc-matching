# A loop counted by a short gets a down counter

Family: loops

**Symptom:** the original keeps `i`, its `i * 0x20` and a third count on the stack that goes `dec eax; jne`, and the frame is 4 bytes bigger than
yours. With `int i` cl ends the loop on `cmp esi, 0x80; jl`, and a four-pass loop with no calls is unrolled.

**Try:** `Int16 i`, as Android has it. Both loops of `CTrailer::SetupSuspensionLines` went to the right form, with no `movsx` to show that it's
a short.
