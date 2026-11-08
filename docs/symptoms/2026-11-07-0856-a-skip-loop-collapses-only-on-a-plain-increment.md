# A skip loop collapses only on a plain increment

Family: loops

**Symptom:** a loop that skips bytes of a member pointer is gone from the original, which adds `(UInt8)(16 - i)` to the member
once (`mov al, 0x10 / sub al, dl / movzx edx, al / add edx, esi`), and ours keeps `inc edx / dec eax / jne`.
`CRunningScript::ReadTextLabelFromScript`'s case 15 did this with Android's `CTheScripts::ReadInt8FromScript(PCPointer)` as the
loop's body, thrown away.

**Try:** write the body as `PCPointer++`. `cl` then replaces the loop, while the inlined read with its unused result stays one,
though both promote the member to a register in the same way. That one change also closed the rest of the function's diff, as
its size had moved everything after it.
