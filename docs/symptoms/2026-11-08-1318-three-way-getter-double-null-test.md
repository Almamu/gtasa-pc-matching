# A getter's `else if (b) return b; return NULL;` shows as a second null test where it's inlined

Family: flow

**Symptom:** where an inlined `a ? a : b` getter feeds a null test, the original tests `b` twice on the second path:
`mov eax, [x+4]; test eax, eax; je out; mov ecx, eax; test ecx, ecx; je out`, where ours has one test. Seen in
`CEventHandler::ComputeSeenPanickedPedResponse` (`4c35f0`, #88) through `CPedIntelligence::GetCurrentEvent`, which is
`CEventHandlerHistory::GetCurrentEvent` inlined.

**Try:** write the getter as `if (a) return a; else if (b) return b; return NULL;`. It matched, and the getter's own
out-of-line copy (`4b8ca0`) compiles to the same bytes either way, as do `HandleEvents`' inlined uses of it.
