# cl 13 ignores where a scalar local is declared; class locals' form moves the frame

Family: locals

**Symptom:** a game-code draft (cl 13) whose remaining difference is stack slots or the frame size, where hoisting
block-scope declarations to the function's top fixed VC6 RenderWare drafts (#1909). Under cl 13 that doesn't carry over:
in a sweep over 51 slot and frame drafts (journal 2026-11-12-0423), declaring block-scope `int`/`float`/`bool`/pointer
locals at the top (all at once or one at a time), giving a local's uses a `{}` block of their own, or swapping the order
of their declarations gave byte-identical code every time. Moving a function-scope scalar into a block changed the code
only where that moved its initialiser's evaluation or the local's address is taken (a `CEntity *&` out-parameter), and
never gave the original's layout.

**Try:** the class-type locals instead (`CVector`, `CVector2D`). Their form decides the frame: `CVector v; v = a - b;`
builds the result in a temporary and copies it, where `CVector v = a - b;` builds it in place (#1290's note), and where
the declaration sits changes which slot it shares. In `CWeaponEffects::Render` (742cf0) the co-op arrow's `CVector
vecCamOffset;` followed by the assignment took the draft from 0xf16 bytes and 144 differing instructions to 0xf24 bytes
and 89, two such vectors took `CBike::ProcessControl` (6b9250) from 40 to 31, and in `CCollision::ProcessSphereTriangle`
(416ba0) the form for `vec` took 247 to 211 while the same for `vecAxisB` gives the original's 0x138 frame (but not its
slots). Moving a scalar into a block only helped by accident: `fAnimPlaySpeed` in `CPed::KillPedWithCar`'s AffectsPed
block gives the original's frame size but drops a store the original makes. Helper:
`/home/owner/.cache/gtasa-pc/helpers/nslot/slots.py` (read it first).
