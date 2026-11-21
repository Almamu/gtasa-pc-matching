# A uniform "+1 characters before the code" in a case body is the original's deeper case indent

Family: tools

**Symptom:** `line-diff.py` reports `shift` hunks on the statements of a `case` body, `(offset +N, the depth's +M: +1
characters before the code)`, and it reads like a base pointer one character longer than ours (`pHeli` for `pVeh`,
[11-20-2353](2026-11-20-2353-a-member-loads-column-shows-which-pointer-it-was-read-through.md)).

**Try:** check a statement in the same case that reads through no pointer first (ptr, #3650). The original indents a
case body one tab deeper than our text, a column in the rows, so every line of the body is +1 whatever it reads through,
and a statement with no pointer has the same +1. In CCarCtrl::GetAIHeliToAttackPlayer (42f3c0) the +1 on the case
bodies' `pVeh->AutoPilot.Mission = ...` stores was that, and they stay `pVeh`; only the FlightDirection lines and the
TargetCoors store, ahead of the switch, went to `pHeli`. In GetAIPlaneToDoDogFight (429890) the switch and the
FlightDirection lines went through `pPlane`, and the case bodies' TargetCoors stores stayed `pVeh`:

```cpp
    switch (pPlane->AutoPilot.Diversion)
    {
    case 1:
        pPlane->m_FlightDirection = CGeneral::GetATanOfXY(pVeh->AutoPilot.TargetCoors.x - pPlane->GetPosition().x,
                                                          pVeh->AutoPilot.TargetCoors.y - pPlane->GetPosition().y);
        pPlane->m_LowestFlightHeight = pVeh->AutoPilot.TargetCoors.z;
```

A read through a longer pointer at the start of a statement also gives +1 from its first column, so one line can't
tell the two apart: when a pointer-free statement of the same case has the +1 too, take +1 as the case's indent and
read only what's beyond it, growing along the line, as the pointer.
