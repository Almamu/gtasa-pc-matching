# 2026-11-12: Camera.cpp drafts, near-miss pass

**Done:** seven of Camera.cpp's drafts (#26) match:

- `CCam::Process_DW_CamManCam` (51b120) already matched on main (its draft comment blamed a symbol count that has since
  moved back); taken out of `#ifdef NONMATCHING` and accepted. Its only SecuROM bytes (51b120-51b126) are the same as
  cl's, so it is a plain match, not equivalent.
- `CCamera::Process` (52b730): parentheses round the FOV blend's product,
  `m_fStartingFOVForInterPol + (InterValue * m_fFOVSpeedAtStartInter)`. Its members (`m_fBetaWhenInterPol`,
  `m_fFOVWhenInterPol`, `m_RealPreviousCameraPosition`, the three `...WhenInterPol` vectors) and `CamControl()`'s
  declaration are now in Camera.h's matching build. That flipped only PedGroup.cpp's pad-tuned
  `CPedGroupDefaultTaskAllocatorChat::AllocateDefaultTasks` (FAKEMATCH #1602), and a pad count of 59 (was 63) fixes it.
- Five functions with every DotProduct (and Magnitude) call bracketed, as a bracketed `return` in Vector.h would give
  (FAKEMATCH #1855): `GetNearestDistanceOfPedSphereToCameraNearClip` (50d590), `CCamera::ImproveNearClip` (516b20),
  `CCamera::AvoidTheGeometry` (514030), `CCamera::CalculateMirroredMatrix` (50b380) and
  `CCamera::Find3rdPersonCamTargetVector` (514970).

Closer drafts: `Process_Cam_TwoPlayer_Separate_Cars` (513510) 38 to 6 bytes (bracketed `Magnitude()`),
`Process_AttachedCam` (512b10) 12 to 4 (DEGTORAD), `Process_DW_HeliChaseCam` (51a740) 20 to 6 and
and `Process_DW_PlaneCam2` (51cc30) 71 to 18 (parentheses, from the greedy in helpers/nveh).

**Learned:** see the symptom file 2026-11-12-0120. Gating Camera.h's draft-only members behind NONMATCHING (#1750) isn't
needed for Process's members: with just those un-gated, re-tuning PedGroup's pad was enough.

**Next:** 513510's last dot product and 513be0's and 512b10's sums are the GetPosition ternary versus if/return problem
(#1275). The mouse arms (Process_Rocket and the rest) don't react to parentheses at all: the original lays the mouse arm
out of line after the Alpha clamp, which needs a structural idea.
