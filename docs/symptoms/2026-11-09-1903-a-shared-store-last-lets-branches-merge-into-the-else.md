# A store written last in each branch lets them merge into the else that does only that store

Family: flow

**Symptom:** the original has one copy of a block that two `if` successes share, followed by the very store an outer
`else` does (`fld TestColPoint.z` at 42f009 in `CCarCtrl::DragCarToPoint`, 42ec90, #27), and the `else` jumps into that
shared store. cl gave each success its own copy, with Android's `FrontPoint.z = TestColPoint.m_vecPosition.z;` first and
the entity and flag stores after it, and a separate `else`: hundreds of bytes off.

**Try:** move the store the `else` shares to the end of each branch (`...; AutoPilot.FramesFloating = 0; FrontPoint.z =
TestColPoint.GetPosition().z;`). The branches then end identically to the outer `else`, so cl merges all three tails as the
original does. In the same function the rear block, whose successes don't merge with the `else` in the original, keeps
Android's order (store first).
