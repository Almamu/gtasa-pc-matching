# 2026-11-12: FAKEMATCH retries with the operand-order, inline-cost and branch rules (fmx)

**Done:** went through the cleanup issues of `nearmiss/fm-order.tsv` with sa_modern#2054's operand kinds and reference order,
sa_modern#2053's argument costs and the branch/named-local rules of sa_modern#2064 and sa_modern#2084, skipping units open PRs touch (sa_modern#2019, sa_modern#2063,
sa_modern#2084) and the count-fragile units.

- Closed by an explained form: sa_modern#1111 (`CPlane::ProcessControlInputs`' steer multiplier is the value kept in st(1) and
  popped after the store, sa_modern#2084's named local) and sa_modern#738 (`CMatrix::SetRotate`'s component locals: the original copies
  q.z and q.w to stack slots with integer moves, which only locals give).
- Partly: sa_modern#691 (`CBirds::Update`'s range test as Android writes it, with the creation coordinates stored one by one;
  the Activity switch stays), sa_modern#871 (`CHeli::PreRender`'s if/else is what the asm shows, a multiply per arm; GenerateHeli
  stays), sa_modern#586 (`CDoor::Process`'s angle as one named local in Android's order; bStill stays).
- Not fixed, released with notes: sa_modern#1684, sa_modern#765.

**Learned:** constructor arguments count right to left for sa_modern#2054's reference order
(docs/symptoms/2026-11-12-2332). For sa_modern#765, the six ExtraSunny compares written out un-negated match where the inline's
call doesn't: it's the inline's bool return that turns the block layout round. The logging compiler hung in Wine
(wineboot defunct) in this worktree.

**Next:** sa_modern#616, sa_modern#695, sa_modern#1191 and GenerateHeli's `t` (sa_modern#871) are the same shape as sa_modern#2084's rule (a Max/Min result kept on the
x87 stack to one store), but the rule as measured is about a value left deep on the stack; worth measuring before
taking those locals as natural.
