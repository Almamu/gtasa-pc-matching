# cl 13 pads of unused locals count locals, not positions, so N used locals naming values the code already computes pay them, anywhere in the function

Family: locals

**Symptom:** a function matches only with a tagged pad of N unused locals (`int nUnused1 = 0;` and so on), and
nothing in Android's text or the DWARF backs them. Under the maintainer's 2026-11-24 "Readable is enough" ruling
([CONTRIBUTING.md](../../CONTRIBUTING.md)) a pad is one of the unreadable workarounds that stays tagged, so it's debt
to pay off, not a form to keep.

**Try:** replace the N unused locals with N used ones, each naming a value the text already computes: a call result
that an `if` tests, the right-hand side of an `op=`, or a sub-expression passed as an argument. What these pads steer
follows the function's count of locals, not where the locals are declared. unr (#4058) moved `ApplyCollision`'s pad
after the statement it steers and it still matched. So the used locals can go anywhere in the function. Test each
candidate on its own with the pad cut to N-1. About half keep the bytes, and the rest change the function's own code.
Then put N of the neutral ones in with no pad. Neutral ones add up. The unit's count of symbols doesn't change (N
unused locals become N used ones), so the count-fragile functions keep their windows, carctrl.cpp's among them.

`CPlane::PreRender` (6c94a0) had #2371's ten unused locals. Ten used locals took their place with the same bytes:
`wheelRatio`, `fPitch`, `fPropStep`, `nModelIndex`, `fGearDownLiftMult`, `fThrottle`, `fUpSpeed`, `fAbsDotProd`,
`fStreakAlpha` and `nStreakId`. For example `float fThrottle = m_fThrottleControl + 1.0f;` (Planes.cpp:1285) and
`uint32 nStreakId = (uint32)this;` ahead of `RegisterStreak` (Planes.cpp:1476-1477). They number the skirt
DotProducts' argument temporaries as the pad did (Planes.cpp:974-976). They were found in two rounds of five.
#2371 is closed. The same method paid `ApplyCollision` (3), `PickNextNodeRandomly` (5), `StartShake_Train` (1) and
`KillPedWithCar` (1) on unr's branch, but Almamu's fmb paid those four the same morning with named `const` locals
([11-24-0558](2026-11-24-0558-a-named-const-local-pays-a-pad-of-unused-locals-where-it-folds.md)), and main kept
fmb's text. Both are one symbol per unused local, which is why both work. Two passes paid the same tags at once, so
aud43's rule is to check Almamu's open pull requests for an issue's number, not only the claims on #3403, before
paying it.

**Where it falls short.** `CBike::ProcessControl` (#2345) needs 8. Only 3 candidates were neutral
(`bMapCouldMoveInThisArea`, `bDoExtraAirResistanceForPlayer`, `fWheelPitchAnglesStep2`) and 13 others changed bytes,
so the pad stays. Heli.cpp's five incremented locals (#2518) are statements in the IL, not just symbols, and weren't
tried. The probes that number C2 temporaries (#2116, #2721, #2730, #2739, #2751) may give way to a used local in place
of the dead block, but none was tried either. unr's kit is `~/.cache/gtasa-pc/fm/unr/kit/`: `padpay.py` runs the
single and combined tests, `gen.py` proposes candidates (a tested call to a bool local, `x op= expr` to a float
local), and the inventory of all 63 live tag sites is `fm/unr-result.txt`.
