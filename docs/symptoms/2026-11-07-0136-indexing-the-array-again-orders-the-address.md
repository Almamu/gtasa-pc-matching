# Indexing the global array again computes the offset first

Family: order

**Symptom:** `pReadInfo = &gpReadInfo[i]` compiles to `mov ecx, [gpReadInfo]; lea esi, [eax + eax*2]; shl esi, 4; add esi,
ecx`, where the original computes the offset in a scratch register first and loads the base after (`lea edx, [eax +
eax*2]; mov eax, [gpReadInfo]; shl edx, 4; lea esi, [edx + eax]`), and the scratch registers rotate from there. Seen in
`CdStreamThread` (`406560`, #8).

**Try:** write one access through the array instead of the pointer, so the offset is shared: `pReadInfo = &gpReadInfo[i];
gpReadInfo[i].loading = true;` matched. `gpReadInfo + i`, `i + gpReadInfo`, an `unsigned` index, a byte-offset cast or the
call in the index didn't change it. The same file's `CdStreamRead` reloads `gpReadInfo` for its overlapped branch while
using the pointer elsewhere, so the original did mix the two. In `CdStreamSync` and `CdStreamRead` the same change gives
the `lea` form but with base and offset swapped in it (`[eax + ecx]` for `[ecx + eax]`), which nothing tried fixed.
