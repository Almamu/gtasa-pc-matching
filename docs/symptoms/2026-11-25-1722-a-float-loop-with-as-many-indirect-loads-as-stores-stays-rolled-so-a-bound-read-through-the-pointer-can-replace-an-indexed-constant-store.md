# A float loop with as many indirect loads as stores stays rolled, so a bound read through the pointer can replace an indexed constant store

Family: loops

**Symptom:** a loop stays rolled only while one constant store goes through an address written from the counter, and
every form that sets the element through a pointer gets copied four times by cl 13. `CSkidmarks::Render` (720640) is
the case: its first vertex is set through `vert` but its U by index, which steers cl's unroller (FAKEMATCH #2732,
skidmarks.cpp:215-219;
[11-24-1647](2026-11-24-1647-a-live-constant-store-through-a-counter-indexed-address-keeps-a-loop-rolled-as-a-dead-ones-did-and-its-position-sets-the-latch-steps-but-it-still-steers.md)).

**Try:** look for the unroller's other gate. unr2 (2026-11-25, PR to come; hooked logging compiles of C2 13.00.9466,
kit `~/.cache/gtasa-pc/fm/unr2/kit/`) read both gates that keep a counted loop rolled. The rules in
[11-15-2159](2026-11-15-2159-cl-13-unrolls-a-loop-unless-it-stores-a-constant-through-an-indexed-address.md) are right,
and two of them can be made exact:

- **The count gate** (`lur_factor_counted`, 10796530). A float loop whose indirect loads equal its indirect stores, in
  the intermediate code before strength reduction, is never unrolled, whatever its addressing. Reading one member
  through the pointer instead of from a local copy adds a load and can flip it.
- **The invariant-store veto** (`lur_check_invariant_store`, 10796aa5, status 15). It fires on a store of a constant,
  or of a local the loop doesn't define, through an address whose base reaches the counter by adds and multiplies
  only. It changes no count, factor or strength reduction. Any named local in that chain breaks it, as a named local
  is defined by a copy: `T *v = &a[i]`, `int k = i * 2; a[k]`, `v + 1`, `&v[1]`, `v++` and `RwIm3DVertexGetNext(v)`
  were each measured. A pointer stepped in the `for` header (`i++, v += 2`) does count, because its definition is the
  counter's update.

In Render, with every setter through the DWARF's one `vert` (reassigned for the second vertex, U before V, Android's
order), the loop had 11 indirect loads for 12 stores and was copied (0x650 bytes). Reading the bound through the
pointer in the brightness test, `Point == pSkidmark->NumPoints` where ours had `numPoints` (skidmarks.cpp:203), makes
it 12 for 12. Then it stays rolled with no indexed store, and its body, latch and walking-pointer bias (+4) are the
original's. libGTASA's columns back it: its skidmarks.cpp:501 has the `||` at 20 and the `&&` at 54, a 20-character
operand after `Point == `, which is `pSkidmark->NumPoints`. Its 497:47 puts `Point++` after a 9-character bound, so the
`for` header keeps `numPoints` (a DWARF `const int32` at its line 496).

The 35 bytes left were outside the loop: the outer `aSkidmarks` walking pointer biased at +340 for the original's
+332. The pairing routine (10742b27) pops address candidates in statement order, and on a tie the later candidate
survives and absorbs the rest. RemoveTime's and NumPoints' candidates tied at 4 uses each, so NumPoints survived.
`switch (pSkidmark->Type)` for `aSkidmarks[C].Type` (skidmarks.cpp:159) was the only one of 12 single spellings that
gave the same bytes. It is also libGTASA's form (corrected by aud62, below).

**Correction (aud62, 2026-11-25):** those columns aren't `[`s. Android's r15c clang gives a member read the column of
the member's name, for `a[i].m` as for `p->m`, address arithmetic included (a tiny case at depth 4:
`switch (aSkidmarks[C].Type)` 27, `switch(aSkidmarks[C].Type)` 26, `switch (pSkidmark->Type)` 24,
`switch(pSkidmark->Type)` 23). So libGTASA's 452:23 is `Type` in `switch(pSkidmark->Type)`. The tests' own columns
say the same: 446:6 and 449:7 put each condition right after `if(`, and their reads at 446:17 and 449:18 are 11
characters on, the length of `pSkidmark->`, not `aSkidmarks[C].` (14). 492:21/34/45 fit
`255 *(pSkidmark->RemoveTime - `. The original read these members through `pSkidmark`, and the landed switch is its
form.

Other forms measured (`runs/results.tsv`): a pointer stepped in the `for` header stays rolled but steps the vertex
last (55 bytes off); both vertices by index have the wrong latch (31 to 108); Android's form, the second vertex by
index, has the latch's steps in another order. Two pointer families, one by index and one through a pointer, never
merge in the first pairing, and the later survivor sets the bias.

**Issues:** #2732: unr2 removes the tag, same bytes (its PR wasn't open when this was written).
