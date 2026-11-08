# PC's CTaskComplexDie differs from Android's

Family: game

**Symptom:** `CTaskComplexDie::SayDeathSample` (`630100`) jumps to the drowning case's `Say(341)` block first, then
the car cases' `Say(342)`, where Android lists the car cases first; `CreateFirstSubTask` (`6302d0`) tests
`VEHICLE_TYPE_PLANE` (4) before `VEHICLE_TYPE_HELI` (3), as `CTaskComplexDieInCar` does. And the label at `6305e0`,
`_ZN15CTaskComplexDie13MakeAbortableEP4CPediPK6CEvent`, is a bare `mov al, 1; ret 0Ch` that only `CTaskSimpleDead`'s
vtable names: `CTaskComplexDie::MakeAbortable` is `6300d0`'s `CTaskComplexDie__m18`.

**Try:** the drowning case first in the switch (cl lays the cases out in source order), the plane test first, and the
label renamed to `_ZN15CTaskSimpleDead13MakeAbortableEP4CPediPK6CEvent`, Android's inline `{ return true; }`.
