# A found flag keeps a search loop's test at its head

Family: loops

**Symptom:** the original's search loop sets up its constants (`mov ebp, 320h` ...) before the head, tests its exit at
the head on every pass (`call RwEngineGetNumVideoModes; cmp ecx, eax; jge`), and ends in a plain `jmp` back to it, where
every `while (true)`, `for (;;)`, `do ... while (true)` or `goto` loop with the test inside and a `break` or `goto` for
the hits comes out rotated: one copy of the test on the way in and a second one at the bottom, 11 bytes longer. Seen in
`psSelectDevice` (`746190`).

**Try:** a flag for the hits, `RwBool bFound = FALSE; while (!bFound) { if (...) { ...; return FALSE; } ...; if (a)
bFound = TRUE; else if (b) bFound = TRUE; else GcurSelVM++; }`. cl threads the flag's test away, so no flag shows in the
bytes, and the loop keeps its test at the head. It matched.
