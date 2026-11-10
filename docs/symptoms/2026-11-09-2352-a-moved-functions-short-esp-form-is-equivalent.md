# A moved function's short [esp] form is the crack's, and equivalent

Family: tools

**Symptom:** every `[esp]` access is a byte longer in yours, `89 44 24 00` (`mov dword ptr [esp], eax` with a zero
`disp8`) where the original has `89 04 24`, and nothing else differs but the offsets that follow. Seen in
`CPhysical::SetMoveSpeed` (`441130`), gamelogic.cpp's copy, and in the `CBoundingBox::CBoundingBox` draft (`40faf0`,
docs/decompiling.md's table says nothing was found for it). Both are `moved` in `config/rewritten.csv`.

**Try:** check `config/rewritten.csv` first. In a moved function the crack's reassembly picked the short form, which cl
never emits for a slot at `esp + 0`, so `try-func.py ... --equivalent` takes it: `441130` was recorded that way.
`40faf0` should go the same way once it's out of its `#ifdef`.
