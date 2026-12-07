# 2026-11-20: fmb, the maintainer's rulings on O's plain parts and B's PC-only half

**Done:** comments only, so neither exe's bytes change. The maintainer accepted two more parts of fmb's gtasa-windows-matching#16 triage as
the original's source (2026-11-20).

**O, the plain parts of RW D3D9 code read off the SDK object.** The plain parts are locals, per-block declarations,
statement orders and splits, statements written in both paths, and case groups written apart. Brackets, volatiles,
casts used as levers, invented flags, dead stores and copied tests reached through labels stay tagged.
- Closed: sa_modern#2667 (the read order), sa_modern#2854 (the five assignments and the colour local), sa_modern#2951 (the block's own
  reciprocal) and sa_modern#3010 (every part).
- Partly done, still open:
  - sa_modern#2975: only the brackets round -cosAngle stay tagged.
  - sa_modern#3002: only the identical-arms counter stays tagged.
  - sa_modern#3039: the copied tests reached through labels, the goto to the join and w's dead initialiser stay tagged.
- Unchanged: sa_modern#2265 (brackets only) and sa_modern#2670 (an invented debug flag and a cast lever).

**B, brackets in PC-only code, where no column can exist.**
- sa_modern#1622: DrawPlayerInfo's doubled parentheses.
- sa_modern#2661: ScanWorld's written-out dot product, its bracket and cast.
- sa_modern#2776: DrawRadar's disc brackets. Its split angle and doubled thumb y are plain PC-only forms with every subset
  measured, as P1.

All three close.
