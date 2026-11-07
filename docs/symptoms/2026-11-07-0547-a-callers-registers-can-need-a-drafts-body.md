# A caller's registers can need a draft's body in the file

Family: calls

**Symptom:** a function matches with `try-func.py --flags /DNONMATCHING` (or under `--draft`) and not in the matching build,
with registers moved around (`CShadows::StoreShadowForVehicle`, 21 bytes off: the vehicle's position copied in another
order, a push in another place).

**Try:** look for a callee that's a draft in the same file. `StoreShadowForVehicle` calls `StoreStaticShadow`, which was a
draft in `#ifdef NONMATCHING`; with its body outside the `#ifdef` (still recorded with `--draft`, and not linked as it isn't
accepted), `StoreShadowForVehicle` matched and was accepted. As in `*a-callee-earlier-in-the-file-changes-what-survives-a-call*`,
the callee's body has to come before the caller.
