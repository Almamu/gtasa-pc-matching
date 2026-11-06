# One call of an inline stays out of line in a deeper branch

Family: calls

**Symptom:** a call inlines everywhere in a function but one, where the original has a real `call`, and the logging compiler
says it inlines. `weighted` goes up with how deep the call is in `if`s: 43 at the top level, 49 in the first arm of an `if`,
61 in a second level. A third level is 86, past `inlT=74`. It doesn't depend on the caller's size: 120 more calls before it left
it at 61.

**Try:** add the missing level of `if`, as its condition can vanish later and leave the same bytes. In
`Interior_c::FurnishBedroom`, `else if (m_box->m_status >= 0)`, always true of a `uint8`, sent `GetRandomNumberInRange(50, 100)` to
`random`, with nothing else changing. `FurnishLounge` has the same chain with a plain `else`, inlined.
