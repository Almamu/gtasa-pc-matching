# A global read at an offset accepts with the wrong label

Family: tools

**Symptom:** `try-func.py --diff` and `--accept` say a function matches, and `build.py` matches, but `try-func.py --all`
fails it with `?ms_aRepeatSectors@CWorld@@2PAVCRepeatSector@@A goes to b992c0, and to b992b8 from another function`. The
accept wrote an alias row sending the array to `unk_b992c0`, the label at the address the code read. The code read the
wrong member: `CStencilShadows__ListEntities` (711760, #300) reads a repeat sector's objects list, at offset 8, and it was
written with `GetOverlapVehiclePtrList()`, at offset 0, so the array's start came out 8 bytes on.

**Try:** Check the member against the other function's address: the array starts at the lower one, b992b8. With
`GetOverlapObjectPtrList()`, and the bad row taken out of `config/aliases/`, the function matched and the accept wrote
the array's real label, `_ZN6CWorld17ms_aRepeatSectorsE`. A new row in the accept's output that names an `unk_` label for
a global that has a name elsewhere is a sign of this.
