# One loop filling two arrays gives two rep stosd

Family: loops

**Symptom:** two `rep stosd` back to back, each filling a whole global array with the same value
(`mov eax, 3E8h` once, then `mov ecx, 20h` / `mov edi, offset ...` / `rep stosd` twice), which looks like two loops or two
fills in the source.

**Try:** Android's single loop, `for (UInt32 i = 0; i < 32; i++) { triggerDisplay[i] = 1000; trapDisplay[i] = 1000; }`,
matched as it is: `cl` splits it into one fill per array, in the order the stores are written. Seen in
`SecuromDisplayInit` (`744a70`, #334).
