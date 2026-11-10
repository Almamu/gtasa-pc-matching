# Accept what a vtable points at before what refers to the vtable

Family: tools

**Symptom:** an inline event's constructor matches byte for byte and still fails with `85a19c:
?GetEventType@CEventLeaderEnteredCarAsDriver@@UBEHXZ went to CEventLeaderEnteredCarAsDriver__getId`, as in
[vtable-entries-need-the-virtuals-name](2026-11-07-0849-vtable-entries-need-the-virtuals-name.md).

**Try:** accept the vtable's entries first, then the functions that refer to the vtable. A function's own label isn't checked
against its name, and once it's recorded the name check takes the recorded name, whatever the label says. In order:
`GetEventType`, `GetLifeTime`, `AffectsPed`, `CanBeInterruptedBySameEvent`, `GetEventPriority`, `CloneEditable`, `??_G`, the
destructor and the constructor of `CEventLeaderEnteredCarAsDriver` (48e1c0 to 48e340) and `CEventLeaderExitedCarAsDriver`
(4b8300 to 4b84d0) all matched this way from `TaskCar.cpp`, with no label renamed. The same goes for a call:
`CPad::MeleeAttackJustDown` failed only on `?ButtonTriangleJustDown@CPad@@QAE_NXZ went to CPad__TriangleJustDown` until
53ef40 was accepted under that name.
