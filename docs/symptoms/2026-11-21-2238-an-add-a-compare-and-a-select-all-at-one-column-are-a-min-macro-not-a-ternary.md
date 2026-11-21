# An add, a compare and a select all at one column are a MIN macro, not a ternary

Family: flow

**Symptom:** our text has a ternary (`x = (a < b) ? a : b;`) or a two-step clamp. cl gives the same bytes for that as
for `MIN`, so the PC binary can't tell them apart. In libGTASA, every instruction of the expression has the same row
and column: the arithmetic inside the arguments, the `vcmpe` and the select. A ternary or a written-out clamp spreads
them over the tokens, with the add at its operator.

**Try:** write the macro, with its arguments in the order that puts the select at that column. sel2 (#3747) found
the expression at one column in all three of fx's wheel functions: `Fx_c::AddWheelSpray` (49fb30, libGTASA's 856:13),
`AddWheelSand` (4a0610, 1139:12) and `AddWheelDust` (4a09c0, 1260:12). There the ternary puts the add at the `*`
(:45). Only `MIN(1.0f, x)` gave libGTASA's code in the splice. `MIN(x, 1.0f)` and `CMaths::Min` gave other clang
bytes. All three landed with the same cl bytes (fx.cpp:441, 675, 766):

```cpp
                ratio = MIN(1.0f, pVeh->m_vecMoveSpeed.Magnitude() * 2.0f);
```

sel3 (#3755) found `CAudioEngine::ServiceLoadingTune` (5078a0) the same: the add, the min and the select are all at
158:13. The ternary puts the add at :47, and our two-step form gave other clang bytes. It landed as
`fVolume = MIN(fCurrentEffectsFaderScalingFactor + 0.005f, fVolume);` (AudioEngine.cpp:98).

This is the converse of
[11-21-0403](2026-11-21-0403-splice-a-written-out-form-before-reading-a-one-column-offset-as-a-macro-as-a-bracket-or-alignment-spaces-shift-the-columns.md).
Columns spread over the tokens are a written-out form, even when a hand count comes out one column short of them.
Every instruction at one column is a macro. A macro names each argument as often as its body does, so expand it
before you count the function's inlined-helper records
([11-21-1958](2026-11-21-1958-expand-min-and-max-before-counting-a-functions-inlined-helper-records-as-a-macro-names-each-argument-twice.md)).
