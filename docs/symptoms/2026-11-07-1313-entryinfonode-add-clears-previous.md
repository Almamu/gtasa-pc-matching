# CEntryInfoNode::Add clears m_pPrevious on PC

Family: game

**Symptom:** after `new CEntryInfoNode(...)` and `Add(m_listEntryInfo)`, the original stores `m_pPrevious = NULL` after the
`new`'s null check (`[eax + 0xc]` once both arms have joined), and its constructor stores the sector, then the list,
then the node. Android's constructor stores list, node, sector and `m_pPrevious`.

**Try:** `CEntryInfoNode::Add` starting with `m_pPrevious = NULL`, like `CPtrNodeDoubleLink::Add`, and the constructor in
the order sector, list, node (`src/Game/Core/EntryInfoNode.h`): `CPhysical::RemoveAndAdd` (542560) and `CPhysical::Add`
(544a30) matched. In both, PC's switch on the entity type has no `default`, and `RemoveAndAdd` doesn't test the list
before adding a node to it.
