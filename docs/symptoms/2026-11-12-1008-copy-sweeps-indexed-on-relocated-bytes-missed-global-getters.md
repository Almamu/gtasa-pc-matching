# Copy sweeps that indexed on a slot's first bytes missed every getter of a global

Family: tools

**Symptom:** an untried copy whose bytes are `mov eax, [global]; ret` or `mov al, byte ptr [global]; ret` (a static getter
such as `CTimer::GetCurrentTimeInPauseMode` at `4e7f40` or `CClock::GetGameClockMonths`/`GetGameClockDays` at `4e7ee0`/`4e7ef0`)
that no byte sweep names, although the emitting object already has that function with the same bytes once the relocated
field is masked. The round 5-6 sweeps (`sweep6.py`, `sweep7.py`) looked candidates up by the slot's first three or four bytes,
but take the object's bytes with the relocated field zeroed: when a relocation starts at byte 1 or 2 (`a1 xx xx xx xx`,
`a0 xx xx xx xx`), the keys never meet.

**Try:** index by the first byte only (the opcode, which a relocation can't cover); that found 10 more slots in one pass. And
don't drop a candidate only because an object other than the slot's neighbours defines it first: `CPad::DisableControlsGarages`
and `EnableControlsGarages` (`446f70`, `446f80`) are garages.cpp's and only garages.cpp emits them, but the slots' neighbours
are a copy filed under Entity.cpp and gangwars.cpp's last function. Taking the run's owner as the file of the next matched
function its object emits as its own (COMDAT selection `NODUPLICATES`, symptom 2026-11-11-0755) instead lists them.
Helpers: `/home/owner/.cache/gtasa-pc/helpers/nunt8/` (`sweep7.py` fixed, `owner.py`).
