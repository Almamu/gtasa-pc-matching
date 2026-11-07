# File parsers compare characters unsigned

Family: locals

**Symptom:** a character test like `c < ' '` or `c >= 'a' && c <= 'z'` comes out as `jl`/`jg` (or `movsx` before a
switch) where the original has `jb`/`ja`/`jbe` (or `movzx`). Seen in `CFileLoader::LoadLine` (both overloads, 536f80 and
536fe0) and `CPopulation::FindPedRaceFromName` (5b6d40). Android's source can't tell: it was compiled for ARM, where
`char` is unsigned.

**Try:** compare through `(uint8)` or declare the local `uint8`, and mark it `// FAKEMATCH (#900)`. In
`LoadLine(int32)`, casting only the first test turned the second loop (`*p <= ' '`), which had come out unsigned, into
a signed one: both tests need the cast.
