# A one-bit flag returned with `and al, 1`

Family: locals

**Symptom:** a getter of one bit of a `uint32` bitfield ends `shr eax, 9; and al, 1; ret`, where returning the bit
(`return m_nObjectFlags.bCanBeTargettedByPlayer;`, as `Bool8`, `bool` or `char`) gives `and eax, 1`.

**Try:** `return flag != 0;` (or `flag ? true : false`, or a `Bool8` local first): all three give `and al, 1`.
`CObject::CanBeTargetted` (`59f320`) matched this way, after a draft in #799.
