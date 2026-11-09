# A test repeated through another address belongs to an inline

Family: calls

**Symptom:** after one inline's loop the original tests the same member again, but through a different address expression
(`mov cl, [eax*4 + list+20h]` first, then `cmp byte ptr [eax + 20h], 0` with `eax` = the element's address), so `cl` could
not merge the two loads. In `CAttractorScanner::GetNearestPedNotUsingAttractor` (`603570`) this is
`IsUserModel(...) || IsUserType(...)` on `CScripted2dEffects::ms_userLists[i]`.

**Try:** give the second inline the same early test: PC's `CEffectUserList::IsUserType` starts with
`if (!m_bUseList) return true;` like `IsUserModel`, though Android's doesn't. Where both reads use one address (the
element in a register, as in `CTaskComplexUseClosestFreeScriptedAttractor::ComputeClosestFreeScriptedEffect` at `634740`),
`cl` merges them and the second test doesn't show, so that function can't tell the two versions apart.
