# A self-comparison as a loop's first test leaves one top test without moving the frame

Family: loops

**Symptom:** the original's loop has ONE test at the top, and every path back (a switch's cases, its `ja` default) jumps
to that test, where ours is rotated (a guard test before the loop and a second copy at the bottom). The body ends in a
switch, so every `while`/`for (;;)`/goto spelling is rotated (docs/symptoms/2026-11-15-0323-*), and a `for` with an
increment isn't, but it halves the body's frequency, which changes inlining. Seen in
`CReplay::PlayBackThisFrameInterpolation` (45f380, a draft).

**Why:** rotation copies only the header block (#2583). With a first test whose value global optimisation can see,
`while (a && b)` rotates `a`, and both copies of `a` are then folded away, leaving `b` as a single top test that every
back edge reaches. A dead flag (`bool bDone = false; while (!bDone && b)`) does it, but it also makes a register-held
parameter's home slot live through the whole function (the logging compiler's `frame var` line for `_pAddress$` lists
every other variable as overlapping, against `0 3` without it), so the variables that shared that slot get one of their
own and the frame grows by 4 (45f380: 31 -> 113 masked). A self-comparison of that parameter, `while (pAddress ==
pAddress && b)`, folds the same way and leaves the frame alone.

**Try:** when the original's loop head has one test and yours is rotated, put a known-true first test in the
condition, `p == p` on a pointer the loop already uses, before a dead flag. It's invented text, so a match needs a
FAKEMATCH tag. `while (x = ..., p == p && b)` isn't rotated at all (rot.py logs `7`, header_exits) and gave the same
code here.

**Also seen:** stores through `RwFrameGetMatrix(pFrame)->pos.x` written out each time fold every offset into
`[frame + k]`, where a `RwMatrix *pMatrix` local is worked out with `add eax, 10h` once the first stores are done
(45f380, 10 masked lines).
