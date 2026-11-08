# Two GetPosition()s under one m_pMat test: constructor arguments

Family: order

**Symptom:** the original tests `m_pMat` once and computes the position's address into two registers (`lea esi, [eax + 0x30]` / `lea ecx, [eax + 0x30]`, or both `+ 4`) before either subtraction, where ours tests `m_pMat` again after the first subtraction. Seen in `CPedGeometryAnalyser::ComputePedShotSide` (`5f13f0`, #238), where Android assigns `vec2DPedDist.x = ShotOrigin.x - ped.GetPosition().x;` and then `.y` in a second statement.

**Try:** build the local with its constructor, `CVector2D vec2DPedDist(ShotOrigin.x - ped.GetPosition().x, ShotOrigin.y - ped.GetPosition().y);`: the arguments' two `GetPosition()`s are evaluated together (y first) and share the test. Writing them straight into `CMaths::ATan2(...)` also matched. Swapping the two assignments didn't.
