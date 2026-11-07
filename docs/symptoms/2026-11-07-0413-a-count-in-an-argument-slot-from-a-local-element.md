# A loop count kept in an argument slot, from a local for the element

Family: locals

**Symptom:** a loop over a list with a callback keeps its cached count in `geometry`'s argument slot (`mov [esp + 0x14], eax`),
with the callback and its data in `ebp` and `ebx`, where cl gives the count `ebx` and leaves the callback on the stack. Seen
in `RpGeometryForAllMaterials` (`74c790`, #338). `fpCallBack(geometry->matList.materials[i], pData)` in the call gives cl's form.

**Try:** load the element into a local in the loop first (`RpMaterial *material = ...; if (!fpCallBack(material, pData))`).
That matched, with no other change.
