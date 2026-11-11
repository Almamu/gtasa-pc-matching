# Merging two asm files gives a reference to the other's label a cs: prefix

Family: tools

**Symptom:** after folding one row of `config/functions.csv` into the row before it (its asm file appended to the other's,
the `extern`s that are now in the same file dropped, and its line taken out of `config/link.txt`), the build is a few
bytes long and every call past it is off by that much. ML puts a `2E` (`cs:`) prefix on a memory operand that names a
label of the same code segment, which it doesn't do for an `extern`: 692550's `movzx ecx, byte ptr [ecx + loc_6925b0]`
and `jmp dword ptr [ecx*4 + loc_6925a0]` grew by a byte each once nullsub_102's jump tables were in the same file.

**Try:** write those instructions the way gen-asm writes a reference to a table in its own file: the opcode bytes, then
`dd offset` the label (`db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x6925a0]` and `dd offset loc_6925a0`). A `call` or
`jmp near ptr` to a label that's now local is the same length as it was, so those can stay. Compare the merged object's
`.text` size with the row's before building.
