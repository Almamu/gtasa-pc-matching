# PC's IK chain task clones pass an empty id string

Family: game

**Symptom:** `CTaskSimpleIKChain::Clone` (`633b00`), `CTaskSimpleIKLookAt::Clone` (`633f00`) and
`CTaskSimpleIKPointArm::Clone` (`634250`) push `offset gta_empty_string` as the constructor's `idString`, where Android's
source passes `"Clone"` (a stand-in, #1021) or `NULL`. The same `""` goes to `IKChainManager_c::AddIKChain` from the three
`CreateIKChain`s.

**Try:** pass `""` in all three clones; a string literal `""` goes to `gta_empty_string` (`??_C@_00CNPNBAHC@?$AA@`), and they
matched.
