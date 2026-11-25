# A pointer stepped in the `for` header is an induction variable, so a constant store through it keeps a loop rolled where a pointer local's doesn't

Family: loops

**Symptom:** a loop stays rolled only while one constant store goes through an address written from the counter
(`&a[i * 2]`), and every pointer form of it gets copied four times by cl 13
([11-15-2159](2026-11-15-2159-cl-13-unrolls-a-loop-unless-it-stores-a-constant-through-an-indexed-address.md)). So the
loop mixes the two kinds of addressing on one element, which reads as steering. `CSkidmarks::Render` (720640) is the
case: its first vertex is set through `vert` but its U by index (FAKEMATCH #2732, skidmarks.cpp:215-219;
[11-24-1647](2026-11-24-1647-a-live-constant-store-through-a-counter-indexed-address-keeps-a-loop-rolled-as-a-dead-ones-did-and-its-position-sets-the-latch-steps-but-it-still-steers.md)).

**Try:** step the pointer in the `for` header with the counter: `for (...; i++, v += 2)`. unr2 (2026-11-25, in
progress; hooked logging compiles of C2 13.00.9466, kit `~/.cache/gtasa-pc/fm/unr2/kit/`) read the veto that keeps
such loops rolled (`lur_check_invariant_store`, 10796aa5, status 15). It fires on a store through an indirect operand
whose base reaches the loop's induction variable through adds, multiplies and op 634 only, each defined inside the
loop, when the stored value is a constant or a local the loop doesn't define. It is a veto: it changes no count, no
factor and no strength reduction.

- **What breaks the chain is any named local in it.** A named local is defined by a copy, and a copy isn't an add or a
  multiply. So `T *v = &a[i]; v->u = 0`, `int k = i * 2; a[k].u = 0`, `v + 1`, `&v[1]`, `v++` in the body and
  `RwIm3DVertexGetNext(v)` all leave the loop to be unrolled (each measured).
- **A pointer that is itself an induction variable counts.** Stepped in the `for` header, `v`'s definition is the
  induction variable's update, so every constant store through `v` or `v + 1` keeps the loop rolled. A header-stepped
  `int` with a pointer local in the body doesn't.

Tiny cases (`~/.cache/gtasa-pc/fm/unr2/t`): pointer or index-local spellings k1-k4 and k6 unrolled; `buf[P*2].u = 0`
(k5) rolled; a header-stepped pointer (m1, c5) rolled; a header `int` with a pointer local (m2) and `vert++` twice in
the body (m4) unrolled; indexed stores (m3, m5) and an invariant parameter store (q1) rolled. A copy loop with as many
indirect loads as stores stays rolled through the other gate, the counts (rule 3 of 11-15-2159), whatever its
addressing.

Rolling it this way changes the latch: a pointer stepped in the header steps last
([11-15-2130](2026-11-15-2130-cl-13-latch-step-order-and-walking-pointer-merges.md)). unr2 also read where a walking
pointer's bias comes from. The pairing routine (10742b27) pops the address candidates in descending source number, which
is statement order. On a tie the later candidate survives and absorbs the rest. So with the x store going straight
through `vert`, Render's bias is the vertex's second address candidate: +4 (y) with the colour set before the position,
the original's bias; +8 (z) with the position first; +24 with V or the colour second; +28 or +64 with U second. The
outer loop's `aSkidmarks` pointer follows the same rule with use counts: RemoveTime (3 uses) takes the base, and one
more NumPoints use ties it, so NumPoints survives (+340 against +332).

**Issues:** #2732 (unr2's form for Render was still being measured when this was written; its result goes on #2732).
