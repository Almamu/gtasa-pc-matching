# The order of a file's functions in cl's listing tells identical bodies apart

Family: tools

**Symptom:** two functions in a unit have the same bytes, one with a label from Android and one a placeholder, so nothing in the
comparison says which is which, and one of them may be labelled wrongly. `CPool<COctTree,COctTree>`'s `~CPool` inlines `Flush`, so
5a6e60 and 5a72b0 are identical; the label `ZN5CPoolI8COctTreeS0_E5FlushEv` is on 5a72b0.

**Try:** compile with `/FAs` and read the `PROC` lines of the listing: they're in the order cl emitted the functions, which is close
to the order in the binary. Ours had `Flush` among the small pool members, where 5a6e60 is, and `~CPool` just before `Init`, `New`
and `Delete`, where 5a72b0 is. A function that calls one not defined yet in the file is emitted after it, so the order isn't
the source's. Changing the order of definitions moved them around without changing any function's code here.
