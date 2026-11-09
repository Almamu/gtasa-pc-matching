# An `||` in a `return false` test moves the shared block to the end

Family: flow

**Symptom:** a `bool` function with several early `return false`s has the one `xor al, al` / `ret` block in line in the
original, right after a test that falls into it, and every other failure jumps back to it. Ours has the block after the
function's last `ret`, and every branch moves. `CEventEscalator::AffectsPed` (`4b2580`) did this with
`if (!pPed->IsAlive() || pPed->IsPlayer()) return false;`, and `CEventVehicleToSteal::AffectsPed` (`4af760`) and
`CEventSoundQuiet::AffectsPed` (`4b5240`) with Android's `if (pPed->IsPlayer() || !pPed->IsAlive() || !GetSourceEntity())`.

**Try:** one `if (...) return false;` per test. All three matched like that (#36). `CEventScriptCommand::GetEventPriority`
(`4b0b20`) is the same with a value: Android's `if (a || b || c) return E_PRIORITY_SCRIPT_COMMAND_SP;` put the shared
block in another place, and an `if` per task type matched. It isn't the whole story: `CEventInAir::AffectsPed` and
`CEventGunAimedAt::AffectsPed` kept their block where it was with separate `if`s too, and are drafts.
