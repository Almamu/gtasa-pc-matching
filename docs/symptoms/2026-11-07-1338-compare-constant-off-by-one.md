# A compare's constant is one off

Family: flow

**Symptom:** the original compares against a constant one higher than Android's and branches the other way: `cmp eax, 0E1h`
/ `jb` where Android's `GetEngineStatus() > 224` compiles to `cmp eax, 0E0h` / `jbe`, in
`CTaskSimpleCarCloseDoorFromOutside::StartAnim` (`64b080`), on a `uint32`.

**Try:** the other side of the same test, `GetEngineStatus() >= 225`. cl keeps the constant as written and only picks the
jump, so the constant in the asm says which form the source had.
