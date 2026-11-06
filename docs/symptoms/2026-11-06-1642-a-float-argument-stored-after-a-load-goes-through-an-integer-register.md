# A float argument stored after a load goes through an integer register

Family: floats

**Symptom:** a float argument is copied to a member with `mov ecx, dword ptr [esp + 8]` and `mov dword ptr [esi + 014h], ecx`,
where ours has `fld dword ptr [esp + 8]` and `fstp dword ptr [esi + 014h]`, and the rest is the same. Seen in
`RpLightSetRadius`, where Android stores `light->radius = radius;` and then loads `RpLightGetFrame(light)`.

**Try:** load what the function reads from the object first, then store the float: `RwFrame *frame = RpLightGetFrame(light);`
before `light->radius = radius;` matched (#345). With the store first, `cl` keeps the float on the FPU stack across the load.
A plain `*p = r;` with nothing else also gets `fld`/`fstp`.
