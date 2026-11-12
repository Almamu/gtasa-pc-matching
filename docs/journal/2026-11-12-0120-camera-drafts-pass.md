# 2026-11-12: Camera.cpp drafts, near-miss pass

**Done:** seven of Camera.cpp's drafts (#26) match:

- `CCam::Process_DW_CamManCam` (51b120) already matched on main (its draft comment blamed a symbol count that has since
  moved back); taken out of `#ifdef NONMATCHING` and accepted. Its only SecuROM bytes (51b120-51b126) are the same as
  cl's, so it is a plain match, not equivalent.
- `CCamera::Process` (52b730): parentheses round the FOV blend's product,
  `m_fStartingFOVForInterPol + (InterValue * m_fFOVSpeedAtStartInter)`. Its members (`m_fBetaWhenInterPol`,
  `m_fFOVWhenInterPol`, `m_RealPreviousCameraPosition`, the three `...WhenInterPol` vectors) and `CamControl()`'s
  declaration are now in Camera.h's matching build, and Process reads the blur type through Android's `GetBlurType()`.
  After merging #1886 (IsSphereVisible in Camera.h) the declaration count also moved
  `CGangWars::UpdateTerritoryUnderControlPercentage` (443de0, two counters' slots swapped): one more declaration
  (GetBlurType) fixed it, and the #1259 (Stats.cpp, now 5) and #1602 (PedGroup.cpp, now 61) pads were re-tuned.
- Five functions with every DotProduct (and Magnitude) call bracketed, as a bracketed `return` in Vector.h would give
  (FAKEMATCH #1855): `GetNearestDistanceOfPedSphereToCameraNearClip` (50d590), `CCamera::ImproveNearClip` (516b20),
  `CCamera::AvoidTheGeometry` (514030), `CCamera::CalculateMirroredMatrix` (50b380) and
  `CCamera::Find3rdPersonCamTargetVector` (514970).

Closer drafts: `Process_Cam_TwoPlayer_Separate_Cars` (513510) 38 to 6 bytes (bracketed `Magnitude()`),
`Process_AttachedCam` (512b10) 12 to 4 (DEGTORAD), `Process_DW_HeliChaseCam` (51a740) 20 to 6
and `Process_DW_PlaneCam2` (51cc30) 71 to 18 (parentheses, from the greedy in helpers/nveh).

**Learned:** see the symptom file 2026-11-12-0120. Gating Camera.h's draft-only members behind NONMATCHING (#1750) isn't
needed for Process's members: re-tuning the pads was enough. Data members don't move the count-fragile functions;
declarations (types, methods) do: a probe of 1 to 5 `struct` declarations in Camera.h moved gangwars (443de0),
ConstructStatLine (55a780) and PedGroup's AllocateDefaultTasks (5f8180), and un-gating the field_1f union broke
Process_DW_CamManCam's slots and CShopping::LoadStats (49b6a0).

**Next:** 513510's last dot product and 513be0's and 512b10's sums are the GetPosition ternary versus if/return problem
(#1275). The mouse arms (Process_Rocket and the rest) don't react to parentheses at all: the original lays the mouse arm
out of line after the Alpha clamp, which needs a structural idea.
