# Testing bit 31 is a shift

Family: flow

**Symptom:** `return (x & 0x80000000) != 0;` is `and eax, 0x80000000; neg eax; sbb eax, eax; neg eax` in the original and
`shr eax, 0x1f` from `cl` 13.

**Try:** nothing found: `!= 0`, `? TRUE : FALSE`, `? 1 : 0`, `== 0x80000000`, `> 0` and a signed or unsigned operand all
give the shift or something longer. For other single bits both compilers shift (`(x & 0x00800000) != 0` is `shr eax, 0x17;
and eax, 1` in both), and for two bits both use the neg/sbb form. cpuext.c's `_rwCPUHave3DNow` (#380) stays a draft for it.
