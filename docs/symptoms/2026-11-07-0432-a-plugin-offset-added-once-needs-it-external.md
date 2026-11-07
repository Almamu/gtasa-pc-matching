# A plugin's offset added once needs the offset external

Family: locals

**Symptom:** the one in [2026-11-06-2149](2026-11-06-2149-renderwares-compiler-adds-a-plugin-offset-once.md): `add ecx, eax` then
`[ecx + 8]`, `[ecx + 4]`, `[ecx]`, where cl gives `[ecx + eax + 8]`. Seen in `ClumpInitCameraEx` and `ClumpInitLightExt`
(`749880`, `7498b0`, #337), and in `RpClumpAddLight`, `RpClumpRemoveLight`, `RpClumpAddCamera` and `RpClumpRemoveCamera`, where
the offset was also loaded too late and a third register got pushed.

**Try:** declare the offset `extern`, with an alias to its label in `config/aliases/`. All six then matched with plain field
stores (`rwLLLinkInitialize(&ext->inClumpLink); ext->clump = NULL;`), with no `memset`. `static` was the difference, as in
[2026-11-06-2259](2026-11-06-2259-cl-doesnt-reload-a-static-whose-address-isnt-taken.md). It's a FAKEMATCH when the SDK's
object has it static (#774). Not tried yet on `WorldInitCameraExt` and the others in `baworobj.c`.
