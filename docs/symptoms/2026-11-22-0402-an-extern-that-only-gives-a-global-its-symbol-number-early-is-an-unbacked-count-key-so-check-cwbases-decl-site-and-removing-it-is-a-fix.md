# An extern that only gives a global its symbol number early is an unbacked count key, so check cwbase's decl site, and removing it is a fix

Family: tools

**Symptom:** moving definitions to the places Android and the DWARF give them breaks a count-fragile function, and the
key it follows is a global of the same file whose definition is far below. #3622 (FAKEMATCH): Camera.cpp's
`gTargetCoordsForLookingBehind`, `TheCamera` and `gIdleCam` at Android's places (its 134/225/316, the DWARF's
169/294/470) put `CCam::Process_DW_HeliChaseCam` (51a740) out of its window. It needed -11 or -13..-16 symbols to
come back. 51a740's keys are gHCM and gHandShaker.

**Try:** read the key's site in crU's cwbase output (keys.json, or the log's `at [file, line] (decl)`) before paying
for a move across it. pay12 (#3786) found gHCM's number came from `extern CHeliCamSettings gHCM[1];` (Camera.cpp:1427,
added in #1278 and right after the class since #2997), not from the definition (now Camera.cpp:7513, the DWARF's
17637). The moved definitions passed over that extern, so it took its number after them. Android declares no extern gHCM, and nothing reads gHCM above its
definition, so the extern only gave the key its number early. A declaration with no backing is a count lever like a
pad, and removing it is a fix, not a payment. With it gone, gHCM takes its number at its definition, below the moved
definitions, and #3622's move cost no key. Camera's joint room went from -9..+3 to -6..+6, and the tag was closed.
pay12 dropped the Android-absent `extern CIdleCam gIdleCam;` too (0, same bytes), since the definition now comes ahead
of every use. The externs #3774's emission order left ahead of Camera.cpp's data blocks aren't keys and are needed,
because functions defined above their data read them. So check each one with cwbase, and don't remove them all.
[11-20-1814](2026-11-20-1814-an-extern-then-a-later-definition-orders-bss-by-the-definition-and-a-constructed-one-costs-numbers.md)'s
keep-the-extern advice holds where a use above the definition needs the extern. Where only the count did, it was a
lever.
