# A member byte kept in bl across several switches is a local copy

Family: locals

**Symptom:** the original reads a byte member once into `bl` (`mov bl, byte ptr [esi + 24h]`) and every later switch on
it is `movzx eax, bl`, though stores through `this` come in between. Ours reloads it (`movzx eax, byte ptr [esi + 24h]`)
at each switch, and the freed register goes to a constant instead (`mov ebp, 0Fh` for an animation ID stored three
times), which moves every other register. Seen in `CEventDamage::ComputeDeathAnim` (`4b3a60`, #36): 1044 bytes differ.

**Try:** copy the member into a local before its first test, `uint8 nHitDir = m_iPedHitDir;`, and switch on that.
`ComputeDeathAnim` went to 40 bytes from that alone, and to a match with the two layout fixes in its journal entry.
