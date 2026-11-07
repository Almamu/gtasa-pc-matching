# Rounding up with shifts folds, and with division doesn't

Family: order

**Symptom:** `shr ecx, 6`, `inc ecx`, `shl ecx, 6` in `CAnimBlendClumpData::SetNumberOfBones`, where
`(((x - 1) >> 6) + 1) << 6` compiles to `and ecx, 0xffffffc0` and `add ecx, 0x40`.

**Try:** the same with division and multiplication, on an unsigned value: `(((x - 1) / 64) + 1) * 64`. `cl` keeps the three
instructions.
