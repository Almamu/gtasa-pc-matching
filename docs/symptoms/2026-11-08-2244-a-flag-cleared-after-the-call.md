# A compare flag cleared after the call it follows

Family: order

**Symptom:** the original stores `mov byte ptr [esp + 0x10], 0` for the compare flag after a call and its `add esp`,
where ours stores it among the call's pushes (`mov byte ptr [esp + 0x34], 0` with nine arguments pending), as
Android sets the flag before the call.

**Try:** set it after the call in the source. In `CRunningScript::ProcessCommands1800To1899`'s
IS_CLOSEST_OBJECT_OF_TYPE_SMASHED_OR_DAMAGED (46d050, #29) `pObj = FindNearestObjectOfType(...); LatestCmpFlagResult
= FALSE;` matched. The reverse also happens: HAS_CHAR_BEEN_ARRESTED clears it before `GetAt`, and its source does too.
