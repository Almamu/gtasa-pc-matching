# A draft later in the file can be what an earlier function needs to match

Family: tools

**Symptom:** a draft compares clean with `--flags /DNONMATCHING` (or `--draft`) and differs in the matching build, and
none of the headers' `#ifdef NONMATCHING` blocks is what does it. `CEventHandler::ComputeEventResponseTask(const CPed &,
const CEvent &)` (4c4220, #88) differed by 45 bytes without the flag: the inlined destructor of its local
`CEventHandler` kept a `mov [esp + 14h], ebx` (a NULL store) the original doesn't have.

**Seen:** switching on each header's `#ifdef NONMATCHING` blocks one at a time, and all of them together, left it
differing; the ten up to twelve `struct Dn;` or `void Dn();` declarations ahead of the file didn't change it either.
The one other `#ifdef NONMATCHING` in EventHandler.cpp is the draft `ComputeVehiclePotentialCollisionResponse`
(4c0bd0), 3,600 lines further on, and with that block compiled in the matching build, 4c4220 matched, and the full
build still matched. So cl's code for one function can depend on a function defined after it in the file.

**Try:** when a draft matches under `/DNONMATCHING` but not without it, and no header block does it, compile the
file's other drafts in (take their `#ifdef` away, keeping their comment) and compare again. A draft left compiled
that way isn't linked, so it costs nothing but a comment saying why it's out of the `#ifdef`.
