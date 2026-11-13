# A slot one byte past a moved function starts with that function's last byte

Family: tools

**Symptom:** a still-asm slot at an odd address (`sub_49CAAF`, 49caaf, 97 bytes, stuntjump.cpp) right after a function
SecuROM moved (`CStuntJumpManager::Init`, 49ca50, dual, 95 bytes in `functions.csv`). Its first instruction, `push ecx`,
is never popped (the body ends `pop esi / ret 4`), and the file's object emits a function that is the rest of it byte for
byte: `try-func.py src/Game/Control/stuntjump.cpp 49caaf --symbol '??_G?$CPool@VCStuntJump@@V1@@@QAEPAXI@Z'` differs only
in being one byte ahead (`0x56 bytes against the original's 0x61`).

**Seen:** the `push ecx` is the junk the base left after the reassembled `Init`, and the function is the pool's deleting
destructor at 49cab0. Nothing in `src/` can match the slot as `functions.csv` has it; it needs the boundary moved
(`49cab0`, 96 bytes, with `49caaf` going to `Init`'s slot), which is a `functions.csv` change. For a slot at an address
that isn't 16-byte aligned next to a function in `config/rewritten.csv`, compare from the next aligned byte first.
