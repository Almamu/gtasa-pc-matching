# A member copied onto itself can't be written out

Family: flow

**Symptom:** the original loads members of a local and stores each back to the same address, with nothing in between that uses
them, as in `mov dx, word ptr [esp + 0x8c]` ... `mov word ptr [esp + 0x8c], dx`.

**Try:** Nothing found yet. On 13.00.9466 at `/O2` these all compile to nothing: `x.c = x.c`, the same through a pointer, a
reference or a local of another signedness, an inline function taking the members by value or two references to the object, and
`S y = x; x = y;`. Two locals in disjoint block scopes, one copied to the other through a pointer, kept the copies but didn't
share a slot. Floats through locals do survive, as `mov edx, [..]; mov [..], edx`, which is odd, and a `uint16` through a
local doesn't. `volatile` stores keep them all, in the source's order, but their loads move down to the stores, so it can't give
the original's order, where three loads come before the first store. `CTimeCycle::CalcColoursForPoint` (`5603d0`) has twelve of
them after the underwater `Interpolate`.
