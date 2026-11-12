# Copies with the same bytes, placed by elimination and their neighbours

Family: tools

**Symptom:** a file's run of copies has several untried slots with identical bytes (`mov eax, [ecx+10h] / ret`,
`mov eax, [ecx+0Ch] / ret`), and the object emits as many unaccepted functions with those bytes, but in another order
than the original's, so neither the windowed alignment (symptom 0644) nor the windowless comparison (0750) names them.
Events.cpp's `4abcf0`, `4abd60`, `4abd70`, `4abe40`, `4abf10`, `4abfa0`, `4abfb0` and EventHandler.cpp's `4b8560`,
`4b8570`, `4b8b00`-`4b8b40` were like this.

**Try:** first drop every candidate whose earliest defining object (median matched address) is another file: the linker
kept that file's copy, so this slot can't be it (`CTaskComplexKillPedOnFoot::GetTargetPed` is Events.cpp's, which left
EventHandler.cpp's `4b8b00` one candidate). Then pin each slot whose original neighbour is a function already placed: a
candidate that sits right after that neighbour in the object takes the slot (`GetDamageApplied` at `4abce0` then
`GetBaseEvent` at `4abcf0`; `GetCurrentCommand` at `4abe30` then KillPedOnFoot's `GetTargetPed`; `CTaskSimpleGoTo::GetTarget`
at `4abd50` then the two avoid tasks' getters; `CTaskComplexHitPedWithCar::GetVehicle` right before WalkRoundCar's at
`4abf20`). A run of slots whose offsets form a pattern (`[+8] [+0Ch] [+14h] [+8]` at `4b8b10`-`4b8b40`) matches the
object's run of the same pattern. What is left is decided by count: as many slots as candidates. Byte-equal names with no
relocations all pass try-func, so this is only as good as the order evidence; leave a slot when it has none (`4abd00`,
`4abcc0`, `4b85f0`). Before naming a slot with a function the file doesn't call in Android, check where that function's
copy could be instead: every `lea eax, [ecx+20h] / ret` up to 0x600000 is accounted for, and EventHandler.cpp (which
calls `CEventSoundQuiet::GetTargetPosAtHeardTime`) has none in its own range, so its copy is Events.cpp's `4abd10`.
