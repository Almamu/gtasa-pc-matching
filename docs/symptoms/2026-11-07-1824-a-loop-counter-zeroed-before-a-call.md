# A loop counter zeroed before the call ahead of the loop

Family: order

**Symptom:** the original stores 0 to the loop counter's slot before a call that comes ahead of the loop (`mov dword ptr
[esp + 24h], 0`, then `call FindRegionForCoors`), where ours stores it after the call, as the `for`'s initialiser.
`CPathFind::GeneratePedCreationCoors_Interior` (`44eca0`) and `GeneratePedCreationCoors` (`44e790`) do it, #25.

**Try:** zero the counter before the call: `Tries = 0; Region = FindRegionForCoors(CentreX, CentreY); for (; Tries < 200;
Tries++)`. That fixed the start of both; they're drafts for other reasons.
