# A returned pointer or NULL comes out branchless

Family: flow

**Symptom:** `if (!f(...)) return NULL; return p;` where the original has `test eax, eax; jne` to a `mov eax, esi` and returns
the call's 0 as the NULL: cl 13 gives `neg eax; sbb eax, eax; and eax, esi`. Seen in `RwEngineGetSubSystemInfo` and
`RwEngineGetVideoModeInfo` (#363), whose bytes the SDK's `badevice.obj` (48 build 9044) has. Inverting the test or returning
a local set in the `if` didn't help (the local made it worse). Their `RwInt32` siblings, which return a local or -1, matched
once the success was written first (`if (f(...)) return n; return -1;`), as the original falls through to the success.

**Try:** nothing found for the pointer: keep it a draft. For an `RwInt32`-or-`-1`, write the success first.
