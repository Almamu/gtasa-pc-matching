# 2026-11-16: x3, the three plain drafts SecuROM patched at one instruction (4c4570, 4629e0, 63e990)

**Done:** worked `CAtomicModelInfo::SetupVehicleUpgradeFlags` (4c4570), `CRoadBlocks::GenerateRoadBlocks` (4629e0) and
`CTaskComplexEnterCar::CreateNextSubTask` (63e990) with tonight's levers. None matches. Each draft's comment now says
what was tried and what the original still needs. Notes only.

**Learned:**
- 4c4570: the location lists don't help, because libGTASA's prefix tables are static. Every form tried still folds the
  first NULL test: assignments in place of the initialisers, escaped table addresses, dead-block reads of 4 to 40
  table ids, bounded loops and the upgrade test's placement. With the NULL test as a `break` under a bound, the test
  stays at the top of an unrotated loop. The original needs the stored address to reach the rotated loop's entry test
  after branch folding.
- 4629e0: the pre-layout dump (#2792's NOLAYOUT) shows our blocks in source order: the Width arm, the paired search,
  the stubs, the increment, then the chain falling into the script road block. The original's order is what one late
  pass pull would make of this. That needs an unconditional `jmp` to the chain's head ending the block right after the
  Width arm, and only the outer test's two `je`s reach the chain.
- 63e990: the members its getters read are private (no friend), so PASS 14's EH member-read exception doesn't apply.
  A probe pick that takes ecx while `p` is in eax, ahead of the HasAchievedDoor test, moves the !HasAchievedDoor arm
  into the original's edx stub. The ALIGN vtable load still needs a second turn after the bike test, because the ready
  path's forced picks resynchronise the pointer. No written form of the test or of `p` gives a turn, and 197 runs over
  the order of the eight FINISHED-only cases end 64 to 68 bytes off at +0x261.

**Next:** 63e990's two turns are the closest lead: look for code that the cross-jumper deletes in both places.
