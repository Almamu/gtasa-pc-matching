# A sign-bit test held in a register

Family: data

**Symptom:** the original has `mov esi, 0x80000000`, `cmp eax, esi`, then `push edi; mov edi, [eax + 4]; test esi, edi;
pop edi; je`, while Android's `code->errorCode < 0` gives `test esi, esi; jge`. Seen in `RwErrorSet` (#377), where the
constant is also `E_RW_NOERROR`.

**Try:** test the bit itself, `if (code->errorCode & 0x80000000)`: cl keeps the constant in `esi` for both the compare with
`E_RW_NOERROR` and the test, and saves `edi` just around the test.
