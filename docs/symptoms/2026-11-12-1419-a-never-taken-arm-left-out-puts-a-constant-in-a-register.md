# A never-taken arm left out of a draft puts a constant in a register for the whole function

Family: locals

**Symptom:** a function full of byte stores and compares of one constant (`-1` here) keeps it in a callee-saved
register (`or bl, 0FFh`, then `cmp cl, bl` and `mov byte ptr [...], bl`) where the original uses the immediate every
time, so it saves one more register, the other locals move to other registers, and it's shorter than the original.
`Interior_c::CalcExitPts` (5924a0, #189) was 0x32 bytes short and 1,124 bytes off that way.

**What it was:** a branch that can never be taken. The third door's search starts at `i = 1` and steps by 2, so the
`if (i == 0)` arm that the first door's copy of the same three-way test has can't happen, and the draft had left it
out. Android's source keeps it (with a comment that it leaves no code there), and the original has it:
`test ecx, ecx; jne` and `mov byte ptr [esi + 552h], 1` / `mov byte ptr [esi + 553h], 0FFh`. With the arm back, the
whole function matched, -1 stores and compares included: the extra block was enough to tip cl's choice away from
holding -1 in `bl`.

Android's arm stores `link1 = 0`; the original's stores 1.

**Try:** when a constant lives in a register for a whole function where the original has immediates, and the draft is
shorter, look for a branch that was dropped as dead (Android's comments say "never true" or "leaves no code"), and put
it back as the asm shows it. Writing the compares as Android's `>= 0` instead got rid of the register too but not the
original's `cmp cl, 0FFh`.
