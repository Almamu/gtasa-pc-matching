# cl unrolls a loop of eight iterations with no call in it

Family: loops

**Symptom:** a loop over `RP_UVANIM_MAXSLOTS` (8) comes out as eight copies of its body, where the game keeps it as
`mov edx, 8` ... `dec edx` / `jne`: `UVAnimSize`, `UVAnimCopy` and the first loop of `UVAnimWrite` (`rpuvanim.c`), whose
SDK object (48 build 9044) has the game's bytes. The same loops with a call in the body (`RpMaterialUVAnimSetCurrentTime`
and its siblings, `UVAnimDestructor`) aren't unrolled, and matched as Android's `for` loops.

**Try:** `i = 0; do { ... } while (++i < RP_UVANIM_MAXSLOTS);`, as for the two-iteration loops of #440: `UVAnimSize`
matched, and so did `RpMaterialUVAnimApplyUpdate`'s two-channel loop, as a FAKEMATCH (#521). `UVAnimCopy` then
differed only in where the pointer step is scheduled around a `rep movsd`, and stayed a draft.
