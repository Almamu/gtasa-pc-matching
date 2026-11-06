# Inlining a function whose own copy can't match

Family: calls

**Symptom:** an accepted function needs another one inlined into it, so that one's body has to be in the matching build,
but its own copy doesn't match. Left external and unaccepted, the link fails with `multiple definition of` its name, as the
asm's label and the compiled copy have the same one.

**Try:** make it `static` (with `__forceinline`) in the matching build only, `#ifndef NONMATCHING` before the `static`, so
it's inlined, no copy of it is emitted, and the asm's stays the one that's linked; the draft build has it external, as the
original. `cl` lets a `static` definition follow the SDK header's `extern` declaration. It's a FAKEMATCH:
`_rpWorldUnregisterWorld` in `baworld.c` (#343, #443), inlined into `RpWorldDestroy`.
