# A sum of two members of one object keeps its load order

Family: floats

**Symptom:** `fld [ecx + 4]; fadd [ecx + 0xc]` where the original has `fld [ecx + 0xc]; fadd [ecx + 4]`, in `CCollision::TestSphereBox` (4120c0), for `radius + centre.y`; the x and z tests beside it match, and `ProcessSphereBox` (412130), with the same tests, loads y first like ours. 2 bytes.

**Try:** nothing found. `cl` produced the same order for `r + y` and `y + r`, for the test on its own line, in one `||` chain with the others, negated into a single `return`, as an else-if chain, with the comparison turned round, with locals for the centre and radius (far worse), and with one to eight dead locals in front. The function is a draft.
