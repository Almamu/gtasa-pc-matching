# cl writes out every inline a unit calls, so an inline the original has no copy of was never called there

Family: calls

**Symptom:** under `link7.py --emulate-order`, a function LINK keeps that no object of the original has (lnk4's
"functions the original hasn't"): an inline function or a `static inline` helper, 0x10 to 0x30 bytes, at the end of
its object's run, with nothing calling it. cl 13 at `/O2` writes out every inline function a unit calls, whether
every call was inlined or not: in-class or not, a member or free, `static`, `__forceinline`, a template's instance, a
local class's member, an inline only another inline calls, one from the precompiled header (`CTimer`'s accessors), all
come out as COMDATs (lnk5's scratch units); one nothing calls doesn't. ld never placed them, so they cost nothing
there, but LINK's `/OPT:NOREF` keeps the first object's copy. The original's copies of the inlines its units did call
are there too, at the end of the first object that calls each (`CModelInfo::GetModelInfo` at 403da0, called by
nothing). So an inline with no copy in the original was never called by any of its units, whatever bytes its body
gives: the call site had the body written out, a macro, or another function.

**Try:** list them with lnk5's way (each `.text` COMDAT LINK keeps, from the first object in link7's order that has
it, whose section the reference link left `.unused` and whose name no placed section has), then check the original's
`.text` for the body's bytes (relocations masked) in case a copy is there under another name. Replace the call with
the form the file's other code or Android's text has: Camera.cpp's `CMaths::Clamp` is its own `CLAMP` macro, which
Android's Camera.cpp has; carctrl.cpp's boat steering is two tests (Android's `MAX` and `MIN` compare the other way).
An invented inline helper (a FAKEMATCH) is ruled out as a function by this, which its cleanup issue should be told.
The 20 found on 73a51dc49 are in lnk5's journal entry.
