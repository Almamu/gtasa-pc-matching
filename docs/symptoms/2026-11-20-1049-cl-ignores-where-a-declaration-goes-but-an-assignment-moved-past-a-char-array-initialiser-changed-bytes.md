# cl ignores where a declaration goes, but an assignment moved past a `char` array's initialiser changed its bytes

Family: order

**Symptom:** you're placing declarations and assignments where libGTASA's DWARF and rows put them, and want to know
whether cl 13 will notice.

**Try:** expect no change, and still run try-func on the whole file. In dcl2 (#3569, 43 locals in 40 functions) cl gave
the same bytes for every declaration position, and also when an assignment moved past statements that don't touch
its variable, with one exception. `CDirectory::ReadDirFile` lost its match (1 failed) when `OpenFile`'s assignment
moved past `char tag[5] = "";`. The DWARF order has OpenFile before tag's declaration, as ours does, so the version that
landed keeps it there:

```cpp
int32 fid;
DirectoryInfo info;

fid = CFileMgr::OpenFile(pFilename, "rb");

char tag[5] = "";
int32 numEntries;
```

Only this one case was seen, so it isn't known whether other aggregate initialisers act as such a barrier.
