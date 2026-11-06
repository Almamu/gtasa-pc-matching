# A label ld reads as a hex number

Family: tools

**Symptom:** `try-func.py --accept` passes and then `build.py` ends in `3 bytes differ`, in the operand of a `push offset`, and
`try-func.py --all` says `data at af differs: 667800 against ffffff`. The alias in `build/gta_sa.ld` is
`"??_C@_02KLACGCIB@fx?$AA@" = aFx;`, and `ld` takes `aFx` in an expression for a number, hex `af` with an `x` suffix, so the string's
reference went to `0xaf`. No error is given.

**Try:** rename the label. `aFx` is `aFx_0` now, in its `asm/rdata` file and in `config/aliases/`. Any label made only of hex digits and
one of the suffix letters that aren't themselves hex digits (`h`, `x`, `o`) could do the same. `tools/build.py` could quote those
names in the script, which would fix it for good.
