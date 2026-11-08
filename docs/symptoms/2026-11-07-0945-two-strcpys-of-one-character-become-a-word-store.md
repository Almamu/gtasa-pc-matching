# Two strcpys of one character become a branchless word store

Family: calls

**Symptom:** the original writes a string with `test al, al; sete dl; lea edx, [edx + edx + 2Bh]; mov word ptr [gString], dx`,
a 16-bit store of `'+'` or `'-'` with its terminator, and no call. `CHud::SetHelpMessageStatUpdate` (`588d40`, #185), where
Android has `if (bIncrement) sprintf(gString, "+"); if (!bIncrement) sprintf(gString, "-");`.

**Try:** the same two `if`s with `strcpy` (`<string.h>`): `cl` inlines a `strcpy` of a one-character literal as a word store of
its two bytes, and turns the two stores into the `sete`/`lea` form. It matched with no cast or pointer arithmetic.
