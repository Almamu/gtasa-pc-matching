# Stack slots are shared by block, not by liveness

Family: locals

**Symptom:** the frame is 12 bytes (one `CVector`) bigger than the original's, and the original puts a temporary or a
later local into the slot of a `CVector` that's dead by then, where ours gives it a slot of its own.
`CCam::Process_Cam_TwoPlayer_InCarAndShooting` (519810): the original writes `Front = TargetCoors - Source`'s temporary
over `TargetCoors` itself, and `TempSource` shares its slot with `VecDistance` and the heli offset's temporary.

**Try:** give the locals the blocks the original had. Android's inner `CVector TargetCoors;` in the gun-fire block
(shadowing the outer one, which a draft had merged away) moved the temporary onto the outer `TargetCoors`, and
`{ CVector TempSource = Source; TheCamera.AvoidTheGeometry(TempSource, ...); }` in a block of its own gave the original's
frame (`sub esp, 0xc4`) and every slot below it. A local whose last use is long before the function's end still keeps its
slot to the end of its block.
