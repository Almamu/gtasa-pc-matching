# An index list written in two threes

Family: order

**Symptom:** a run of six `TempBufferRenderIndexList` stores comes out with one `add esi, 6` at the end, where the original
stores three, adds 3 to the index register, stores three more and adds 3 again (`CWaterLevel::RenderHighDetailWaterTriangle_OneLayer`,
`6e8780`, and its rectangle twin `6e91d0`).

**Try:** write the quad as two triangles, `TempBufferIndicesStored += 3` after each, indexing both from `+ 0`. Android's
single `+= 6` doesn't give it; with the split, `6e8780` matched.
