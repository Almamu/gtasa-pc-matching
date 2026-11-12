# VC10 keeps `* 180.0f / PI` as a multiply and a divide, where cl 13 folds it

Family: floats

**Symptom:** in a rewritten function's VC10 side, Steam's has `fmul qword ptr [180.0]` then `fdiv qword ptr [PI]` after
a `__CIasin` where ours has one `fmul` of a folded constant, while the compact exe has one `fmul dword ptr [radToDeg]`
there. Seen in `CWeapon::DoBulletImpact` (73b550, Steam's 76e1d0), whose two angles of incidence were written
`CMaths::ASin(-fDotP) * RADTODEG`.

**Try:** Android's `CMaths::ASin(-fDotP) * 180.0f / PI`. cl 13 folds `x * 180.0f / PI` into the same multiply by
radToDeg as `x * (180.0f / PI)` (FireOneInstantHitRound, 73af00, already had this form and links radToDeg), so only VC10
tells the two apart: VC10's side went from 1,590 bytes off to about 1,000 with this and two other changes. So `RADTODEG`
in place of Android's `180.0f / PI` is a guess cl 13 can't check, and VC10 can, in a rewritten function.
