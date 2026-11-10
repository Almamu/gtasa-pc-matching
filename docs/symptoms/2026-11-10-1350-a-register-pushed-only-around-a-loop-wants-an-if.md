# A register pushed only around one loop wants the loop in an `if`

Family: registers

**Symptom:** the original pushes a callee-saved register just before a loop and pops it right after, with a compare and a
jump around both (`cmp ebx, [esi + 0x14]` / `jge` / `push edi` / `mov edi, ebx` / the loop / `pop edi`). cl pushed the
register with the function's other saves and tested the loop inside the block. Seen in the two pools' `Resize` in
`RwCam.cpp` (`730020`, `730330`): the loop releases what no longer fits (`for (j = capacity; j < m_nCount; j++)`).
Giving the loop its own variable didn't change it, and nor did a `while` loop.

**Try:** put the loop's own test in an `if` around it (`if (capacity < m_nCount) { for (...) ... }`). cl then saves the
register only inside the `if`, and both functions matched.
