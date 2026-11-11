# Swapped memory operands show only as data problems

Family: floats

**Symptom:** try-func prints `data at 0 of .data goes to ..., in a section that's the other kind` / `data at ... differs`
lines but no `bytes differ` line and no listing: every byte outside the relocations is the original's, and only which
constant or global each `fmul [mem]` reads differs. In `CStats::GetFatAndMuscleModifier` (559af0) cl wrote
`GetStatValue(STAMINA) / 1000.0f * BMXSPRINT_STAMINA_MULT` as `fmul [STAMINA_MULT]; fmul [0.001]`, where the original
multiplies by the 0.001 first; both are `d8 0d <addr>`, so the swap is invisible in the bytes.

**Try:** pair the relocations by hand (`llvm-objdump -dr` of the newest `build/compiled/*/*.obj` against the original's
operands) to find the swapped pairs, then bracket the quotient, `(GetStatValue(STAMINA) / 1000.0f) * MULT`: cl then keeps
the reciprocal multiply ahead of the tuning value (seven sites there; with a `return` in place of one case's `break` it
matches).
