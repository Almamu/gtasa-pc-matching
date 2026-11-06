# Out-of-line copies of inline functions open their object

Family: classes

**Symptom:** a chunk starts or ends with functions that are inline in Android's headers, like `CPed::FinishJumpCB` at the
head of `NetMessages.cpp` and `CBugstarNetwork`'s constructor, destructor and deleting destructor at `59cb50`..`59cb70`, which
`config/functions.csv` gave to `NetMessages.cpp` as they come after it, though nothing in that file uses the class.

**Try:** compile the file the class is used in and look at the object's order. With Android's `CBugstarNetwork` (inline
constructor and destructor in the class) and `CNetworkPC`'s constructor and destructor, `cl` put `??0CBugstarNetwork`,
`??1CBugstarNetwork` and `??_GCBugstarNetwork` first, then `??0CNetworkPC` and `??1CNetworkPC`: the order at `59cb50`..`59cba0`,
the base's out-of-line constructor included, though nothing calls it. `CBugstarNetwork`'s vtable sits just before
`CNetworkPC`'s in `.rdata` too, so they're `NetworkPC.cpp`'s, and were moved there. `FinishJumpCB` comes out first in
`NetMessages.cpp` the same way, as its address is taken in `CBArray`'s initializer, which matched with the inline body in `Ped.h`.
