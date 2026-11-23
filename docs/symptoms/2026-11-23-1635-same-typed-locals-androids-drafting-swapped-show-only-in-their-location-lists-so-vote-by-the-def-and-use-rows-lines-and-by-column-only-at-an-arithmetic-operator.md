# Same-typed locals Android's drafting swapped show only in their location lists, so vote by the def and use rows' lines, and by column only at an arithmetic operator

Family: locals

**Symptom:** two locals of one type each pair with a DIE by name, and the DIEs fit their declaration lines, blocks and
type. cl 13 gives the same bytes whichever name goes where, and Android's text has the same names in the same places.
Nothing in the text or the bytes shows that the two are the wrong way round. aud32 (#3932) found one such pair in
`CQuaternion::Slerp`
([11-23-1015](2026-11-23-1015-pair-a-local-with-a-differently-named-dwarf-local-by-declaration-line-block-type-and-the-use-rows-columns-and-rename-only-where-one-candidate-is-left.md)).

**Try:** read each DIE's role from its location list and the rows of the instructions in its ranges. rol (#3948) did
this for every accepted cl 13 function mapped to libGTASA: 9,438 functions, and 3,961 groups of two or more same-typed
locals in 2,141 of them. For each DIE, an instruction in one of its ranges that reads the register is a use. The
instruction that writes the register just before a range starts is the def. Map each of those rows to our statement
through the line-diff table, and note which of the group's names that statement holds. The checker reports Slerp's text
from before #3932 as a swap and today's as right. It found five swaps, and each was fixed with the same bytes. All five
are in Android's text too, so they came in with its drafting. Two of them show the method:

- `TidyUpModelInfo2` (53c440). `pAtomic` (DIE 2264) is R8 over [+0x30,+0x84). Row 2272:6 loads `[r8, #0x18]` from
  it, and 2273:22 stores to it, so it is the entity's RW object. `pLodAtomic` (2268) is R6 over [+0x2c,+0x86). Row
  2269:41's `ldr r5, [r6, #0x18]` reads its geometry, and 2274:24 stores to it, so it is the model info's atomic. Ours
  had the names the other way round (Game.cpp:706-717 now).
- `CEscalator::AddThisOne` (717970). `LengthB` (3048) is D2 over [+0x11e,+0x12a), and `LengthA` is D0 over
  [+0x122,+0x12e). Row 3073:37's `vdiv.f32 s4, s4, s6` divides LengthB by 0.4, and 3074:46's `vdiv.f32 s0, s0, s8`
  divides LengthA by 3.2. Row 3073's other columns also give its operand order: the `+ 1.0` at :27, and the conversion
  and store at :23 (the `=`). One tab in, that is `NumNormalStepsNeeded = 1 + LengthB / 0.4f;` (fluff.cpp:324). Ours
  had `LengthA / 0.4f + 1.0f`, which puts the `/` at :33 and the `+` at :40.

The other three were `CRunningScript::ScriptTaskPickUpObject`'s `pTask`/`pTaskSecond`, the three SET_*_HEADING
commands in `ProcessCommands300To399`, which now use `fHeading` (NewHeading's DIE has ranges only in the three
restart commands), and `CTaskSimpleFight::FightStrike`'s uses of `fTempDist` and `fSphereDist`. In FightStrike,
`fSphereDist` (1286) is constant 0 from +0x14, which fits our `= 0.0f`, and then D4. D4 is the `s8` that row 1382:15's
`vcmpe.f32 s8, s10` compares. `fTempDist` (1282) is D13 from +0x2fc, the `s26` that row 1349:56's `vadd.f32` writes.

Three things decide whether a vote counts:

- **Vote by line, not by column, except at an arithmetic operator next to exactly one name.** A compare or branch row
  sits at the condition's start or at its `||`/`&&`, not at the operands. The checker's first run flagged
  `TestVerticalLineBox`'s `MinZ`/`MaxZ` because its two compares are at :7 and :29, the condition's start and the `||`.
- **After `a = b;`, settle the pair by its def rows, not by counting uses.** clang can keep both values in one
  register, and then one DIE's list covers the other's uses. In `CBmx::CBmx` (6bf820), `pFrame` (63) and
  `pParentFrame` (64) are both R6 over [+0x7e,+0xb2) and [+0xd2,+0x108). In the loop, only `pFrame` has a range, so
  the DWARF can't say which name the original walked the parent chain with. That pair is undecidable, and so is
  `IsStoredPolyStillValidVerticalLine`'s `fVertex2B`/`fVertex3B`, whose six permutation cases share registers.
- **Parameters can't be swapped this way.** rol's `parchk.py` checked every function's parameters by ABI slot against
  libGTASA's `formal_parameter` order. 9,129 functions have the same names, 43 differ by name, and none has a name at
  another position.

The kit is in `~/.cache/gtasa-pc/fm/rol/kit/` (`rolchk.py`, `parchk.py`, and `show.py FN NAME...`, which prints a
DIE's ranges with each range's instructions, rows and use/def marks). About 185 groups the checker flagged weren't
reviewed. Most are copy-coalesced pairs, per-case script locals or merged loop indices. They are listed in
`~/.cache/gtasa-pc/fm/rol/out/flagged.txt`, and `rol-result.txt` names the strongest. `CCheat::AddToCheatString`'s
`i`/`j` are swapped against the DIEs, but libGTASA's body there is mobile's, so it was left as a lead.
