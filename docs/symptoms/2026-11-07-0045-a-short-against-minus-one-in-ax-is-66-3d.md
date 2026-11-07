# A short against -1 in ax is 66 3D

Family: data

**Symptom:** `mov ax, word ptr [...]; cmp ax, 0FFFFh` assembled as `66 3D FF FF`, next to `cmp dx, -1` as `66 83 FA FF` in the
same function, which looks like something rewritten after compiling.

**Try:** a `short` local tested against `-1`: `short Bank = m_pBankSlotData[BankSlotID].Bank; if (Bank == -1 || ...`
(`CAEMP3BankLoader::GetSoundBuffer`, 0x4E0280, #123). cl picks the accumulator form for `ax` by itself. `(UInt16)x == 0xffff`,
with or without an `UInt16` local, an assignment in the test or `& 0xffff` all give `cmp word ptr [...], 0FFFFh` with no
register. The local isn't used again, and the later use of `Bank` reads memory again, with `movsx`.
