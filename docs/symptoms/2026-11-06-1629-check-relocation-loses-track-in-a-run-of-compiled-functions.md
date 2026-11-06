# check-relocation loses track in a run of compiled functions

Family: tools

**Symptom:** `check-relocation.py` reports hundreds of bytes that `became cc` inside code that matches, starting at a
function boundary and ending at the next function that still has its asm: 590 bytes from `RxClusterSetData` (`8053a0`) to
`RxPipelineNodeForAllConnectedOutputs` (`8055f0`) in #371, where 20 functions in a row are compiled. The moved executable
has the right code at the right place (`8053a0` is at `80c750` there, with only its pointers changed), and `cc` is the
padding `00000000_pad00463` that went in just before it.

**Try:** nothing in the code. The check maps addresses by the bare symbol lines of the two link maps, and a compiled
function has none: its name is a script assignment (`_RxClusterSetData = (__placed_f8053a0 + 0x0)`) and its section line
has no symbol. Every address after the last asm file before the run takes that file's shift, so once a padding falls
between two of the run's functions, the rest are compared against the padding. Read the moved map to confirm the code
moved whole, and say so in the PR.
