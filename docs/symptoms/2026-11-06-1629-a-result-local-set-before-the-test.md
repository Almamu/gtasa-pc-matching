# A result set before the test

Family: flow

**Symptom:** a getter or setter that returns a result local loads the fallback into a register first, and has one `ret`
or two short ones after it: `or eax, 0FFFFFFFFh` before `test ecx, ecx` in `RxClusterGetAttributes`, or `xor ecx, ecx`
then `mov eax, ecx` on the `NULL` side of `RxClusterSetAttributes`. Android's `if (x) result = ...; else result = -1;`
gives `cl` two returns with the fallback after the test.

**Try:** initialise the local to the fallback where it's declared, and keep only the `if`:
`RwUInt32 result = (RwUInt32)-1; if (cluster != NULL) result = cluster->attributes; return result;`. All four of
p2core's (`RxPipelineClusterGet/SetCreationAttributes`, `RxClusterGet/SetAttributes`) matched like that (#371).
