# A field stored back unchanged is a decrement undone by an inlined increment

Family: inlining

**Symptom:** a function loads a field and stores the same value straight back (`mov eax, [ecx + 0x10]` / `mov edx, [ecx +
0xc]` / `mov [ecx + 0x10], eax`), where a near copy of it increments the field. `m_nNumAdded = m_nNumAdded;` comes out
with no load or store at all. Seen in `RwCam.cpp`'s pools: `sub_730ad0` and `sub_730B00` are `Add` with the field's
`++` gone, called after a `Resize` when the first `Add` didn't fit.

**Try:** decrement the field and call the function with the increment: `m_nNumAdded--; return Add(pTexture);`. Both
matched, and so did the copies inlined into callers that go through a pointer or a reference. On a global object, cl
drops the load and store: pool 0 in `sub_730b70` only matched once it was used through a reference
(`D3DTexturePool &pool = gTexturePools[0];`), not as `gTexturePools[0].Add(...)`.
