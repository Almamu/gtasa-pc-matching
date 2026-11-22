# A located DWARF local holding a call result our text indexes with directly is a named copy PC folded

Family: locals

**Symptom:** ours writes a call's result straight into an expression, as `return
gMedicList[CTheZones::GetLevelPlayerIsIn()];`, and libGTASA's DWARF has a located local of a plain name on the line
before the one that uses it, and our text has no local of that name. Android's text names the result.

**Try:** name it as the DWARF does, on its own line, and use the name. nol6 (#3814) did that in streaming.cpp's five
`CStreaming::GetDefault*Model` functions (Cop, Medic, Ambulance, Fireman and FireEngine; streaming.cpp:2801, 2894,
2900, 2906 and 2927):

```cpp
    int32 level = CTheZones::GetLevelPlayerIsIn();
    return gMedicList[level];
```

libGTASA has `int32 level` located at 5201, 5340, 5349, 5358 and 5390, one line above each use. In GetDefaultCopModel
the inlined zones.h:169 load is interleaved with the 5202:21 rows, the array read in `\tint32 desiredCop =
gCopList[level];`, and 5201 has no row of its own, as the call is inlined. Android has the same copies
(its streaming.cpp:2689, 2776, 2782, 2788 and 2810). cl 13 gave the same bytes in all five, as a copy it folds
back. Look for these in
nol6's located missing items whose name Android declares and uses once
([11-22-1543](2026-11-22-1543-a-dwarf-local-with-a-constant-that-our-text-lacks-entirely-is-byte-neutral-almost-always-so-sort-a-scans-hits-by-androids-use-count.md)),
and check every one with its rows and try-func.
