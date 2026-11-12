# An unconfirmed bit getter whose copy tests the bit negated

Family: classes

**Symptom:** unreferenced copies `xor eax, eax; mov al, [ecx+10h]; shr eax, n; not eax; and eax, 1; ret` sit where a
file's inline copies of Android's bit getters belong, while our object emits the positive form of the same getter.
Here: CTaskComplexOpenDriverDoor::AchievedOpenDriverDoor and CTaskComplexOpenPassengerDoor::AchievedOpenPassengerDoor
(68b5f0, 68b600, TaskPolice.cpp's run) and CTaskComplexDragPedFromCar::AchievedDragPedFromCar (61c3b0, TaskAttack.cpp's
run), whose Android bodies are marked "unconfirmed: the code only shows the bit tested".

**Try:** negate the getter's body (`return !m_bQuitAfterOpeningDoor;`) and turn round each call site's test; the callers
compile to the same bytes and the copies match. A matched caller that already tests the getter the other way from
Android (`if (!...AchievedDragPedFromCar())` in TaskAttack.cpp where Android has the positive test) is the hint.
