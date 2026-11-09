# Two identical functions recorded at each other's address

Family: tools

**Symptom:** both functions compare clean in `try-func.py`, but `build.py` stops matching with 2 bytes different in a funclet's
`jmp`. `CPedGroupMembership::Flush` and its destructor (which inlines Flush) have the same bytes, at 5fb160 and 5fb990, and
the destructor had been recorded at the wrong one: CPedGroup's destructor funclet jumps to 5fb990, the destructor.

**Try:** compare build/gta_sa.exe with deps/compact/gta_sa_compact.exe to find the address, and swap the two symbols in
config/matched. A funclet or a call from elsewhere says which twin is which.
