# A test of bit 31 is a shift unless the and is signed

Family: branches

**Symptom:** a flag's test `(x & 0x80000000) != 0` on an unsigned `x` comes out `shr eax, 1Fh`, where the original has
`and eax, 80000000h` / `neg eax` / `sbb eax, eax` / `neg eax`, the code cl gives any other mask. Seen in
`_rwCPUHave3DNow` (`80dd00`, cpuext.c), whose three siblings test other CPUID bits with the same form and match.

**Try:** make the and signed. `RwInt32 features` with `(features & (1 << 31)) != 0` matched, and so did
`((RwInt32)features & (RwInt32)0x80000000) != 0`. A `?:`, `!!`, and an unsigned `(RwUInt32)(1 << 31)` mask kept the
shift. As the siblings are unsigned with hex masks, it's a FAKEMATCH there (#1772).
