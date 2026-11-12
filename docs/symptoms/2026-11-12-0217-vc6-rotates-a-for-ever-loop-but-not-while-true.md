# VC6 rotates `for (;;)` but not `while (TRUE)`

Family: loops

**Symptom:** a RenderWare loop that only ends through a `break` in its middle is laid out with its test at the bottom
under VC6 (the code after the `break` first, then the code before it, falling back up with a `jp`/`jne`), where the
original has the code before the `break` at the top, the `break` as a forward jump out of the loop, and a `jmp` back to
the top at the end. The rest of the function's registers can differ with it. `RtAnimAnimationMakeDelta` (7cdb00,
rtanim.c) was 0x105 bytes against 0xf0 with Android's `for (;;) { cb(...); if (time == duration) break; search...; }`.

**Try:** `while (TRUE)` (or `do { ... } while (TRUE)`) for the same loop. `RtAnimAnimationMakeDelta` matched with only
that changed. Rewriting it with the test in the loop condition, or as an if/else with the `break` in the else, didn't
help. `PipelineCalcNumUniqueClusters` (p2define.c) matches with `for (;;)`, so it isn't every such loop; try both.
