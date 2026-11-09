# A switch on the index plus what was taken off it

Family: flow

**Symptom:** the original makes an index with `sub edi, 14h` after reading `gbExitCam[camId - 20]` as
`[edi + gbExitCam - 20]`, and later tests the range with `lea ecx, [edi + 14h]; cmp ecx, 14h; jl; cmp ecx, 1Ch; jg`
(`CCam::IsTimeToExitThisDWCineyCamMode`, 517400, #26). Indexing with `camId - MOVIECAM20` everywhere folds the 20 into
each address and keeps camId in edi; Android's `switch (camId)` with cases 0 to 8 after `camId -= 20u` compares edi with
8 instead.

**Try:** Android's unsigned `camId -= 20u;`, with the switch on the shot again, `switch (camId + MOVIECAM20)` and cases
`MOVIECAM20` to `MOVIECAMPLANE3`: it matched. Taking 20 off camId itself is what keeps the index in a register of its
own: a separate `uint32` or `int32` local, or `camId - 20u` in each index, folds it into the addresses again.
