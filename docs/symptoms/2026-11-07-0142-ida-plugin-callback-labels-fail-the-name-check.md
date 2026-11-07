# IDA's plugin callback labels fail the name check

Family: tools

**Symptom:** a RenderWare plugin attach function matches byte for byte, but `try-func.py` reports `+1:
?RpGeometry2dEffectCopy@@YAPAXPAXPBXHH@Z went to pl253F2F8_copy`, and the same for each callback. IDA names the callbacks
of a plugin `pl<plugin ID>_construct`, `_destruct`, `_copy`, `_read`, `_write` and `_getSize` (here `0x253F2F8`, the 2d
effect plugin), and those labels count as names, not placeholders.

**Try:** rename them across `asm/` to the Itanium name of Android's `static` function (`_ZL29RpGeometry2dEffectConstructorPvii`,
`_ZL28RpGeometry2dEffectStreamReadP8RwStreamiPvii`...), with `grep -rlw` and `sed` with `\b`, then `build.py`. The asm
files keep their names. A function-local static works the same way: the read callback's `static int32 particleTxdSlot`
had the label `index`, renamed to `_ZZL28RpGeometry2dEffectStreamReadP8RwStreamiPviiE15particleTxdSlot` (#95). Other
plugins' callbacks (`pl253F2FE_*` at `72f9c0`...) will need the same.
