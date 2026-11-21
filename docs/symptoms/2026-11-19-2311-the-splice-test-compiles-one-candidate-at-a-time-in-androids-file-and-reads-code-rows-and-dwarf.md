# The splice test: one candidate at a time in Android's file, then code, rows and DWARF

Family: tools

**Symptom:** a form question the columns can't settle, as the function's whitespace is mixed or two spellings give the
same row: ternary against if/else, a wrapping `if` against an early return, one return against several, which helper
was called.

**Try:** put ONE candidate text of the function into Android's own file of the unit, compile it with r15c, and compare
it with libGTASA three ways: the code (funcdiff), the DWARF (`dwcmp --loclists --inlined --scopes`) and the rows
(`lines.py --obj` against the original's). Then the next candidate. vdep built it (#3457, kit `fm/vdep/`: var.py, acc.sh
with `-iquote` of the file's directory, rc.sh, dwa.sh); spl, spl2 and spl3 ran it over 15, 11 and 11 sites (#3461,
#3465, #3480). What decided:

- **Code.** More often than expected: Android's `if (a && b == false) return true; return false;` gives
  `CEventGunShot::TakesPriorityOver`'s 130 bytes exactly and our ternary return other code (tagged #3464, cl needs
  ours); a wrapping `if (x) { ... }` and an early return compile differently, and only the early return is exact in
  `CTrain::FindMaximumSpeedToStopAtStations`, which landed with both locals on the DWARF's one declaration line (1793),
  same cl bytes:

  ```cpp
  float MinDistToStation = 10000.0f, DistToStation;

  *pMaxSpeed = 50.0f;
  if (TrainType != TTYPE_MAIN)
      return false;
  ```
- **Rows.** An if/else's merged store has no row of its own, or sits on line 0; a ternary's store has a row at the `=`
  column apart from the condition's. Seven of #3450's ternary-to-if/else sites were backed that way
  (`CAEPedSpeechAudioEntity::Service` 656:6 holds the load, compare, `movne` and store at one column; the ternary
  splits them at +0:23 and +0:21). Row order decides arm order where code can't (#1691's `if (!fxTexture)` first).
- **Location lists.** `CTheScripts::Save`'s StackPointer has 1 range in libGTASA and in r15c's if/else, 2 with
  Android's ternary.
- **Scopes and locals.** Android's `if (couple) { ... }` gives PlaceCouple 6 scope differences, the early return none;
  an extra DWARF local in our splice contradicts our text even with identical code (#795's redValue, greenValue,
  blueValue in `CClothesBuilder::BlendTextures`).

What it can't see, each giving identical r15c code and DWARF: MAX/MIN operand order (with `-ffinite-math-only` either
order is one `vmax`: 4 sites), a dead local's computation (`Process_DW_PlaneCam3`'s `t`), folded always-true tests,
redundant stores, do-while(0) wrappers, code-less nested blocks and pointer against index spellings of one address
(#2303, #1751, #2672, #1082, #2832). Bracket and spacing questions stay column questions: the splice only re-measures
the column in Android's file (IsEntityBlockingTarget's `(radius * 0.5f)` gives 2193:26 where Android's text and a tight
`(radius*0.5f)` give the original's 25; tagged #3460, as cl needs a bracket).

**Indent the candidates with tabs, and compare absolute columns (lds9 #3723, sel #3732).** libGTASA's source is
tab-indented (a tab is one column), so a candidate spliced with tabs gives the original's columns exactly, not just
its code and line offsets, and the comparison can be rows plus columns. lds9's and sel's kits (`fm/lds9/kit/var.py`,
`fm/sel/kit/var.py`) write each candidate tab-indented into Android's file. FindSector's two overloads (libGTASA's 98 and 134 bytes) came out with
every row and column of libGTASA's, and so did each of sel's eight if/else sites
([11-21-1958](2026-11-21-1958-a-selects-row-and-column-give-the-source-shape-ternary-if-else-braced-or-not-init-then-if-or-switch.md)).
Where a line's own whitespace is mixed
([11-19-2311](2026-11-19-2311-a-column-that-stays-put-whatever-the-blocks-depth-is-the-lines-own-mixed-whitespace.md)),
the columns can't decide and the code, location lists and scopes have to.
