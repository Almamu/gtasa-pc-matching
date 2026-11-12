# A big callee is turned down before scoring, whatever its exception handling

Family: calls

**Symptom:** the logging compiler gives a callee `go=0 ... early=-1 weighted=-1` and a large `cost78`, as
`CPopulation::PlaceCouple` gets in `AddToPopulation` (`cost78=1190`, #245), and it looks like the EH or the `CVector`
by value is to blame, as
[2026-11-10-2000](2026-11-10-2000-an-inlined-function-with-eh-is-turned-down-before-scoring.md) guessed.

**What it is:** the size. In a test file at `/O2 /GX`, a function made of plain calls with no EH and nothing by value
gets `cost78=799 early=-1` and stays a call, where one of half its size gets `cost78=393 early=390`. So somewhere
between those two costs a callee isn't scored at all. A callee taking a `CVector` by value is scored as usual
(`cost78=24 early=21`, inlined). A callee with a `new` of a class with a constructor gets no `C2LOG:` line at all when
the caller has no EH of its own, `inline` keyword or not. Once the caller has EH (a local with a destructor), the same
callee is scored (`early=87`) and only loses on the score. So when the original has a function this big inlined, the
inliner didn't choose to do it: it's `__forceinline`, a call cycle (where cost78 is 0,
[2026-11-12-0146](2026-11-12-0146-definition-order-only-counts-inside-a-call-cycle.md)), or the body written out in
the caller.
