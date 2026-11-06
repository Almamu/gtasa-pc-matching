# A float comparison loads its left operand first

Family: floats

**Symptom:** a clamp matches except that the original has `fld` of the constant and `fcomp` of the variable, and ours the
other way round, with the test and jump that follow changed to suit (`test ah, 5` / `jp` instead of `test ah, 0x41` / `jne`).
The tools report it as data that's "at both" the variable and the constant. `CIniFile::LoadIniFile` has Android's
`x = MAX(x, 0.5f)`, which loads `x` first, and `x = MAX(0.5f, x)` or `if (x < 0.5f)` didn't match either.

**Try:** write the comparison with the operand that's loaded first on the left: `if (0.5f > x) x = 0.5f;` and
`if (3.0f < x) x = 3.0f;` matched. An `else` before the second `if` made no difference, as `cl` drops the second test after
storing `0.5f` anyway.
