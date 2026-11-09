# CDoor's constructor is a memset: an array of doors becomes one rep stosd

Family: classes

**Symptom:** a constructor clears its CDoor members with `xor eax, eax; lea edi, [esi+Door]; mov ecx, 24h; rep stosd`
(six doors, 0x90 bytes) or `mov ecx, 6` (one door), in member order, before the class's own body. Android's `CDoor()`
sets each member to 0 and gives eight stores per door in a loop; a memset or a dword loop in the body gives the bytes but
in the wrong place once another member's constructor runs between them (CAutomobile's BouncingPanels).

**Try:** `CDoor() { memset(this, 0, sizeof(CDoor)); }` in door.h. cl merges the six inlined memsets of `Door[6]` into one
`rep stosd`. With it CTrain's (6f6030) and CBoat's (6f2940) constructors match without their FAKEMATCH loop/memset
(#851, #902), and CAutomobile's (6b0a90, #273) matched with Android's `CBouncingPanel() { m_nComponentIndex = -1; }`
too.
