# cl drops a call to a function of the same file whose result is thrown away

Family: calls

**Symptom:** the original calls a helper and throws its result away (`call _ChunkIsComplex`, then `eax` is overwritten),
and yours has no call at all, and no stores to the local the helper was given. `_rwStreamReadChunkHeader` (`7ed0f0`,
`babinary.c`, #357) fills a local `RwChunkHeaderInfo`, does `info.isComplex = ChunkIsComplex(&info);` and never reads it:
cl 13.00.9466 at `/O2 /G5 /d2inlS100` took the call out, and the whole `RwChunkHeaderInfo` with it (a `0x14` frame where
the original's is `0x28`). The SDK's `babinary.obj` (48 build 9044) keeps the call, with the game's bytes.

**Try:** nothing found: it's a draft. Inlining it isn't the only cause: with `ChunkIsComplex` kept out of line by
`#pragma auto_inline(off)`, defined either before `_rwStreamReadChunkHeader` or after it, the call still went. In
`RwStreamReadChunkHeaderInfo` (`7ed590`), which stores the result, the call stays.
