# CColPoint has an empty constructor

Family: classes

**Symptom:** a function-static `CColPoint` array is built at its first use through the vector constructor iterator
(`vector_constructor_403D60`, with `push offset dummy_4217B0; push 20h; push 2Ch; push offset <array>`) under a guard bit,
where ours has no constructor call at all. Seen in `CBike::ProcessEntityCollision` (`6bdea0`, #274), for Android's
`static CColPoint aPedColPoints[32]`.

**Try:** give `CColPoint` an empty inline constructor, `CColPoint() {}` (`src/Game/Collision/ColPoint.h`).
`dummy_4217B0` (`mov eax, ecx; ret`) is its out-of-line copy. The full build still matched with it, and so did
`CTheScripts::ClearSpaceForMissionEntity`'s `static CColPoint aTempColPoints[32]`, which has no guard in the original.
