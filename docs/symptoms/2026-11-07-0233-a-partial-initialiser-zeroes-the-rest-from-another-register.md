# A partial initialiser zeroes the rest from another register

Family: locals

**Symptom:** a local array is zeroed with two zero registers, one element from one (`mov [esp + 1ch], esi`) and the
others from another (`xor ecx, ecx` / `mov [esp + 20h], ecx`...), and the whole function's registers differ from yours:
which register holds a count and which the constant 0 for the rest of the function. In
`CCustomRoadsignMgr::CreateRoadsignAtomicA` (#293), `RpMaterial *pMaterials[4] = {NULL, NULL, NULL, NULL}` gave one zero
register for all four, `ebx` as the zero and the line count spilled, so two cleanup loops came out identical and were
merged, 0x14 bytes short.

**Try:** initialise only the first element, `= {NULL}` (or `{0}`): the implicit fill gets its own zero. Everything but
the operand order of a few float adds then matched, at the original's size.
