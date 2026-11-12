# A register swap can be the same variables doing something else

Family: locals

**Symptom:** a close draft differs only in which register is used where, two registers trading places across a run of
instructions, so it looks like the allocator. Of 30 drafts under 40 bytes off with register differences (al1's sweep), 23 turned out not to be allocation at all. In
`CAEPedSpeechAudioEntity::RequestPedConversation` (4e50e0) pPed1 is in ebx and pPed2 in edi on both sides, as the stores to
`s_pConversationPed1` and `2` show, and only the two `GetAllocatedVoice` calls run in the other order, so the `lea`s swap.
In `copyAtomicGeometry` (5dd100) the triangle loop walks one pointer in esi on both sides (C2's `tv271` in the log) and
reaches the other as walked + difference, but the original walks `pGeometry`'s array and ours the new geometry's. In
`_rwD3D9Im2DRenderOpen` (7fb480) the ecx/edx swap on two vtable loads comes with a different branch target at the end.

**Try:** before reading the allocator log, find a store or a call argument that names each variable on both sides and
check that the variable really has another register. If it has the same one, the log won't help: look at the call order
(`order`), the loop's induction variable (`loops`) or the block layout (`flow`) instead. Where the variables do swap,
the log's `prio` says how far apart the two ranges are (#2036).
