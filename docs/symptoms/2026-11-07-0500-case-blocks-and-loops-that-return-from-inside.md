# Case blocks follow the source, and a search that returns from inside its loop

Family: flow

**Symptom:** a switch's case blocks come out in another order than the original's (the jump table's targets differ), and a
search loop with its work after it comes out with an extra `cmp esi, 8; jl` and one shared epilogue where the original
returns from several places. Seen in `CRopes::RegisterRope` (`556b40`), `CRope::CreateHookObjectForRope` (`556070`) and
`CRope::Update`'s pickup switch.

**Try:** the cases in the order of the original's blocks (cases sharing a body grouped, the shared block placed where the
group is), and the work inside the loop: `for (C = 0; C < 8; C++) if (aRopes[C].RopeType == ROPETYPE_NONE) { ...; return
true; } return false;`. Four `RopeType == ...` tests of consecutive values compile to four compares; the original's
`cmp al, 4; jb` / `cmp al, 7; ja` is `RopeType >= ROPETYPE_CRANEDOCKS && RopeType <= ROPETYPE_CRANELASVEGAS`. `RegisterRope`
matched with all three. In `CreateRopeForSwatPed`, `(UInt8)(RopeNum + 1)` gives byte arithmetic where the original has
`inc ecx; and ecx, 0xff`, which is `(RopeNum + 1) % 256`.
