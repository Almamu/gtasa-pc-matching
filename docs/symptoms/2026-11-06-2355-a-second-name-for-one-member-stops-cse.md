# A second name for the same member stops a reload being shared

Family: locals

**Symptom:** the original reads one member twice from memory, as `cmp word ptr [eax - 2], 4` and then `cmp word ptr
[eax - 2], 9`, and yours loads it into a register once. Or a store moves relative to a read.

**Try:** Read it through two names. `CSkidmarks::Update` has `CActiveSkidmark *pSkidmark = &aSkidmarks[C];`, which Android
keeps though it never uses it. `aSkidmarks[C].NumPoints < 4` and then `pSkidmark->NumPoints < 9` gave the original's two
memory operands, with the first ahead of the `Status = 2` store. With the names the other way round, the store stayed first.
An unused pointer in Android's version of a function is a hint that the original used one in places. Both names still end up
on one walking register, so the asm doesn't say which read used which: that's a FAKEMATCH until something does.

In `CSkidmarks::Render` the same choice moves the offset the loop's register sits at (0x148 or 0x150 of a mark).
I found no simple rule: 128 combinations of seven reads
never started with the original's register.
