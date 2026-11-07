# A nested accessor called in a loop is called once, before it

Family: calls

**Symptom:** the original calls an accessor's out-of-line copy once before a loop and indexes its result there
(`mov ecx, ebx / call / mov ebp, eax`, then `[ebp + esi*4]`), where ours inlines it (`[edi + ecx*4 + 0x130]`).
`CPedIntelligence::GetNearbyPeds` (copy at 4893e0, `lea eax, [ecx + 130h]`) has two callers like this,
`CTaskComplexWanderProstitute::ScanForStuff` (672700) and `CTaskComplexProstituteSolicit::ControlSubTask` (6669d0), and
every other user, like `LookForCriminals` (66b300), inlines it. Those two are where Android writes
`pPedAI->GetNearbyPeds()[i]` inside the loop, with `pPedAI` a local. The copy beside it at 4893d0,
`lea eax, [ecx + 0Ch]`, is `GetEntitiesInRange`, which a file using the nested form emits as well.

**Try:** Android's form of both: the accessor calling another inline (`return m_pedScanner.GetEntitiesInRange();`), and
the call inside the loop. The logging compiler then has `go=0` at `early=-6`, and `cl` hoists the call. Either one alone
inlines: main's direct `return m_nearbyPeds;` called in the loop, or the nested one called before the loop (as in
`LookForCriminals`, `CEventEditableResponse::InformRespectedFriends` and `CShotInfo::Update`). In a small test it also
inlined through `pPed->m_pIntelligence->GetNearbyPeds()[i]`, a nested accessor returning a loaded value, and one taking
the index. With it, ScanForStuff's bytes match (#1035; its vtable labels still fail the name check), and so does
ControlSubTask's loop (#1027).
