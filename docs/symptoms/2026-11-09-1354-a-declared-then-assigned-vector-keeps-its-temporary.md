# A declared-then-assigned vector keeps its temporary

Family: locals

**Symptom:** the frame is 12 bytes smaller than the original's, and after an out-of-line `operator-` on two `CVector`s
(`lea ecx, [esp + 24h]`, `push ecx`, `call`) the original copies the result from that slot into another, three `mov`s
of `[eax]`, `[eax + 4]`, `[eax + 8]`, before calling `MagnitudeSqr` on the copy; yours builds the result straight in
the local. Both `AddSayEvent`s of `AEPedSpeechAudioEntity.cpp` (4e60d0, 4e6550, #125), with Android's
`CVector RelativePosition = pEntity->GetPosition() - TheCamera.GetPosition();`.

**Try:** declare it, then assign: `CVector RelativePosition;` and `RelativePosition = a - b;`. The pedless one then
matched; the other came to the same frame.
