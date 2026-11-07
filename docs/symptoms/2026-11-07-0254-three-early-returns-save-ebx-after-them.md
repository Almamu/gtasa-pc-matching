# Three early returns let cl save ebx and ebp after them

Family: locals

**Symptom:** the original pushes `esi` and `edi` in the prologue and `ebx` and `ebp` only past its first tests, which
return through `xor al, al; jmp` into the middle of the shared epilogue; cl pushes all four at once and merges that return
with the later `return false`s. `COccluder::ProcessOneOccluder` (an EH function with four `CMatrix` locals), with Android's
`if (!CalcScreenCoors(...)) return false; if (z < -150.0f || z > 300.0f) return false;`, and with all three in one `if`.

**Try:** one `if (...) return false;` for each test. cl then saved `ebx` and `ebp` after them, as the original does (#308).
Nesting the rest of the function in a block or an `if` changed nothing.
