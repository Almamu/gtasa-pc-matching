# A returned bool comparison goes through cl

Family: flow

**Symptom:** a function returning `bool` is one byte longer than the original, which ends in `cmp ebx, eax` and `sete al`,
while ours has `xor ecx, ecx`, `cmp ebx, eax`, `sete cl` and `mov al, cl`. `CDirectory::WriteDirFile` did this with
Android's `return n == m_number * sizeof(DirectoryInfo);`, and a cast to a signed compare changed nothing.

**Try:** `if (n == m_number * sizeof(DirectoryInfo)) return true; return false;`, which gave `sete al` straight away and
matched.
