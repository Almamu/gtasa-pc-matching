# Four cases that come out as compares and a setne

Family: flow

**Symptom:** the original sets a byte from a loop index with `test edi, edi; jne` / `mov byte [ebp], 0Dh` / `cmp edi, 1;
jne` / `mov byte [ebp], 0Fh` / `cmp edi, 2; setne cl; lea ecx, [ecx + ecx + 0Eh]; mov [ebp], cl`, where yours (a
`switch` with a `default`) has `sub eax, 0; je; dec eax; je; dec eax; je` and four stores. Seen in
`CAutomobile::ProcessEntityCollision` (`6ace70`, #273), Android's switch over the wheel for `SetPieceTypeA`.

**Try:** an `if`/`else if` chain with the default as the last `else`. cl folds the last two arms into the `setne`/`lea`.
That and four other changes took the function from 633 bytes off to matching.
