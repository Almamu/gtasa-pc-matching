# Brackets are pseudo-instructions that move the scheduler's 80-instruction region breaks

Family: order

**Symptom:** a long block (a run of transforms, a loop body with several vertices, a block of `Pow` calls) has a few
instructions scheduled differently from the original near one point, the rest of the block being identical, and
parentheses a long way from that point change it (the "redundant brackets change cl 13's code" family, #1706).

**Try:** read the logging compiler's `sched region` lines for the function. cl schedules a block in regions of at most
80 instructions plus a start node (82 `node` lines), cut from the block's start, and every pair of brackets round float
arithmetic that cl must not re-associate is a pseudo-instruction (`#615` in the log) that counts towards them and emits
nothing. If the block is capped (82 nodes) and the difference sits near a break, count how many instructions the
original's break is away (instructions it scheduled across the break that ours didn't), and remove or add that many
bracket pairs before it, which can need two at once (single-bracket searches miss these). `DrawCircleAtNearClip`
(727d60): `RADTOTABLE(DEGTORAD(a))` nests two bracketed products; `DEGTORAD(a) * (SIN_TABLE_SIZE / TWOPI)` at both
angle sites has two fewer `#615`s, the loop's first region ends two instructions later and the colour's `or`/`shl`
come before the cosine's `fld` as in the original (match). `ProcessBoatControl` (6dbce0): the old bracket round
TurnResistance.x's `Pow` call was one such pseudo-instruction; two arithmetic brackets (`1 / (1 + (1000 * x * x))`,
`((x * r) - x)`) put the break where the original's is and fixed two scheduling spots at once (16 -> 4 bytes). The
log's `sched node` lines show each `#615`, and a region's last node shows where it ends.
