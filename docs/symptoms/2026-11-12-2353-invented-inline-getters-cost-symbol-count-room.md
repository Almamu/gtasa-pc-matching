# Invented inline getters cost count-fragile units room; Android's IsFlagSet gives it back

Family: tools

**Symptom:** a lead needs a new declaration in a header that Camera.cpp (or another unit with a count-fragile function,
docs/decompiling.md#symbol-numbers) includes, and the unit has no headroom: `Process_DW_CamManCam` (51b120) flipped at
+1. An in-class inline with a body moves the count by more than a plain declaration. Measured with
`helpers/cntfrag/nsweep.py` on Camera.cpp: adding `CAnimBlendSequence::IsFlagSet(uint32 flag)` (an inline body with a
parameter) and removing one invented bitfield getter (`KeyFramesCompressed()`) still flipped 51b120; removing a second
(`KeyFramesHaveRotation()`) left 2 symbols of headroom, so each parameterless inline getter is worth about 3 symbols and
the one-parameter inline about 4, while a plain declaration (`bool IsWearingGoggles();`) is 1.

**Try:** where our headers have invented per-flag getters ("the name is ours; Android has IsFlagSet"), write the call
sites as Android does (`IsFlagSet(SEQ_KEYFRAMES_HAVE_TRANSLATION)`, `IsFlagSet(ASSOC_REFERENCED_ANIM_BLOCK)`) and drop the
getter: in `if` tests the code is the same, and each one dropped pays for about three new plain declarations. Doing that
for three of CAnimBlendSequence's and one of CAnimBlendAssociation's getters (asm3) made room for CAnimBlendSequence::IsFlagSet and four
plain declarations (IsWearingGoggles, MovementDisabledBecauseOfTargeting, Disable2ndControllerForDebug,
GetLightsOnGroundBrightness), with only the Stats and PedGroup pads re-tuned. `CAnimBlendHierarchy::MoveMemory` still needs
`KeyFramesInBlock()` (asm0), so not every getter can go.
