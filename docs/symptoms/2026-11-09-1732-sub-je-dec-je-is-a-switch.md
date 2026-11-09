# sub, je, dec, je is a switch

Family: flow

**Symptom:** the original copies the value, `mov eax, edi; sub eax, 0x958; je L1; dec eax; je L2`, and falls into the
last arm, where an `if`/`else if` chain on the same value gives `cmp edi, 0x958; jne; ...; cmp edi, 0x959; jne`.

**Try:** a `switch` with the last arm as `default:`. In `CRunningScript::ProcessCommands2300To2399` (4762d0, #61) the
snapshot, horseshoe and oyster pickup commands share a case that picks the model with one; setting the pickup type before
`CStats::IncrementStat` in each arm then let cl share the call, as the original does.
