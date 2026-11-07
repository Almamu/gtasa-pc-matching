# A global only a draft uses grows .bss

Family: tools

**Symptom:** `build.py` ends in `link failed` with `section _TEXT_HA VMA [00c9e000,00caebff] overlaps section .bss VMA
[008e4000,00c9e023]`, 0x24 bytes over, after accepting functions of `rtanim.c` (#354). The extra 0x24 is
`RwFreeList RtAnimAnimationFreeListSpace;`, defined in C under its own name while the asm calls it `unk_c9b8e0`. Only the
draft `AnimOpen` refers to it, so no `--accept` wrote its row in `config/aliases/`, and its compiled copy was linked into
`.bss`. The globals the accepted functions use had their rows and cost nothing.

**Try:** add the row by hand, taking the label from the draft's reference listing (`_RtAnimAnimationFreeListSpace ->
c9b8e0 unk_c9b8e0`): `_RtAnimAnimationFreeListSpace,unk_c9b8e0` in `config/aliases/RenderWare/tool/anim/rtanim.csv`. The
link then matched. Declaring it `extern` would have done too, but loses the definition.
