# 2026-11-19: fmb, the maintainer's ruling on class U: 14 issues' tags become notes

**Done:** comments and CONTRIBUTING.md only, so neither exe's bytes change. The maintainer accepted class U of fmb's
triage on gtasa-windows-matching#16 (2026-11-20) as the original's source. The class covers plain forms that libGTASA can't tell from
Android's, either because the r15c splice is identical or because the rows have the row-less room the form needs,
where cl rejects every other plain form tried. This is sa_modern#2129's footing, and the ruling also settles aud18's re-tag of
sa_modern#3027. Each tag becomes a note that names the class and keeps its measurements.

The 23 tags of sa_modern#798, sa_modern#1751, sa_modern#2113, sa_modern#2182, sa_modern#2237, sa_modern#2403, sa_modern#2429, sa_modern#2658, sa_modern#2830, sa_modern#2832, sa_modern#2862, sa_modern#3005, sa_modern#3027 and sa_modern#3284 are
now notes.

CONTRIBUTING.md gets one policy line next to the others, listing the classes the maintainer accepted (U, T, K, ST,
M9, O's plain parts, B's PC-only brackets) with P1 and S1, so later agents don't tag them again. The debt classes
(L, D, V, I, W, N, R, H) stay tagged.

**Next:** T, K and M9, ST, and O's plain parts with B's PC-only half, each in its own PR.
