# A case's break can come out as a whole return

Family: flow

**Symptom:** in `CSetPiece::Update`, cases that end in the same statements seem to end in `return`, with their own copy of the
epilogue, where the shared block at the end of the switch has `pop edi` scheduled up. Case 4 jumps to the end of case 5 for them.

**Try:** write `break`. Each `return` gets its own block and stops the two cases merging (the diff had 364 lines differing, against 198 with
`break`), and `break` at the end of an `if` is still given its copy of the epilogue.
