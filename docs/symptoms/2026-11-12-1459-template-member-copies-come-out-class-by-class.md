# A class template's out-of-line copies come out class by class, in declaration order

Family: classes

**Symptom:** a run of byte-identical template copies (one getter or setter per instantiation, `CPool<T, S>` style) is
left in asm because nothing seems to say which slot is which instantiation, or the object has the right copies in a
different order from the original's run.

**Try:** read the run as cl writes it. For each instantiated class, in the order the file first uses the classes, cl
writes the members it needs in their declaration order; members defined outside the class body come after every class's
in-class members, again class by class; members that call other inline members (constructors, destructors, loops) come
later, just before the first function that needs them, and a function that refers to those later copies is written after
them. Dropping the names the linker took from earlier objects then leaves one name per slot. In Pools.cpp, writing the
file in Android's order (Initialise first) put the classes in Initialise's order; the original's run `54f6d0`-`54f9f0`
(GetIsFree/SetIsFree/SetReference per pool, GetIsFree missing for exactly the two pools whose copies earlier files had
already given) then named all 25 copies, and `CPool<...>::Flush` defined outside the class gave the original's block of 17
copies after them (`54fa10`-`54ff10`), which identifies them as Flush and the 80-byte copies after each constructor
(`5501e0`...) as the destructors. CheckPoolsEmpty moved to the original's place, after the deleting destructors, only
once it called GetNoOfUsedSpaces for the pools (FAKEMATCH #2018).
