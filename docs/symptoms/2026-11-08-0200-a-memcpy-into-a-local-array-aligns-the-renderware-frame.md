# A memcpy into a local array aligns a RenderWare function's frame

Family: locals

**Symptom:** yours opens `push ebp / mov ebp, esp / and esp, 0FFFFFFF8h` and reads the arguments from `[ebp + 8]`, where the
original has a plain `sub esp, 108h`. Seen in `RwD3D9DDSTextureRead` (`820a10`, #341, `d3d9dxttex.c`), whose SDK object (48
build 9044) has the game's bytes: it copies an image path element into `RwChar fullPathName[256]` with
`memcpy(fullPathName, path, pathLength)`, which cl inlines as `rep movsd` / `rep movsb`.

**Try:** nothing found that keeps the memcpy. Taking the memcpy out (or `rwstrncpy`, or `memmove`, which isn't inlined) gives
the plain frame, and so does leaving everything else in place; wrapping the array in a struct, `&fullPathName[0]` and casts
don't. It's the inlined copy into the local array (at the RenderWare flags, `/O2 /G5`) that asks for the 8-byte alignment,
not the array's size: `p2heap.c`'s `RwChar string[256]` and the `RwError` of `RWERRORCORE` don't. Left as a draft.
