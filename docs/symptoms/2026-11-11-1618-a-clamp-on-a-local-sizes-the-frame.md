# A clamp written on a local sizes the frame

Family: locals

**Symptom:** the frame is 4 bytes smaller than the original's (`sub esp, 78h` against `7Ch`), and the original clamps a
value on the x87 stack with `fcom cap; test ah, 41h; jne` first, then stores `-cap` to a slot (`fchs; fstp [esp + 38h];
fcom [esp + 38h]`). Android's `fTargetDiff = CMaths::Max(CMaths::Min(x, fDiffCap), -fDiffCap);` keeps no such slot. Seen
twice in `CCam::Process_FollowPed_SA` (`522d40`, #26).

**Try:** the clamp as statements on the local: `fTargetDiff = x; if (fTargetDiff > fDiffCap) fTargetDiff = fDiffCap; else
if (fTargetDiff < -fDiffCap) fTargetDiff = -fDiffCap;`. Both clamps then matched and every slot moved back. The macro form
`MAX(MIN(x, fDiffCap), -fDiffCap)` fixes the frame but not the order of the tests.
