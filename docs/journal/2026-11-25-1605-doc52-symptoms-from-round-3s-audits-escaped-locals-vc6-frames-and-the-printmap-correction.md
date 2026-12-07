# 2026-11-25: doc52, symptoms from round 3's audits, escaped locals, VC6 frames and the PrintMap correction

**Done.** A docs pass over the round-3 results since doc51 (sa_modern#4134): aud58 (sa_modern#4133), aud59, hdr (sa_modern#4131) with aud60's
audit, esc (sa_modern#4136) with mrl's audit and measurements, vcf (sa_modern#4138), lds (sa_modern#4139), pch2 and l61 (PR to come). Each
finding is a file in `docs/symptoms/2026-11-25-1543-*` (17), marked with the issues it resolves or proves blocked:

- aud58: VC6 pushes callee-saved registers after an early return in written-out code too, so only labels, argument
  order, `$T` parameters and frame regions show an expanded copy; an inline budget that fits shows a shared start was
  a function, not how many or what they return (sa_modern#2167 reopened, tag back).
- aud59: sa_modern#4127's single scheduler pairs are plain code; only nodes ahead of the cut in stream order count.
- hdr and aud60: a declaration Android's own first draft makes in the same file is at home there (date both sides with
  `git log -L`; five sa_modern#4061 sites became notes); Android's "needed here" redeclaration is a backed payment that moves
  only the keys after it; a precompiled inline is expanded into a recursive caller where text isn't, and pch2 showed
  the original had Streaming.h precompiled anyway (sa_modern#3258's placement half backed).
- esc and mrl: a dead store to an escaped local survives only when a call can follow it in its scope (sa_modern#1067
  resolved, mrl's re-test agrees); an expression written twice that C2 merges adds early temporaries with no code, so
  it moves every late number by whole pools only (mrl: gtasa-windows-matching#7, sa_modern#2735 and sa_modern#2730 blocked by arithmetic, sa_modern#2671 by
  readability, sa_modern#2751 not applicable); replay's case-5 probe is two probes (gtasa-windows-matching#9 blocked).
- l61: a stand-in's signature is read from the exe's calls (sa_modern#4061's CHeli resolved, CShadows count-blocked: -2 on
  gHCM), and its macro findings extend the Android-declaration and scheduler-pair files.
- vcf: VC6 orders same-size locals by memory references, so cp.y's home gives InstTangent's frame; VC6 homes the member
  defined first (gtasa-windows-matching#15 blocked); a volatile at a call buys a register permutation through another range's priority
  (sa_modern#2726 blocked).
- lds: PrintMap's probe moves the CRect's `$T`s by winning pool 1024; an unused-result inline call holds one early
  temporary from import to its expansion; a mask folds only in one expression (sa_modern#2730's lead closed); a guarded do-while
  gets the numbers but not the down-counter (gtasa-windows-matching#14 blocked).

**Corrected.**
- 11-25-1407's PrintMap file ("moves no number, breaks an x87 carry") was wrong and is replaced by lds's file. The
  late-temporary file's closing line and 11-24-1647's PrintMap sentence now say the `$T`s move. doc51's journal entry
  has notes.
- 11-25-1300 still listed late pushes among an expanded copy's signs; that paragraph now says pushes show nothing.
  decompiling.md's sa_modern#2167 sentence says the four statics are a written form, chosen by the budget. vch's journal entry
  has a note.
- cfa's gtasa-windows-matching#7 bullet and summary now name the merged-repeat lever, with mrl's limit: whole pools, never the residue
  gtasa-windows-matching#7 needs, so cfa's proof stands. The
  late-temporary file's sa_modern#2730 lead is marked closed.
- vcv's two VC6 files (sa_modern#2726, gtasa-windows-matching#15) point to vcf's mechanisms; the out-of-date tag comments they mention were rewritten
  by sa_modern#4138 and sa_modern#4139. 11-25-1302 says what "anywhere ahead of the cut" means. The `.rdata` file's sa_modern#3258 lead moved to
  its own file, and pch2's gtasa-windows-matching#17 trade is added.

**Learned.** Counts can hide a numbering: compare the `$T`s too. A lever's first reading can overstate it: esc's repeat
looked like a late-temporary lever, and mrl showed it moves early pools only. A redundant declaration is fine when it's
Android's text at Android's place, and the date check has to run on both sides. A build-setting lead has to check `.bss`
and `.rdata`, not only the functions.

**Next.** gtasa-windows-matching#14 needs an inline call with a used result expanded after the race, or two fewer locals live at it.
sa_modern#2726 needs about 6 priority points between raster and the row counter, with the same instructions. sa_modern#3258's names
half has no evidence either way. pch2's 16 units with an empty `/Yu` (link7 146 in 72 objects to 109 in 57) are the
maintainer's build decision (sa_modern#3750).
