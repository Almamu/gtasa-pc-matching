# A draft left outside NONMATCHING keeps its inline callees emitted

Family: tools

**Symptom:** with `CSetPiece::Update` under `#ifdef NONMATCHING`, `--accept` says twelve functions aren't in the file:
`CSetPiece`'s `GetGenerationCoors1` and the like, and `CTaskComplexBeCop` with its vtable. They're inline, and only a function that
uses them makes the compiler emit them.

**Try:** leave the draft out of the `#ifdef`, as what's compiled in a file isn't linked unless it's accepted, and `--draft` records it
all the same. The inlines then compare and go in as matching, and `build.py` still ends in `matches`. Say why in a comment on the draft.
