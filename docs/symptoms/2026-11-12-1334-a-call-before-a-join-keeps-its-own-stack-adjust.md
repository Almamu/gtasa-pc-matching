# A call just before a join keeps its own stack adjust

Family: flow

**Symptom:** two consecutive cdecl calls each clean the stack (`call A; add esp, 4; push x; call B; add esp, 4`) where
cl would merge them into one `add esp, 8`, and the first call is shared by two arms (both paths jump to it). Older
sources reached that with a `goto` into the second arm.

**Try:** write the first call at the end of EACH arm and the second after the arms join: cl tail-merges the two copies of
the first call, and the join between them and the second call keeps the adjusts apart. In `CAETrackLoader::Initialise`
(4e0c50) each arm that finds the file sets `bFound = true` after its `CFileMgr::CloseFile`, then
`if (bFound) { delete[] fileName; m_bInitialised = true; return true; } delete[] fileName; return false;` matched; the
close written once after an if/else, or `delete[]` hoisted above the `if (bFound)`, didn't (#629).
