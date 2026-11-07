# A low-bits test is `&`, not a signed remainder

Family: data

**Symptom:** the original tests an `int` counter with `test bl, 3Fh` / `jne`, and the same function divides it by 64 as a
signed value (`cdq / and edx, 3Fh / add eax, edx / sar eax, 6`). Android's `totalSize % 64 == 0` compiles to
`and eax, 8000003Fh / jns / dec / or eax, -40h / inc eax / jne`: `cl` doesn't see that a signed remainder compared with 0
only needs the low bits.

**Try:** `(totalSize & 63) == 0`, as `CMemoryHeap::ParseHeap` (`72e9e0`, #317) needed, and keep the `/ 64` signed.
