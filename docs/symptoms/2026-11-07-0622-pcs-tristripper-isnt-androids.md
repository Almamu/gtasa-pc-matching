# PC's tristripper isn't Android's

Family: game

**Symptom:** Android's `bameshop.cpp` compiles to code that does other things than `rpworld.lib`'s `bameshop.obj`, which
has the game's bytes.

**Try:** let the SDK object decide (#346). On PC, `SortPolygons` orders a material's triangles by the triangle's own
`rasterIndex`, `pipelineIndex`, `textureIndex` and `matIndex` (fields of the SDK's `RpBuildMeshTriangle` that Android
doesn't have), not by the raster, pipeline, texture and material pointers. `TriStripFollow` takes the new triangle's third
vertex from its edge after the one it was entered by (`edge[(i + 1) % 3]`, `v2` if `tri1` is the triangle, else `v1`),
not from `triList`. `TriStripJoin` writes the next strip's
first index where Android copies an equal one from the joined strip, has no `j`, frees the joined entry once after the
unlinking and returns `TRUE`. `RpBuildMeshGenerateTriStrip` leaves degenerate triangles out before sorting and works on
that count, so `_rpTriStripMeshCreate` has no degenerate test and steps `poly` for every triangle. Allocation hints are
`rwMEMHINTDUR_FUNCTION | rwID_MESHMODULE` for temporaries and `rwMEMHINTDUR_EVENT` for what's kept.
