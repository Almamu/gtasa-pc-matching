# An explicit instantiation of a template member changes how its callers compile

Family: calls

**Symptom:** with a template member's only out-of-line caller a draft, the member's own copy (`ComputeSeekPos`, 665dc0, of
`CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>`) isn't emitted. Instantiating it explicitly
(`template CVector CTaskComplexSeekEntity<...>::ComputeSeekPos(const CPed *) const;`) emits it, and it matches, but the
build then stops matching in an accepted sibling, `CreateSubTask` (665270), which inlines it: a frame of 0x18 bytes
against 0x24.

**Try:** leave the draft that calls it (`ControlSubTask`, 665760) compiled, outside `#ifdef NONMATCHING`, with its row
`nonmatching` and a comment saying why: its call emits the copy, and nothing else changes (#259). Explicit instantiation
still works where nothing in the file inlines the member (script9.cpp's RadiusAngleOffset instance, #70).
