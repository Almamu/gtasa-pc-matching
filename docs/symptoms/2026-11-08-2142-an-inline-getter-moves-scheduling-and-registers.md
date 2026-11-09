# An inline getter in place of a member read moves scheduling and registers far from it

Family: locals

**Symptom:** a draft's instructions are all right, but one load is scheduled on the wrong side of an `fmul`, an `fmul`'s
operands are swapped in a dot product further down, or `bx` and `bp` are swapped in a block and a flag mask clears a bit
too many. Seen in `CPed::CalculateNewVelocity` (`5e4c50`, #23): the original loads `m_fDesiredHeading` before the multiply
by the degree constant, and loads `m_vecGroundNormal.x` before the matrix's in the forward dot product; and in
`CPed::ProcessControl` (`5e8cd0`): `if (!m_nPedFlags.bIsStanding) m_nPedFlags.bHeadStuckInCollision = false;` gave other
registers from `+0x122` on, so the draft cleared `bIsDrowning` there too to get them back.

**Try:** read the member through its inline getter. `GetHeadingChangeRate() * (PI / 180.0f)` fixed both differences in
`CalculateNewVelocity` (the dot product is twenty instructions later), and `if (!GetIsStanding())` with only the
`bHeadStuckInCollision` clear matched `ProcessControl`. Try each getter the function could have used, one at a time: in
`ProcessEntityCollision`'s stack slots and `PositionPedOutOfCollision`'s inlining, none changed anything.
