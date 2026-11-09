# A square computed in its own statement is summed first

Family: floats

**Symptom:** the original sums `dy*dy + dx*dx` and adds `r*r` last (`fld st(1); fmul st(2)`, `fld st(3); fmul st(4)`,
`faddp`, then `fld st(1); fmul st(2)`), where Android's `const float r2 = r * r; const float f2 = vDiff.MagnitudeSqr() + r2;`
gives `r*r` first, as do `vDiff.MagnitudeSqr() + p->GetBoundRadius() * p->GetBoundRadius()`
(`CTaskComplexAvoidEntity::ComputeSphere`, `66f6c0`).

**Try:** keep the radius in a local and square it in the sum: `const float r = p->GetBoundRadius(); const float f2 =
vDiff.MagnitudeSqr() + r * r;`. That matched. In the same function, Android's `vCentre += p->GetPosition();
iNoOfAccountedEntities++;` put the counter in `esi` and its `inc` after the position's load, where the original has it in
`edx` and `inc edx` right after loading `m_pMat`: the increment written first matched, in `CTaskComplexAvoidOtherPedWhile
Wandering::ComputeSphere` (`66a320`) too.
