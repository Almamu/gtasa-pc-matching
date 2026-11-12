# A global read before the first call is a local set at the top

Family: locals

**Symptom:** the original loads `RwEngineInstance` and keeps an address derived from it (`lea ebx, [eax + 0x10]`) from
the prologue on, though the code that uses it comes after several calls. VC6 doesn't move a global's load across calls,
so with the use written in place it loads the global late.

**Try:** take the address into a local initialised with the declarations. `RwTexDictionaryStreamWrite` (8049f0, #370)
matched with `RwDevice *device = &RWSRCGLOBAL(dOpenDevice);` at the top and `_rwDeviceSystemRequest(device, ...)` later.
