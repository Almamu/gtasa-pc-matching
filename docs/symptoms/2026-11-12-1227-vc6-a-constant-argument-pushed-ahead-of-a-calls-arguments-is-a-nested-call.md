# VC6: an outer call's constant argument pushed ahead of an inner call's arguments is a nested call

Family: calls

**Symptom:** a RenderWare draft under VC6 has `push 0FFFh` (RpGeometryLock's `rpGEOMETRYLOCKALL`) after
`RpGeometryCreate`'s call in ours, and before its three arguments in the original
(`push 0FFFh; push eax; push ecx; push esi; call RpGeometryCreate; push eax; call RpGeometryLock`). The registers and
stack slots differ from there to the end of the function, and earlier code (the zeros stored at the top, the flag tests)
looks unrelated but differs too. Seen in `RpGeometrySortByMaterial` (75dae0, bapipew.c), where Android has
`newGeom = RpGeometryCreate(...); newGeom = RpGeometryLock(newGeom, rpGEOMETRYLOCKALL);`.

**Try:** the calls nested, `newGeom = RpGeometryLock(RpGeometryCreate(numNewVerts, source->numTriangles, format),
rpGEOMETRYLOCKALL);`. VC6 pushes the outer call's arguments right to left as it reaches them, so the constant goes
first. Together with three other forms the binary shows, RpGeometrySortByMaterial matched from 1635 bytes off:

- two zero stores at the top, ahead of the first RwMalloc, are locals initialised at their declaration
  (`RwRGBA *preLitSrc = NULL, *preLitDest = NULL;`, in that order for the stores' order), with the else arm that
  cleared them dropped;
- `and ecx, 10h; cmp ecx, 10h; jne` and `and edx, 8; cmp dl, 8; jne` are tests written against the flag,
  `(flags & rpGEOMETRYNORMALS) == rpGEOMETRYNORMALS`, where `if (flags & ...)` gives `test`; the first test's
  `flags & 10h` is then kept in a slot for the later one;
- three RpGeometryDestroy calls where ours had four: the failed unlock jumps into the first failure's
  `RpGeometryDestroy(newGeom); return NULL;` once the success return is written first
  (`if (RpGeometryUnlock(newGeom)) { return newGeom; } RpGeometryDestroy(newGeom); return NULL;`).

Each of the four was needed: without any one of them the function stays hundreds of bytes off.
