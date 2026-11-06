# Stores of constants follow the source's order

Family: order

**Symptom:** the stores are the same but in another order. The default constructor of `CDirectory` zeroes `+8`, `+4` and
`+0`, and Android's order (`m_pDirInfo`, `m_size`, `m_number`) gave `+0`, `+4`, `+8`.

**Try:** write the assignments in the order the asm stores them: `m_number = 0; m_size = 0; m_pDirInfo = NULL;` matched.
`cl` didn't reorder these independent stores, so the asm shows the original's order, which Android's (another compiler)
needn't keep.
