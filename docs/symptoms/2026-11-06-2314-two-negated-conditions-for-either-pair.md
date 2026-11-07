# One call in each of two tests, each jumping away on failure

Family: flow

**Symptom:** the original has `test bl; je next; call ==; test al, al; je out; next: test bl; jne good; call !=; test al, al;
je out; good:`, and `(b && a == c) || (!b && a != c)` gives `jne good` after the first call.

**Try:** write the same condition the other way, as `(!b || a == c) && (b || a != c)`. It matched in the three blocks of
`CTrafficLights::ShouldCarStopForLight`. A local `pLink` set before a later test, rather than inside it, then put the car in
`esi` and the link in `edi`, as the original has them: moving the third block's `FindLinkPointer` above the status test fixed
registers all through the function.
