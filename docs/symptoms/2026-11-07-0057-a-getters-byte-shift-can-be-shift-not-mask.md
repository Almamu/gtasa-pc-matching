# An out-of-line pool `GetIsFree` shifts a byte

Family: classes

**Symptom:** `movzx eax, byte ptr [...]; shr eax, 7` where the original has `mov al, byte ptr [...]; shr al, 7`, in the copy
of `CPool<CQuadTreeNode>::GetIsFree` at `5527b0`. Android has `(m_aFlags[index] & 0x80) != 0`.

**Try:** `return m_aFlags[index] >> 7;`, in `Templates/Pool.h`. Inlined copies that only test it still come out as
`test byte ptr [...], 0x80`, and `try-func.py --all` stayed at `0 failed`, so every other pool is unaffected.
