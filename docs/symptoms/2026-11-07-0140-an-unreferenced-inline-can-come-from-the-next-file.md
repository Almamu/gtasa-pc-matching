# An unreferenced inline can come from the next file

Family: classes

**Symptom:** a run of unreferenced small functions at the end of a chunk, with nothing to name them by. `sub_4D3780` to
`sub_4D38E0`, listed under `AnimBlendUpdate.cpp`, are setters, a `CAnimBlock` constructor and a vector deleting destructor.

**Try:** translate the file that comes after them before giving up. All but seven came out of `AnimManager.cpp`, which starts
right after them at `4d3940`: its compile lists `SetGroupId`, `IsCreated`, `AddListLink`, `SetLinkPtr`, `SetFlags` and
`??_ECAnimBlendAssocGroup`, with the same bytes. Inline copies only used by a function still in `#ifdef NONMATCHING` don't come
out until it matches, like `CQuaternion::Invert` and `CAnimBlendHierarchy::SetCompressed`, used only by `LoadAnimFile`.
