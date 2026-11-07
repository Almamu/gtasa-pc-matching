# `> -1` and not `>= 0` on a short

Family: flow

**Symptom:** `cmp cx, -1` / `jle` where ours has `test cx, cx` / `jl`, on an `int16` parameter
(`FurnitureSubGroup_c::GetFurniture`, `590ee0`; Android has `refId >= 0`).

**Try:** `if (refId > -1)`. It matched with nothing else changed.
