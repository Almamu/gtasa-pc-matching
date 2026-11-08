# A trivial accessor called out of line in a big function

Family: calls

**Symptom:** the original calls `CPedIntelligence::GetNearbyPeds` (`lea eax, [ecx + 130h]; ret`, its copy at 4893e0 in
`script5.cpp`'s range) once before a loop and keeps the result at `[esp + N]`, in
`CTaskComplexProstituteSolicit::ControlSubTask` (6669d0, #259, 0x920 bytes). Ours inlines it (`C2LOG: ... GetNearbyPeds go=1
cost78=7 early=-6`), walks the array in `ebp`, and has a frame 4 bytes smaller. The same function calls `operator*`,
`MagnitudeSqr`, `operator-`, `CMaths::Min`/`Max` and `GetRandomNumberInRange` out of line in both, which the log agrees with.

**Try:** unresolved: a nested inline, as Android's header has it (`m_pedScanner.GetEntitiesInRange()`), scored the same and
changed nothing. Left a draft. **Unconfirmed** what made `cl` refuse it; the one other caller of the copy is 672700.
