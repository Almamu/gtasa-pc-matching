# An inline used only inside another inline gets a copy too, which decides same-bytes placeholders

Family: calls

**Symptom:** two or three unreferenced placeholders in different files have the same bytes, and each could be one of
several inlines: `sub_4082F0` (streaming.cpp) and `sub_424200` (carctrl.cpp) are both
`CModelInfo::GetColModel(int)` or `GetBoundingBox(int)`, and `sub_406E00` (streaming.cpp) and `sub_410330` (ColStore.cpp)
both `CBaseModelInfo::GetColModel()` or `GetBoundingBox()`.

**Try:** follow what each inline's body uses, as cl emits a copy of an inline that is only called from another inline's body.
In streaming.cpp, Android's `CEntity::GetBoundRadius` (`CModelInfo::GetBoundingBox(m_nModelIndex).GetBoundRadius()`)
lists `?GetBoundingBox@CModelInfo@@SAAAVCBoundingBox@@H@Z` and `?GetBoundingBox@CBaseModelInfo@@QAEAAVCBoundingBox@@XZ`, and
no `GetColModel` at all. Only one copy of each name is kept, the first object's, so: 4082f0 and 406e00 are the two
`GetBoundingBox`es, ColStore.cpp's 410330 is `CBaseModelInfo::GetColModel()` (its `RemoveCol` uses `HasColModel`,
`DoesItOwnTheColModel` and `GetColModel`, the copies at 410310-410330), and carctrl.cpp's 424200 is
`CModelInfo::GetColModel(int)`. All four match that way.
