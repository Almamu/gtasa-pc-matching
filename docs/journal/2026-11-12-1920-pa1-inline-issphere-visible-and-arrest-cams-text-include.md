# 2026-11-12: pa1, the inline IsSphereVisible and ProcessArrestCamOne's text.h

**Done.** na14's header change (docs/symptoms/2026-11-12-1651) on fresh main: the three-argument
`CCamera::IsSphereVisible` is a Camera.h inline, Android's FRUSTUM enum is in CCamera, Camera.h includes Draw.h, Game.cpp's
own CDraw is gone, and the 420bc0, 420bd0 and 420c40 rows are carctrl.cpp's.

- `CStuckCarCheck::Process` (465680) matches and is accepted.
- `CPathFind::GeneratePedCreationCoors` (44e790) is 2 bytes off (800 on main), still a draft.
- `CCam::ProcessArrestCamOne` (518500), which flipped, keeps its bytes with text.h included after messages.h, zonecull.h
  and PostEffects.h instead of ahead of PedType.h. Android's Camera.cpp has text.h after all of these and after the
  rest of that run too, but at the end of the run it breaks, so the place is tagged FAKEMATCH (#2062). There it has room for
  18 more symbols ahead of the include block and 4 fewer. Right after messages.h, Android's neighbour, it had room
  for 5 more. Measured in docs/symptoms/2026-11-12-1920.
- Against main, the full build differs only in the two pads, `CStats::ConstructStatLine` (#1259) and
  `CPedGroupDefaultTaskAllocatorChat::AllocateDefaultTasks` (#1602), left for the maintainer. For the accept and
  `try-func.py --all` they were re-tuned locally and not committed (PedGroup 48 pads, Stats 53 more).
- `Process_DW_CamManCam`'s `gHandShaker` is at bucket 53 after this, inside its 21-63 window.

**Decided.** Declarations and include order only in Camera.cpp. No function body there changed (#26).

**Next.** 44e790's two spill slots. Put text.h where Android has it once ProcessArrestCamOne has another reason for its
order.
