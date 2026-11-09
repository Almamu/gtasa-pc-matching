# Compare the short field, not the int copy just made of it

Family: locals

**Symptom:** the original has `mov ax, [edi]; movsx ebp, ax; cmp ax, N; mov [esp + N], ebp`: the int copy goes to a
register and a stack home, and the test is a 16-bit compare of the field. Ours has `movsx ebx, [edi]; cmp ebx, N`, and
every register after it in the function is shuffled (the copy in ebx instead of ebp, constants moved to other registers,
another local spilled). Seen in `CCarGenerator::DoInternalProcessing` (`6f34d0`, #62) with
`CarModelToUse = VisibleModel; if (CarModelToUse == 588)`.

**Try:** compare the field: `if (VisibleModel == 588)`. That one change gave the original's register allocation for the
whole 0x9c0-byte function; declaration order and statement order hadn't moved it.
