# A destructor's members count down its states

Family: classes

**Symptom:** a destructor has a frame and `__$EHRec$` stores before it even calls anything.

**Try:** It's for its members. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. With a member of a class with
a destructor and a destructor of its own that calls `f()`, the owner stores 0 on entry, then -1 before destroying the member.
With two such members it's 1, 0, -1. A member whose destructor is empty adds nothing, and two members with no user destructor
in the owner go 0, -1. The members can also be inlined into a caller: `Owner o; f();`, with two members, goes 0, 1 while
they're built, then 2, -1 while they're destroyed.
