# Declarations added to Vehicle.h swap two loads in CEventHandler

Family: locals

**Symptom:** after adding member declarations (no inlines, no data) to the end of `CVehicle` in `Vehicle.h`, `build.py`
ended 4 bytes off in `CEventHandler::ComputePotentialPedCollideResponse` (`4c2610`, at `4c27d4`): `mov ebp, [esp+14h]` and
`mov edi, [esp+34h]` swapped, though that function doesn't use `CVehicle`. Each of seven declarations alone matched, and
so did four of them together, but three (the two `operator new`/`delete(void *, int32)` overloads and one member) broke
it, as did five others; a parameter's name made no difference. It's the declaration-count effect in the `locals` table
of decompiling.md (#802, a period of 64), seen from a header that the file only includes. `try-func.py`
on the function itself can't show it once the last build is the broken one: it compares against that build.

**Try:** a full `build.py` after every change to a shared header, and if one breaks, add the other declarations the work
needs before tuning anything: with the other ten `CVehicle` declarations this work needed added (#22, every one a real
function), the build matched again, and still did after merging main. To test a header variant against the original without a full build, copy `deps/compact/gta_sa_compact.exe` over
`build/gta_sa.exe` and run `try-func.py` on the affected function (no `--accept`), then rebuild.
