# A conversion moved from the caller into an inline's body reorders a later product chain

Family: floats

**Symptom:** an inline whose out-of-line copy shows it does a conversion itself (here `CMaths::SinTabel`/`CosTabel`,
whose copies in fxEmitter.cpp's run, `4a1340` and `4a1360`, multiply by 256/2π at `85a778` and, for the cosine, add 64
at `859a44`), where our header leaves the conversion to the callers. Moving it into the body
(`ms_SinTable[(Int32)(Arg * (SIN_TABLE_SIZE / TWOPI)) & 0xff]`, the cosine with `+ SIN_TABLE_SIZE / 4` inside the cast)
makes both copies match, and the inlined table reads in `RotateVecAboutVec` (4a1780) still come out byte for byte, one
`fmul` shared by both. But that function's later products change: `t * axis->x * axis->y` comes out as
`fld [y]; fmul [x]; fmul st(1)` where the original has `fld st(0); fmul [x]; fmul [y]`, 13 bytes at +4e. WaterLevel.cpp's
callers stayed the same. Android's `(UInt8)(UInt32)` cast gives `movzx eax, al` where the copies have `and eax, 0FFh`.

**Try:** nothing found yet. Tried with no change to the 13 bytes: the constant first, `& (SIN_TABLE_SIZE - 1)`, unsigned
`% SIN_TABLE_SIZE`, `Arg *= K` as a statement in the body (14 bytes), a local copy of the angle in the caller, three
unused `extern` declarations ahead of the function. So the operand order of a product chain depends on where the
argument's arithmetic was written (the caller or the inline), not only on what it computes. The copies stay in asm until
a form leaves `RotateVecAboutVec` alone.
