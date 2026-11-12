# A returned vector is copied load-all-first only into a local that doesn't escape

Family: order

**Symptom:** after a call that returns a CVector by value, the original loads all three members through the returned
pointer before storing any (`mov ecx, [eax]; mov edx, [eax + 4]; mov eax, [eax + 8]; mov [z], eax; ...; mov [x], ecx;
mov [y], edx`, with unrelated code between the stores), where cl stores each member as it loads it. Seen in
`CStuckCarCheck::Process` (465680, #57), twice, 48 bytes.

**Seen:** in scratch files, `CVector NewCoords; bool ok; NewCoords = Find(n, &ok); if (ok) Warp(v, NewCoords, h);`
interleaves the copy whenever Warp is only declared, whether it takes `CVector &` or `const CVector &`, and whatever
the destination's type (CVector, RwV3d, a POD, a CVector without constructors). It gives the original's order, z stored
first and x and y after the test of `ok`, when Warp is defined earlier in the same file (and not inlined) and passes
only the members on. If Warp hands the reference to a declared-only function, even as `const CVector &`, the copy is
interleaved again. So cl orders the loads first only when it knows the destination's address never reaches unknown code,
and it does look at the bodies of functions defined above. The original's load-all copies elsewhere fit this:
`CTaskComplexWander::ComputeTargetHeading` (inlined ComputeTargetPos into a local) and `CGangWars::CreateDefendingGroup`
(`CreationCenterCoors`, only used in expressions).

**Try:** where the destination escapes only through a call, look at whether that callee is in the same file and what it
does with the reference. In CStuckCarCheck::Process the callee, AttemptToWarpVehicle, passes it to
`CCamera::IsSphereVisible` in Camera.cpp, as the original's does, so that draft is still open.
