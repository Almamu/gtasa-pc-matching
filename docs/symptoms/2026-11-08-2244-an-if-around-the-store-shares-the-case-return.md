# An if around the store keeps a case's early return on its own tail

Family: flow

**Symptom:** a script command that looks a zone up and returns early when it isn't found jumps (`jl` near, 4 bytes
longer) to a shared `xor al, al` block somewhere else in the switch, where the original's short `jl` lands on the
case's own `xor al, al; jmp end` right after the store.

**Try:** guard the store instead of returning: `if (ZoneIndex >= 0) CTheZones::ZoneInfoArray[...].DealerStrength =
ScriptParams[0]; return 0;` rather than Android's `if (ZoneIndex < 0) return 0;`. That fixed SET_ZONE_POPULATION_TYPE
(1895) and SET_ZONE_DEALER_STRENGTH (1898) in `CRunningScript::ProcessCommands1800To1899` (46d050, #29), and with
them every address after.
