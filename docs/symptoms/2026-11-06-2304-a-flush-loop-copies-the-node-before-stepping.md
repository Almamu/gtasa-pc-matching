# A list flush keeps the node in a copy and steps the loop variable first

Family: order

**Symptom:** `CPtrListSingleLink::Flush` and `CPtrListDoubleLink::Flush` (`552400`, `552470`) with Android's body, a `pNext`
local read before `Remove` and `delete` and assigned to `pNode` at the end, hold the node in `eax` and the next one in `edi`,
and test the head before pushing `ebx`. The original pushes `ebx` first, keeps the loop variable in `ebx`, copies it to
`eax`, and takes `lea edi, [ebx + 4]` for the next pointer, which `Remove` reads again.

**Try:** Android's shape from its own `CPtrListSingleLink::Remove(void *)`: `CPtrNodeSingleLink *pOldNode = pNode; pNode =
pNode->GetNextPtr(); pOldNode->Remove(*this); delete pOldNode;`. Both lists' `Flush` matched that way (#165).
