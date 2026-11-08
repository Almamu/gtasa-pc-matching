# A constructor defined later in the file still inlines

Family: calls

**Symptom:** an inline function's copy in the binary calls a constructor (`call _ZN20CTaskComplexSequenceC2Ev` in
`CTaskComplexSequence::Clone`, `5f6710`), and the file that defines the constructor compiles it with the constructor
inlined (`0xc9` bytes against `0xa0`, the `rep stosd` of its array in place of the call). The copy sits among another file's
used inlines (`5f6710`, before `CTaskSimpleWaitForMatchingLeaderAreaCodes`'s at `5f67b0`), far from the constructor at
`632bd0`.

**Try:** nothing in the defining file: `cl` inlined the constructor with `Clone` inline in the header and also with `Clone`
defined out of line above the constructor's definition. The copy was emitted by a file that only declares the constructor,
so leave it in asm for that file's chunk.
