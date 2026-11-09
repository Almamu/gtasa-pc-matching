# A ternary between consecutive enum values on a bit-field is an or

Family: order

**Symptom:** a bit-field is shifted down, masked with 1 and `or`ed with an even constant (`shr eax, 1Ah; and eax, 1;
or eax, 0D6h`), where yours has `add eax, 0D6h`.

**Try:** write it as the ternary, `bIsDucking ? ANIM_MELEE_ATTACK_2 : ANIM_MELEE_ATTACK_1`, not Android's
`ANIM_MELEE_ATTACK_1 + bIsDucking`: cl turns the ternary into the `or`, as the constants differ only in bit 0.
`CTaskSimpleUseGun::StartAnim` (624f30) matched with it.
