# Swapping a sum's operands changes which float stays in `st(0)`

Family: floats

**Symptom:** `fld [right]; fadd [left]` where the original has `fld [left]; fadd [right]`, and a later block that keeps both
values on the x87 stack where the original keeps only `left` and reads `right` back, in `CQuadTreeNode::InSector` and
`AddItem`. Android has `(newBB.left + newBB.right) * 0.5f`.

**Try:** `(newBB.right + newBB.left) * 0.5f`: the operand written second is the one loaded first. It fixed all eight sums,
and with them `InSector`'s 0x128 bytes against 0x110, once `CRect::DoesIntersect`, inlined there, was an outside test in
order (`left > r.right || right < r.left || bottom > r.top || top < r.bottom`).
