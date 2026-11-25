# PrintMap's GetModelInfo probe moves no number: it breaks the x87 stack's carry of the section test's values into the CRect

Family: floats

**Symptom:** a statement with no effect (`CModelInfo::GetModelInfo(i);` in CMenuManager::PrintMap, 575130,
Frontend.cpp:1663-1668, #2970) is tagged as a numbering probe, "for the test's and the CRect's last `$T`s", and the
hunt for a stand-in is a hunt for the same count.

**Try:** check that it is a count before pricing one. c2b (2026-11-25, no PR, pool hooks on the logging C2) found that
with and without the probe the early count (1024), the locals (336), every pool and every commute `tv` are identical.
The probe adds one global and changes the scheduler region round the CRect (region 53): with it, the StretchX products
are `fmul DWORD PTR tv1546`/`tv1553`; without it, the value kept on the x87 stack from the section test is reused
(`fld tv; fmul st(0), st(1)` ... `fstp st(0)`), 4 more nodes and 3 bytes longer. The x87 colour and stack lines are
the same both ways, so what the probe does is put an inlined call between the section test and the CRect expression,
which ends the stack carry of the test's StretchX values. The tag comment's `$T` reason is out of date (src/ is left
to whoever next edits the function).

The lead is a readable statement or call between the section test and the CRect that ends the carry; pad2's named
CRect and `bOnScreen` didn't. In general a probe can change code without moving any number, so compare the pools and
`tv`s with and without it (c2b's `an.py`, `~/.cache/gtasa-pc/fm/c2b/kit/`) before sweeping counts.
