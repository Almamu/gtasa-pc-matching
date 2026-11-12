# try-func passes a relocated getter against a slot that loads a plain immediate

Family: tools

**Symptom:** a copy sweep that masks relocations offers `CShopping::GetShopLoaded` (`mov eax, offset ms_shopLoaded; ret`,
`b8` + a relocated dword) for a dozen slots, and `try-func.py` says `matches` at seven of them, though only `463710`
loads `_ZN9CShopping13ms_shopLoadedE`: the others are `mov eax, 0100h; ret` (`404320`), `mov eax, 0FFh; ret` (`410300`),
`mov eax, 010h; ret` (`4893f0`, `5f1360`), `mov eax, 07FFFFFFFh; ret` (`48e8d0`) and `mov eax, 019Ch; ret` (`54f690`).
Where the original has no relocation at those bytes, nothing checks what ours points at. The same goes for
`GetColModelPool`/`GetEnterState` (`a1` + dword) against slots reading other globals: some "match", some differ.

**Try:** before accepting a copy whose only reference is the global it returns, read the slot's `asm/text` listing and
check it names the same label (`dump.py` in `/home/owner/.cache/gtasa-pc/helpers/nunt9/` prints one line per slot). Of
the global-load copies the fixed sweep found, `463710` (script.cpp), `40f000` (ColModel.cpp) and `45b100` (replay.cpp)
are the real ones, all in units open PRs touch.
