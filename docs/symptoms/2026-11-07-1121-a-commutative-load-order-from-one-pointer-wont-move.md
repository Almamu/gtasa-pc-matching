# A sum of two members of one object keeps its load order

Family: floats

**Symptom:** `fld [ecx + 4]; fadd [ecx + 0xc]` where the original has `fld [ecx + 0xc]; fadd [ecx + 4]`, in `CCollision::TestSphereBox` (4120c0), for `radius + centre.y`; the x and z tests beside it match, and `ProcessSphereBox` (412130), with the same tests, loads y first like ours. 2 bytes.

**Try:** nothing found. `cl` produced the same order for `r + y` and `y + r`, for the test on its own line, in one `||` chain with the others, negated into a single `return`, as an else-if chain, with the comparison turned round, with locals for the centre and radius (far worse), and with one to eight dead locals in front. The function is a draft.

**Also seen** in two of TaskSeekEntity.cpp's seek-position calculators (#266). Both are drafts:
- `CEntitySeekPosCalculatorXYOffset::ComputeEntitySeekPos` (6946a0, 8 bytes): the original adds x as position + offset, and y and z as offset + position. cl gives offset + position for all three, with `FromAdd`'s arguments either way round and with the sum written per component.
- `CEntitySeekPosCalculatorRadiusAngleOffset::ComputeEntitySeekPos` (6946f0, 2 bytes): the original's `m_fRadius * cos` loads the radius first. `vDir *= m_fRadius`, `FromMultiply`, `vDir * m_fRadius` and `m_fRadius * vDir` all load the cos first.
