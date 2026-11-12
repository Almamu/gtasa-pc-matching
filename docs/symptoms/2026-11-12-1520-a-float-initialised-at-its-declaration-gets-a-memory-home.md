# A float initialised at its declaration and live across branches gets a memory home

Family: floats

**Symptom:** a float constant reaches the x87 stack as `mov [esp + N], 3f800000h; fld [esp + N]` instead of
`fld [__real@3f800000]`. `cTransmission::CalculateDriveAcceleration` (6d05e0, #282) has it for fMult's 1.0f in two of
its three gear branches, in a slot the third branch also uses for its int-to-float conversions.

**Seen:** the store-and-load comes from the variable having a stack home, not from the constant. In a scratch file,
`float fMult = 1.0f, fScale = 1.0f;` ahead of an if/else-if chain that uses the x87 stack gives `mov _fMult$[esp], 1.0f`
before the first branch and `fld _fMult$[esp]` after the join; with the assignment after the chain, as Android has it, cl
loads the constant once after the join. In CalculateDriveAcceleration the declaration's initialiser gives the
`mov [esp + 30h], 3f800000h`, but hoisted ahead of the gear test with the load after the join, where the original has
both in each of the first two branches (490 bytes either way).

**Try:** when the original goes through a stack slot for a constant, look for a declaration initialiser or an assignment
ahead of branches that keeps the variable live across them.
