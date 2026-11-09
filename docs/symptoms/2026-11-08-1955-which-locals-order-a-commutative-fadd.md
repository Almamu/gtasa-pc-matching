# Which locals a commutative x87 add uses decides its operand order

Family: floats

**Symptom:** `*(float *)pA += *(float *)pB` loads the source first (`fld [eax]; fadd [edi]`) where the original loads
the destination (`fld [edi]; fadd [eax]`), while the same statement in the next cases, on other locals, comes out right.

**Try:** the same statement on Android's other pair of locals: ADD_FLOAT_VAR_TO_FLOAT_VAR in
`CRunningScript::ProcessCommands0To99` (465e60) matched with `pLocalVar`/`pLocalVar2` and not with
`pGlobalVar`/`pGlobalVar2`. Writing the sum out either way round and swapping the declarations changed nothing. It's a
FAKEMATCH (#1118) until the reason is found.
