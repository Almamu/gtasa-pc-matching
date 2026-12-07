# 2026-11-19: dec1, the maintainer's ruling 7 on gtasa-windows-matching#16: placeholder stubs

**Done:** comments only. Every stub of sa_modern#2870, sa_modern#2887, sa_modern#2901-#2929, sa_modern#2950, sa_modern#2977 and sa_modern#3016 was checked for uses and
evidence:
- for uses, a scan of gta_sa.exe and the compact exe for rel32 calls, jmps and Jccs to it, and for its address as a
  4-byte absolute (vtables, pointers, immediates), plus IDA's xrefs in the migrated database;
- for uses, its callers in our src/;
- for evidence, the issues' notes on Android and libGTASA.

None of the stubs has a reference in the exe. The scan's two hits are noise: a `jmp 406cd0` in SecuROM's encrypted
bytes at 41773e (not in the compact exe), and `0059b890` at 65dd4f, the bytes of a `nop; mov eax, 59h`.

**Untagged** (no use, no evidence): each tag becomes `// PC-only stub with no name or use in any source (was FAKEMATCH #N;
closed as unimprovable, maintainer 2026-11-19)`, with names unchanged. This covers sa_modern#2887, sa_modern#2901-#2908, sa_modern#2910-#2912,
sa_modern#2914, sa_modern#2916, sa_modern#2918-#2929, sa_modern#2950 and sa_modern#3016, plus hud.cpp's nullsub_344/nullsub_345 (sa_modern#2917) and Pad.cpp's IsPhaseEnded
and GetAverageWeapon (sa_modern#2977).

**Kept:**
- sa_modern#2870: Entity.cpp's three call sites go through the forwarding inlines.
- sa_modern#2909: the DWARF's undefined CCam members fit the pops.
- sa_modern#2913: fm2's Android names, ProcessPCSpecificStuff and UpdatePadsTillStable.
- sa_modern#2915: fm7 found them among Frontend.cpp's header inline copies.
- sa_modern#2917: IsInRange10To15 heads hud.cpp's inline copies.
- sa_modern#2977: the other sites are inlines with callers in src/.
