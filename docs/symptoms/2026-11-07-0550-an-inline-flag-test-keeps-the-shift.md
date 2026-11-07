# An inline bool flag test keeps the shift

Family: calls

**Symptom:** `mov edx, [flags]; shr edx, 7; test dl, 1` where `(flags & 0x80) != 0` gives `test byte ptr [flags], 80h` and
`(flags >> 7) & 1` gives `mov al, [flags]; test al, al; js`.
Seen in `CCustomCarEnvMapPipeline::CustomPipeRenderCB` (`5d9900`, #225), and `IsWeaponFlagSet` in
`CVisibilityPlugins::RenderWeaponPedsForPC` (`732f30`, #324) has it with its `shr eax, 0Bh; test al, 1`.

**Try:** an inline taking the flags and the mask, with `return (flags & flag) != 0;`.
