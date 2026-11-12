# Two lone calls bracketed together, then an arithmetic bracket elsewhere

Family: floats

**Symptom:** a parentheses search over a draft finds nothing, but the draft rose when a header inline's return was
bracketed (#1830's `CVector::MagnitudeSqr`), which can't be kept because it moves matched functions.

**Try:** bracket each call of that inline in the draft, at every site at once (one at a time is worse), then search
again from there: the next brackets can then do something. `CPickups::CreatePickupCoorsCloseToCoors` (458a80): both
`((PickUpCoors - Temp).Magnitude())` took it from 41 to 31 bytes, doubling the bracket round the whole factor to 10,
and the search then found `PickUpCoors.x += (1.5f * CMaths::Sin(RandomAngle));` (match, FAKEMATCH #1831).

`CPhysical::ApplyFriction(CPhysical *, ...)` (545980): every `DotProduct` and every `Magnitude` call of its four
branches bracketed at once took it from 70 bytes (the greedy's best, which had bracketed some of them) to 13; neither
kind alone did (44 and 99). It's still a draft (2026-11-12).
