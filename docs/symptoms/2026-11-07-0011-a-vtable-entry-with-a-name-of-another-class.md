# A vtable entry whose label names something else

Family: tools

**Symptom:** a constructor or destructor whose bytes match, and the comparison says
`85f0c4: ?Release@CAEDataStream@@UAGKXZ went to 85F0BC_IStream__Release`. The label doesn't have the class in it, so the name
check that stops a wrong call from passing refuses the vtable, one line per entry.

**Try:** accept the virtual functions first, each of which compares on its own, and run `build.py --link-only`. The check reads
its labels from the link's map, where an accepted function has its decorated name instead, so the next comparison passes. If a
virtual function's body has the vtable in it too, as `Release` has with an inlined destructor, it passes as its own entry:
accept it, link, and take the constructor and destructor after.
