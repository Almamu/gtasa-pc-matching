# A loop that skips comment lines has two calls to LoadLine

Family: loops

**Symptom:** the original reads a line, tests it, and has a second `call CFileLoader::LoadLine` at the bottom of the
skipping loop (`CPopCycle::Initialise`, 5bc090), where Android's `while ((pLine = LoadLine(fid)) && (pLine[0] == '/' ||
pLine[0] == '\0'));` compiles to one call site and a different frame.

**Try:** `for (pLine = LoadLine(fid); pLine && (pLine[0] == '/' || pLine[0] == '\0'); pLine = LoadLine(fid));`.
`CTimeCycle::Initialise` (5bbac0) has the same shape.
