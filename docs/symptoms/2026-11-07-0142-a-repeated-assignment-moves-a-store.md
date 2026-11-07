# A repeated assignment moves a store

Family: order

**Symptom:** a run of stores of one constant to a struct comes out of order, with one field written later than the source
writes it, and one field never written. `CScriptedEffectPair::Flush` (`6f9e40`) stores -1 at `+0`, `+4`, `+0xc`, `+0x10`,
`+8`, `+0x14`, `+0x1c`: Android's order (`m_iEffect1`, `m_iWaitingTask1`, `m_iPartnerTask1`, `m_iPartnerUseMode1`,
`m_iEffect2`, `m_iWaitingTask2`, `m_iPartnerUseMode2`) puts `+8` third, and `+0x18`, `m_iPartnerTask2`, is never reset.

**Try:** a copy and paste bug: the same field assigned twice, the second time where the missing one belongs. `cl` drops the
first store as dead and keeps the second where it is. Writing all eight with `m_iPartnerTask1 = -1` again between
`m_iEffect2` and `m_iWaitingTask2` matched `Flush`, the constructor at `6fa770` that inlines it, and
`CScriptedEffectPairs::Flush` (`6f9eb0`), which inlines it four times.
