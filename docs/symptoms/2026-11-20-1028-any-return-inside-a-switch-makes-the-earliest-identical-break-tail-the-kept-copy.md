# Any `return` inside a switch makes the earliest identical `break` tail the kept copy

Family: flow

**Symptom:** a switch whose cases end in the same clamp (`if (f < 0.8f) f = 0.8f; break;`) keeps the earlier case's copy
in the original, the later case jumping back into it (`jmp` to a lower address), where ours keeps the later copy and the
earlier case jumps forward. `CStats::GetFatAndMuscleModifier` (559af0): JUMP_SPEED's and FIGHT_SPEED's tails (`fld 1000;
fsub; fdivp; faddp; fcom 0.8; ...`); with FIGHT_SPEED's `return fModifier;` written `break;`, as libGTASA's one epilogue
row (3042:2) would have it, it's 46 bytes off from +10b.

**Why (cl 13, the logging compiler's `merge tail` lines over 12 small switches):** the copy kept is the one whose jump
comes first in the exit label's list
([11-14-2316](2026-11-14-2316-which-tail-copy-cross-jumping-keeps-the-exact-rule-with-byte-costs.md)). With every case
leaving by `break`, the later identical case is kept. As soon as ANY case returns, the earliest identical `break` case
is kept, and a returning case's copy loses to any `break` copy:

| cases with the tail (in source order) | kept |
|---|---|
| break, break | the second |
| return, return | the second |
| break, return / return, break | the break |
| break, return, break | the first |
| break, break, return | the first |
| break, break, with another case `return 5.0f;` (a different value) | the first |
| break, break, with a call after the switch | the second |

What fits: a `return` jumps straight to the exit label, so the switch's end label is then a label of its own, and the
`break` jumps are moved from it to the exit later, which reverses their order and puts them ahead of the returns. A
statement after the switch doesn't do it. So a single `return` anywhere in the switch, even with a value no other case
has, flips which copy an identical group of whole `break` tails keeps. Copies that are an inner `if`'s arm go by the
pair rule's first step either way: in 559af0 both BMX cases jump back to FIGHT_DAMAGE's `fModifier = 2.0f` copy with or
without the return.

**Try:** if the original keeps an earlier case's copy, look for a `return` inside the switch. For 559af0 no form with
one return gives it; in the small cases, JUMP_SPEED's clamp as `if (r < 0.8f) { r = 0.8f; break; } break;`,
FIGHT_SPEED's as an if/else with a `break` arm, a ternary, braces round the case and `0.8f > r` all keep FIGHT_SPEED's
copy or stop the merge. Our `return fModifier;` stays. libGTASA is a later revision of this function (other tuning
values, `/ 800.0f` for `/ (1000.0f - BASE_FAT_LEVEL)`), so its single return is weak evidence for PC's case.
