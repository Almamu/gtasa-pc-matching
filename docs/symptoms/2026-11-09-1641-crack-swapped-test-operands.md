# The crack swapped a register test's operands, and --equivalent refuses it

Family: tools

**Symptom:** a function the crack moved (`config/rewritten.csv`) differs only in bytes the crack is known to rewrite and
in one `test eax, edi` (`85 f8`) where cl gives `test edi, eax` (`85 c7`), the operands the other way round.
`try-func.py --equivalent` stops on it ("test edi, eax against the original's test eax, edi"), as it compares operands
in order. Seen in `CGangWars::TellGangMembersTo` (`444530`, #42), on the `bInVehicle` test after `mov edi, 100h`. Every
other `mov reg, imm` / `test reg, reg` pair in the game's listings has cl's order (the mask register first), and the
same function has the crack's swapped base and index (`[esi + eax]` for `[eax + esi]`), so it's most likely the crack's
assembler again.

**Try:** nothing in the source changes it (`!= 0`, `== true`, a separate `m_pMyVehicle` test), and nothing needs to:
since 2026-11-11 `--equivalent` takes a `test` of two registers either way round where SecuROM rewrote the bytes
(docs/decompiling.md, "Where the rewritten forms come from", has the evidence), and `dual.py` says `TellGangMembersTo`
is dual with it.
