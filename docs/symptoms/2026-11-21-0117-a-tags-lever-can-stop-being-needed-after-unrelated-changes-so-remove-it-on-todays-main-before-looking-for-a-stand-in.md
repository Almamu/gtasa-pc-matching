# A tag's lever can stop being needed after unrelated changes, so remove it on today's main before looking for a stand-in

Family: tools

**Symptom:** a FAKEMATCH-tagged form was measured as needed when it landed, and a cleanup pass is about to search for
a plain spelling that gives the same code.

**Try:** first take the lever out on today's main and build. Other parts of the function, or the file around it, may
have changed since, and the plain form may match by itself now. rwx (#3639) found `rxD3D9SubmitNode` (80e270,
nodeD3D9SubmitNoLight.c, #3002) tagged for an identical-arms counter, `RwUInt32 i = useTexCoords ? numVertices :
numVertices;`, which fwd had needed for the object's colouring. On main at c88342874, with the three class-O parts
accepted since, `RwUInt32 i = numVertices;` (the unindexed path's own form) gives the object's bytes under VC6 and
with build.py. The `?:` had only moved the jump tables' `$L` numbers up 2, and the SDK object has 11 more there than
ours anyway, so the labels couldn't tell the two apart. The tag went and #3002 closed. The other three RW tags rwx
re-measured the same way (#3039, #2975, #2670) were still needed. Payments are the same
([11-20-1052](2026-11-20-1052-re-measure-a-blocked-payments-cost-on-current-main-before-paying-it.md)): a measurement
holds only for the tree it was taken on.

**The other way round (cnr, #3660):** an untagged omission can stop being needed too. World.cpp's
`CWorld::FindMissionEntitiesIntersectingCubeSectorList` (565300) left out Android's unused `CVector Diff`, as with it
the first test loaded the position's x before the bound radius. libGTASA's DWARF has it (3183, no location), and on
081eff437 it gives the same bytes, so it's declared now:

```cpp
// Diff is libGTASA's DWARF local (3183, no location), unused here as in Android's text
...
{
    CVector Diff;
    CEntity *pEntity;
```

So a comment saying a DWARF local or form "differs" is a measurement of its tree: re-try it, as the tags are.
