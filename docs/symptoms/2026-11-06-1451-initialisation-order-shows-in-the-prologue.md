# Initialisation order shows in the prologue

Family: order

**Symptom:** a pointer to a member is built in a scratch register and then copied, `lea edx, [ecx + 024h]; push esi; mov
esi, edx`, where ours builds it straight in its register, `push esi; lea esi, [ecx + 024h]`. In `CEntity::PruneReferences`
that was `ppRef = &pReferences; pRef = pReferences;`, Android's order.

**Try:** swap the two independent assignments. `pRef = pReferences; ppRef = &pReferences;` matched.
