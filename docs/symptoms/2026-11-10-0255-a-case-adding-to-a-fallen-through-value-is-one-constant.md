# A case that adds to the value the case above set is one constant in the original

Family: flow

**Symptom:** the original stores a constant in each of three cases' blocks (`1.0`, `2.0`, `0.5`) before a shared label,
where ours has `fld [1.0] / fadd [1.0] / fstp` for a case group that falls into the next one's `+= 1.0f`. Android's
source has `fKnockDownForce = 1.0f;` for the shotguns falling into the Desert Eagle's `fKnockDownForce += 1.0f;`. Seen
in `CEventDamage::ComputeDeathAnim` (`4b3a60`, #36).

**Try:** give each case its own constant and a `goto` to the shared label (`fKnockDownForce = 2.0f; goto Gun;`), in
the order of the original's blocks (here the Desert Eagle's before the shotguns'). Case blocks also come out in source
order, so put cases in the order of the original's block addresses: the original had the guns before the explosives
and, in a nested hit-direction switch, case 2's block before case 0's.
