# An inlined memcpy into a big local array aligns the frame

Family: locals

**Symptom:** yours starts `push ebp; mov ebp, esp; and esp, 0FFFFFFF8h` and reads its arguments from `ebp`, where the
original has a plain `sub esp, 100h` and keeps an argument in `ebp`. `RwStreamWriteReal` (`7ed3d0`, `babinary.c`, #357) does
`memcpy(convertBuffer, reals, bytesToWrite)` into a `RwUInt8 convertBuffer[256]` with a variable size, which cl 13.00.9466
at `/O2 /G5 /d2inlS100` inlines as `rep movsd` and `rep movsb`. The SDK's `babinary.obj` (48 build 9044) has the game's bytes.

**Try:** it's the copy: with the `memcpy` taken out, or a 16-byte buffer, cl didn't align the frame, but a 252-byte one
still did. `RwUInt32`, `RwInt32` or `RwReal convertBuffer[64]`, `&convertBuffer[0]`, casts on `memcpy`'s arguments and a
257-byte buffer all aligned too. `memmove` in its place still differed, from `+0xb` on. Nothing natural found: it's a
draft.
