# A test of (a ^ b) & mask comes from comparing shifted-down fields

Family: flow

**Symptom:** the original tests `(word ^ other) & mask` and stores `((word ^ other) & mask) ^ word`, as `mov ecx, eax; xor
ecx, edi; test cl, 0F0h` then `xor edx, edi; and edx, 0F0h; xor edx, eax`, where ours has `and ecx, 0F0h; and edx, 0F0h; cmp
edx, ecx` then `and eax, 0FFFFFF0Fh; or eax, ecx`, from comparing the masked words, `(word & Mask) != (other & Mask)`.

**Try:** compare the fields shifted down, `((word >> 4) & 0xf) != ((other >> 4) & 0xf)`, and keep the store as it was. That
matched `ApplyPanelDamageToCar`, where the field at shift 0 still compiles to the `and`/`and`/`cmp` form, as it does in the
original.
