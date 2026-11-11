# A reload order that only the drafts' header declarations give

Family: locals

**Symptom:** two reloads after a loop come out in the other order, and nothing in the function moves them:
`CPedGroupDefaultTaskAllocatorChat::AllocateDefaultTasks` (5f8180, #56) reloads `pPedGroup` into ebx before `iNoOfPeds`
into edi after the turns' loop, where the original reloads `iNoOfPeds` first. Everything else is the original's.

**Seen:** with the counters (`pedSlots`, `iNoOfPeds`, `i`) declared ahead of `membership` and `pGroupIntelligence`, the
function compares clean under `--flags /DNONMATCHING` (and `--draft`), and differs in the matching build. Switching on
the `#ifdef NONMATCHING` blocks of headers one at a time didn't match; all fourteen headers that have them did, and
leaving any one of AnimManager.h, autopilot.h, pathfind.h, Camera.h, PedIntelligence.h or Vehicle.h out stopped it (the
other eight weren't needed). Those blocks add enumerators, a member, inline and out-of-line members and a `friend`. Pads
of 1 to 56 `struct PadDnN;` ahead of the function, 1 to 48 of them at the top of the file, or 1 to 20 `extern int`s
there, changed nothing. With Android's declaration order it differs both ways.

**Try:** not found yet; it stays a draft. A reload order can depend on what the headers declare, but plain forward
declarations aren't what counts, so the #693 kind of pad doesn't reach it.
