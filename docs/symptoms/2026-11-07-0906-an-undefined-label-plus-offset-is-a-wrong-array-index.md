# undefined reference to `unk_969112 + 23` is a wrong array index

Family: tools

**Symptom:** `try-func.py` says `matches`, and `build.py` ends in `link failed` with `undefined reference to 'unk_969112 + 23'`,
from `?m_aCheatsActive@CCheat@@2PAEA,unk_969112 + 23` in `config/aliases/`. `CAutomobile::Render` had Android's `IsCheatActive(0x22)`.

The compare only checks the sum of a constant index, so `m_aCheatsActive[0x22]` passes with the array's base taken as 0x22 bytes
below the original's address. That base falls in another label, so the alias comes out as `label + offset`, which the linker
script can't take. The array starts at `969130`, and the byte read is `96914b`: this build's index is 27, as its `eCheat` is shorter
than Android's.

**Try:** when an alias holds a `+`, take the address in the asm, subtract the base from the entries for that symbol in other
`config/aliases/` files, and use that index.
