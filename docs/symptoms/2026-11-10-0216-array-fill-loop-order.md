# A loop filling several static arrays becomes stores and a `rep stosd`

Family: loops

**Symptom:** a constructor sets three static arrays of 20 (`bool`, `uint16` and `uint8`) with plain stores of a zeroed
register and a `rep stosd` of `0x10001`, with no loop left, and one store or the `mov eax, 0x10001` lands an instruction
early or late against the original.

**Try:** the order of the assignments inside the one `for` loop decides how the stores interleave. In
`CDecisionMakerTypes`'s constructor (`4650f0`, script.cpp), Android's order (`ScriptReferenceIndex`, `m_bIsActive`,
`m_types`) put `m_bIsActive[0]`'s store before `mov eax, 0x10001`; of the six orders only `m_bIsActive`,
`ScriptReferenceIndex`, `m_types` gave the original's.
