# An inlined call's call_line places an assignment, and locals on one declaration line are one declaration

Family: locals

**Symptom:** a local was declared and assigned later (see
[the declared-then-assigned rule](2026-11-20-0709-a-dwarf-local-whose-declaration-line-has-no-row-and-no-inlined-call-was-declared-then-assigned-later.md)),
and you need to know which line the assignment was on, or whether several locals were declared together.

**Try:** take the line from the `DW_AT_call_line` of the initialiser's inlined call (`DW_TAG_inlined_subroutine`
under the function). The rows on that line are usually empty, so their columns rarely confirm it, but where rows exist
they sit exactly at the right-hand side of `\t*name = `, the tabs counting one each (dcl, #3560): gamelogic.cpp's
`CGameLogic::PassTime` at columns 12, 10 and 9 for `Minutes = `, `Hours = `, `Days = `, and
`CVehicle::FireFixedMachineGuns` at 12 for `\t\tLength = ` (its 39s are the `.x`/`.y` of `GetMatrix().GetForward().x`, not
where `name = ` ends). Several DWARF locals with the same `decl_line` and no row on it were
one declaration with several declarators. FireFixedMachineGuns has `ForwardX`, `ForwardY` and `Length` all on 3897:

```cpp
float ForwardX, ForwardY, Length;

ForwardX = GetMatrix().GetForward().x;
ForwardY = GetMatrix().GetForward().y;
Length = MAX(0.1f, CMaths::Sqrt(ForwardX * ForwardX + ForwardY * ForwardY));
```

PassTime, CalcTargetPositions, FireFixedMachineGuns and GetCurrentCJMood took the DWARF's declaration lines and the
rows' assignment order that way, with the same bytes. Where the inlined record sits in another statement's line, or
there's no inlined record at all (PedGroup's `pIntelligence` x6, CBirds::Update's `Rotation`, FixHeading's `vPed`),
the evidence is ambiguous and dcl left the text alone.
