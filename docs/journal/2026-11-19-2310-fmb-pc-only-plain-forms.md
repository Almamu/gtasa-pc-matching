# 2026-11-19: fmb, four PC-only tags whose form is plain C and the only one measured to match (sa_modern#2035, sa_modern#2252, sa_modern#2895, sa_modern#2978)

**Done:** comments only, so neither exe's bytes change. Four FAKEMATCH tags become plain notes, and their issues close.
They are one class from fmb's triage of the 183 open FAKEMATCH issues (posted on gtasa-windows-matching#16): PC-only code, so there's no
Android text, no libGTASA row and no DWARF to contradict anything; the tagged form is plain C, with nothing dead,
volatile, padded or invented in it; and every other plain form tried was measured to give other bytes. Under those
three conditions the tagged form is the one plain text the bytes allow, so it's taken as PC's own source, the same
reasoning as ruling 5's class A on gtasa-windows-matching#16 (sa_modern#2129, sa_modern#1032, sa_modern#1772).

- **sa_modern#2035** `GetTexturePoolsMemoryUsed` (730660, TexturePool.cpp): the count read from the global three times, the
  pointer before the counter. One read into a local, the counter first and nine for/while/do loops (gc8, n4b, gp3e,
  fm1, fm9 in its own unit) all differ (7-42 bytes).
- **sa_modern#2252** `WinMain` (748710, osw.cpp): the movie-skip test written once per game state. One body under both labels is
  5 bytes off, and so is the `||` chain split at either join; the two copies in numeric case order are 133 off. A macro
  shared by both states would be the same text after preprocessing.
- **sa_modern#2895** `SetUpReplayCamera` (was sub_45d060, replay.cpp): Forward, Up and Right declared at the function's top. In
  case 2's block, in a block round the switch or in the switch body they're 5 bytes off (fm-2895, renum).
- **sa_modern#2978** `Resolutions` (745920, osw.cpp): the flag test written constant-first. About 20 spellings with the mask
  first all narrow the test (222 bytes); the authors write flag tests constant-first elsewhere (Android's pipeline code,
  rpworld.h). fm9's point that the same file tests the flag plainly five times is a style hint from other statements,
  not a row, and it's kept in the issue.

**Decided:** issues in this class that also carry invented parts (dead flag blocks, probes, brackets) stay open, as do
PC-only forms where a second plain text matches too (sa_modern#2659's `MagnitudeSqr`, sa_modern#2869's array or struct, sa_modern#1973's two
copies): those go to the maintainer as their own class in the gtasa-windows-matching#16 write-up.
