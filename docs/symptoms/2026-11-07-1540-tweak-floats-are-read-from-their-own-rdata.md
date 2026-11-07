# Android's tweak values are file-local constants read from memory

Family: data

**Symptom:** the original multiplies by or loads a float from an address in the file's own `.rdata` block (`fmul [unk_86c28c]`,
`mov eax, [unk_86c284]` then a store), where a literal gives the shared `__real@...` constant (`fmul [0x858c58]`, or a
`mov dword ptr [...], 3dcccccdh` immediate). The same value can be at both addresses: `CPed::UpdatePosition` (`5e1b10`, #23)
reads 0.01 from `__real@3c23d70a` in one branch and from `unk_86c28c` in another.

**Try:** Android's `TweakFloat` (`typedef const float TweakFloat`) as a `static const float` at file scope, defined in the
order of the block: `static const float PED_MAXFALLINGSPEEDCHANGE = 0.01f;`. `cl` reads it from its own address instead of
folding it, and `--accept` aliases `__local_src_<unit>__<name>` to the label. Ped.cpp's run at `86c278` is
`PED_SLOPE_PITCH_RATE`, two 0.9s, two 0.1s and the 0.01. Where the original has the literal, write the literal: the branches
that use `__real@3c23d70a` matched only with `0.01f` there.
