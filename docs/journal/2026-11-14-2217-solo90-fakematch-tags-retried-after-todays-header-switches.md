# 2026-11-14: solo90, FAKEMATCH tags retried after today's header switches

**Done**
- Retried 57 of the 223 tagged sites without their workaround, each compared with `try-func.py` over its whole file (so the
  function's inlined copies in that file are compared too), on main after sa_modern#2520 (GetPosition), sa_modern#2502 (Camera.h), sa_modern#2500
  (PedIntelligence.h), sa_modern#2498's header additions and solo88's constant-fold finding.
- Two tags come off, both in Android's text:
  - `CTaskComplexWanderStandard::LookForChatPartners` (TaskGoTo.cpp, sa_modern#1766): `vDiff.MagnitudeSqr() < ms_fChatRange *
    ms_fChatRange`, Android's line without the brackets.
  - `CInterestingEvents::Add` (602590, PedIntelligence.cpp, sa_modern#2387): the `vPos` reference goes, and
    `DotProduct(pEntity->GetPosition(), m_ViewVec) + fPlaneDist` matches. That argument order is libGTASA's line 5730
    (solo54's reading). PC's code adds the negated plane distance (`fchs`, `fadd`) where mobile's subtracts, so the
    negation stays: it's PC's form, not a workaround. solo54 measured this form at 23 bytes before the GetPosition switch.
- Still off (unchanged unless noted), so the tags stay:
  - sa_modern#1766: Process_Editor (the bracket-free `XValues * 0.02617994f / 19.0f`, Android's, doesn't fold: the constant
    is 0.02617994 and not the folded one), Process_DW_PlaneCam2, ApplySpringCollisionAlt, the four World.cpp DiCo
    pairs, FindSplinePathPositionFloat, DrawSubtitles, DrawHelpText, GetClockTime, ProcessBoatControl,
    AddSingleWheelParticles, both DoBulletImpact sites, GeneratePedCreationCoors, LivesInThisNonOverlapSector (six
    functions off, as it's inlined).
  - sa_modern#2504: ApplySpringCollision with Android's product. sa_modern#2503: the Radar texCoord `/=` (DrawRadarSection off).
  - sa_modern#2518: StartShake_Train, KillPedWithCar, PushPeds without their unused local.
  - sa_modern#2387: ComputeClearTarget, FxEmitterBP_c::Render (both forms), DrawContollerScreenExtraText.
  - sa_modern#1153, sa_modern#2116 (Physical.cpp's ApplyCollision pair), sa_modern#2151 (both PedGeometryAnalyser sites), sa_modern#454 (both
    PedGeometryAnalyser sites; Ropes.cpp's is in CRope::Update's draft, so try-func can't judge it), sa_modern#2437, sa_modern#2514
    (Ped.cpp's fOldZ), sa_modern#1164, sa_modern#2011, sa_modern#2505 (Weapon.cpp), sa_modern#1162, sa_modern#1691 (both), sa_modern#2371 (the three fAngle splits: five
    Planes.cpp functions off), sa_modern#2345, sa_modern#2443 (Bike.cpp and Collision.cpp), sa_modern#2344, sa_modern#2264, sa_modern#2515 (TaskBasic.cpp's
    m_endTime), sa_modern#628, sa_modern#2331, sa_modern#2397 (TaskAttack.cpp's fFrontAngle), sa_modern#1855, sa_modern#2103 (Process_DW_HeliChaseCam's lerp).

**Learned**
- The GetPosition switch changes code that reads GetPosition() inside a DotProduct's arguments, as in
  CInterestingEvents::Add, and not only code that subtracts positions. A tag on a GetPosition() local is worth trying
  again after a header change like that.

**Left**
- Not tried: the sites in held chunks (carctrl.cpp #27, Heli.cpp sa_modern#277, WaterLevel.cpp sa_modern#287, the audio units, the
  script handlers, Automobile.cpp, Camera.cpp's large functions), the pads (train.cpp), headers (TimeCycle.h,
  AnimBlendClumpData.h), replay.cpp's packets with no class (sa_modern#1062), and the RenderWare sites (VC6, which today's game
  header changes don't reach).
