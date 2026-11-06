# A switch that doesn't set its local for every value reads an argument's slot

Family: locals

**Symptom:** after a `switch` that sets a local in every case, the default path uses an argument's value with nothing to
say so: the cases `mov dword ptr [esp + 8], n`, and the default jumps straight past them to `fild dword ptr [esp + 8]`, in
`CVehicleAnimGroup::GetGroup`. `ComputeAnimDoorOffsets` has `mov esi, dword ptr [esp + 010h]` for its default.

**Try:** no `default`, with the local uninitialised, `int k;`: `cl` puts it in the slot of the argument, which isn't used after
the `switch`, so what's read for an unlisted value is the argument. Android has `default: k = 0;` here. `int k = index;` is 4
bytes longer.
