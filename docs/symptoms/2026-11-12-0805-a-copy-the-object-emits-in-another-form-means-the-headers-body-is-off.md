# A copy the object already emits, but not byte for byte, means the header's body is off

Family: tools

**Symptom:** an untried inline copy in a file's run (the still-asm slots ahead of its code) that no exact byte search
names, because the emitting object's copy differs by an instruction or two, though that object already defines the
right symbol. The exact comparisons (2026-11-11-0641, 2026-11-12-0644) only keep equal bytes, so they pass it over.

**Seen:** comparing each slot with every object function of about its length, relocations masked, by
`difflib.SequenceMatcher` ratio (0.75 and over), and reading the hits whose emitter's run the slot is in:

- `CTaskComplexSequence::SetCanBeEmptied` (463610, script.cpp's run, 0 hits by bytes): the original tests the ref
  count first and the flag with `cmp al, 1`; `if (0 == m_iRefCount && b == true)` matched, and Android's operand order with
  `== true` didn't, so the order is the original's (as `DeRegister` has it), not a lever.
- `CVehicle::UsesTandemSeating` (63a010, TaskCar.cpp's run, 0.92) and `CVehicleAnimGroup::UseTruckDriveAnims` /
  `UseKartDriveAnims` with their `CVehicleAnimGroupData` statics (639fb0, 639fe0 in TaskCar.cpp's run, 6d09d0, 6d09e0 in
  Vehicle.cpp's, 0.76-0.80): each ends `and al, 1` where ours ended `and eax, 1`. `!= 0` and Android's
  `mFlags & MF_TANDEM_SEATING` (then `!= 0`) kept `and eax, 1`; `? true : false` gave `and al, 1`, as
  2026-11-07-2152 found for `RunSpecialLockedDoor`. Every inlined use still compared clean.
- `CPathNode::GetCoors(CVector &) const` (667310, emitted by TaskGoTo.cpp): one load swapped; each coordinate bracketed,
  as the by-value `GetCoors()` beside it already is, matched.

**Try:** for a file's leftover slots, rank its object's functions by similarity before writing anything new; a hit
names the copy and the diff says which line of its header body to change. Then build and run `try-func.py --all`, as
the body is inlined elsewhere.
