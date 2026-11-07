# Bytes packed with shifts are an explicit uint32, not a struct read as one

Family: data

**Symptom:** the original builds a dword from bytes, the top one a constant: `movzx eax, [blue]`, `or eax, 0FFFF8000h`,
`shl eax, 8`, `or eax, [green]`, `shl eax, 8`, `or eax, red`, then one `mov [dst], eax`. Ours stores the constant byte into
the struct and reads it back as a dword (`mov byte ptr [esp + 13h], 80h` / `mov eax, dword ptr [esp + 10h]`), and the struct
stays in memory. Android's `CCustomCarPlateMgr::LoadPlatecharsetDat` has `*(uint32 *)&rgba` there.

**Try:** write the shifts: `(rgba.alpha << 24) | (rgba.blue << 16) | (rgba.green << 8) | rgba.red`. `cl` 13 turns that into the
nested `or`/`shl` chain, with the constant alpha sign-extended to `0FFFF8000h`, and the struct's fields can go into registers
(red took `bl`). Reading the struct as a `uint32`, copying it as a struct, a union and `CRGBA`'s `operator=` all kept it in
memory, or gave four byte stores.
