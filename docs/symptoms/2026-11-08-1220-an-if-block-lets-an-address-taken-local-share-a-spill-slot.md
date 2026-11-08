# An if block instead of an early return lets an address-taken local share a spill slot

Family: locals

**Symptom:** the same code with a frame 4 bytes bigger, every slot above some point shifted by 4, and an address-taken
local (`&iDoor` passed to a call) in a slot of its own where the original reuses a register variable's spill slot
(`fRightPlaneDist`, dead by then). Moving the declarations around changes nothing. Seen in
`CTrain::AddNearbyPedAsRandomPassenger` (`6f8170`, #284).

**Try:** put the code that declares it in a block: `if (pClosestFreePed) { CVector vWorldDoorPos...; int iDoor = 0; ... }`
where Android has `if (pClosestFreePed == NULL) return;` matched, with the same branch. A bare `{ }` block matches too.
`CTrain::DoTrainGenerationAndRemoval` (`6f7900`) shows the same thing with `pEngine` and `CamFromTrackToCreateTrain`, but
there `pEngine` is already in a nested block and it still doesn't share, so a block isn't the whole story.

`CShadows::CastShadowEntityXYZ` (`70a040`, #299) is a plain local's case: `const RwV3d Xaxis`, whose address goes to
`RwMatrixRotate`, took a 12-byte slot of its own at the function's level (frame 0x1e8 against 0x1dc). In a bare block
with its one call it shares the slot that the later block's `center` and the loop's `collNormal` use, and the function
matched. Marked FAKEMATCH (#1120), as Android has no block there.
