# RwObjectGetType tested in 8 bits

Family: flow

**Symptom:** `mov al, [eax]; cmp al, 1; jne; ...; cmp al, 2` where Android's source has a switch on RwObjectGetType, which compiles
to `movzx`, `dec` and `dec` here.

**Try:** an `if` and `else if`, which share the load (CEntity::CreateRwObject, DeleteRwObject). The same goes for the effect type
in CEntity::DestroyEffects. CEntity::SetRwObjectAlpha keeps the switch, with `movzx` and `dec` in the original too.
