# `mov eax, imm` for a short return means the value went through a local

Family: locals

**Symptom:** a function returning a 16-bit value has `mov eax, 4` (or `mov eax, ecx` after an `sbb` select) before each
duplicated epilogue in the original, where the draft gives `mov ax, 4` / `mov ax, cx`; elsewhere in the same function
the original does use `mov ax, 5` (an early `return MOOD_CR;`).

**Try:** cl gives `mov ax` for a constant returned directly and `mov eax` for a value assigned to a 16-bit local that a
single `return local;` returns (it still copies the epilogue into each arm). So the original assigned the local in each
arm and returned once. If the original's default value comes last among the arms, give the local its fallback in the
switch's `default:` rather than before the switch. `CAEPedSpeechAudioEntity::GetCurrentCJMood` (4e53b0) matched this
way: Android's `nMood = MOOD_CR;` before the switch moved into `default:`, the case bodies in the original's layout order
(calm, wanted 4+, wanted 2-3, mission passed), the base mood set in each arm of the mission-passed test, and brackets
round `GetStatValue(FAT) - unk_8c8104`: 67 normalised instructions to a match. gp3b's `move` generator pointed at it:
deleting the init before the switch (a move that changes meaning) scored 39 against 67.
