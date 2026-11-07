# CPool::IsValidPtr ends in an if, not a return of !GetIsFree

Family: flow

**Symptom:** `CPool<CBuilding>::IsValidPtr`'s own copy (`404050`) ends `mov al, [edx + ecx]; shr al, 7; not al; and al, 1`,
where Android's `return !GetIsFree(index);` compiles to `not dl; movzx eax, dl; shr eax, 7`, one byte longer, as `cl` folds
the `!` into the shift. Inlined into `IsBuildingPointerValid` (`4040e0`), the original tests the flags with `cmp byte ptr
[edx + ecx], 0; js` straight to the `false` block, with `mov al, 1` falling through.

**Try:** `if (GetIsFree(index)) return false; return true;` in `IsValidPtr`, with `GetIsFree` as `m_aFlags[index] >> 7`.
Both matched, the caller written as `if (pBuilding == NULL) return false; if (pool.IsValidPtr(pBuilding)) return true;
return false;`: Android's nested `if (pBuilding)` puts the `push esi` before the null test, and its `== false` test lays the
`false` block out after a `jns`.
