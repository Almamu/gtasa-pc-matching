# Redundant parentheses around a call move a reload in an unrolled loop

Family: order

**Symptom:** a four-round loop that cl unrolls matches in every round but one, where a reload of an argument (`mov esi, [esp + 0x2c]`, the `ds` pointer) sits after the `fchs` instead of between the x term's `fmul` and its `faddp`: 8 bytes. Seen in `CPedGeometryAnalyser::ComputeEntityBoundingBoxSegmentPlanesUncached` (`5f1750`, #238), with `ds[i] = -DotProduct(normals[i], in_corners[i]);`.

**Try:** `ds[i] = -(DotProduct(normals[i], in_corners[i]));` matched, as did a local (`float d = DotProduct(...); ds[i] = -d;`). Fifteen other forms didn't, Android's operand order among them. It's a FAKEMATCH (#1092).
