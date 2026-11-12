# Implicit constructors are emitted late, explicit inline ones in the file's run of copies

Family: classes

**Symptom:** a file's run of inline copies has constructor/destructor pairs (a constructor, then a bare `ret`) for classes
our object either doesn't emit there or emits far down, next to the out-of-line function that first needs them. In front
of PedIntelligence.cpp (`5fea80`-`5fec70`, filed under PedIK.cpp) each scanner class has its constructor (`mov eax, ecx`
for an empty one, `CTaskTimer`'s zeroing for one with a timer), a `ret` and then a `mov eax, ecx` / `lea eax, [ecx + 4]`,
in the order Android's PedIntelligence.h declares the classes; our header had no constructors or destructors for them, so
cl generated them at `CEventScanner`'s constructor (section 935 of 1100) and never emitted the destructors.

**Try:** declare them as Android does, `CVehiclePotentialCollisionScanner() {}` and `~CVehiclePotentialCollisionScanner() {}`:
cl then writes both into the run at the class's place (user-declared inline members follow the header's definition order,
compiler-generated ones the point of first use). The `mov eax, ecx` after each was Android's declared-only `GetTimer()`
(`return &m_timer;`), emitted once `CPedIntelligence::SortAndStaggerAllPedsEventScannerTimers` reached the timers through
it instead of `&...m_timer`; its code is unchanged. Moving the classes into Android's order made the object's run the
original's, which is what names the byte-identical copies. 22 copies matched this way (#240).
