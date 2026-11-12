# A loop with a counter of its own swaps base and index in the loops after it

Family: locals

**Symptom:** loops that index a pointer member (`pColDataA->m_pDiskArray[i].m_fRadius`) address it as
`[base + index]` (`mov [esi + edx + 8], edi`, `lea edx, [ecx + esi + 0x10]`) where the original has `[index + base]`,
in several loops at once, with every other instruction the original's. Brackets, an accessor (`GetDisk(i)`), pointer
arithmetic and the other counter `j` don't move it. Seen in `CCollision::ProcessColModels` (4185c0, #17), where
`TestLineOfSight` (417730, accepted as equivalent) has the same four swapped loads.

**Try:** give one of the loops a counter of its own (`for (int32 k = 0; ...)`, or a block-scoped `int32 k`): there it
was the first of the four disk loops, which then fixed all four. Where it was declared made no difference, but which
loop got it did: giving the second loop its own counter too fixed the order but moved that loop's counter out of `i`'s
stack slot. A new counter can flip other orders in the function (here the inlined `TestSphereBox` copies' y test); the
parentheses search from that state found the fix for those (brackets round both sides of a later comparison).

**Also:** a product that the original computes as `fld [constant]; fmul [x]` where cl loads x first with every operand
order and bracketing of a literal (`0.35f * r`) can want the constant as a `static const float` (file or function
scope); the constant's label then needs an alias row, which `--accept` writes.
