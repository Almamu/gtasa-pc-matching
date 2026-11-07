# Swapped global labels pass the name check

Family: data

**Symptom:** two or three globals of one file are always used together, and the asm's labels give each the other's name.
`try-func.py` passes either way when the code that uses them was written to the labels. In `CGenericGameStorage`
(#220) `ms_FilePos`, `ms_WorkBufferPos` and `ms_WorkBufferSize` were rotated (the `.data` one initialised to `0xc800` was
labelled `ms_FilePos`, Android's initialised `ms_WorkBufferSize`), and `JustLoadedDontFadeInYet` and `StillToFadeOut` were
swapped: `DoFade` (`53e600`, already matched) had been written with the names exchanged to follow the labels.

**Try:** work out which is which from what Android's code does with each (which one is set to the buffer size, which one
the timer reads), rename the labels in `asm/` (through a temporary name, as with a swap), and rename them in any source
that followed the old labels. The bytes don't change, so `build.py` still ends in `matches`.
