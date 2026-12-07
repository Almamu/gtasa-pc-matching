# 2026-12-05: taskallocator.cpp's PedGroup.h ahead of taskallocator.h is a header it uses, so its FAKEMATCH goes (sa_modern#4426, pchC)

**Done:** the `FAKEMATCH (sa_modern#4426)` comment above taskallocator.cpp's `#include "../../Peds/PedGroup.h"` becomes a plain
comment. No code changes.

**Why:** the unit uses PedGroup.h throughout (CPedGroup, CPedGroupMembership, CPedGroupIntelligence, CPedGroups), and
Android's taskallocator.cpp includes it too, 14th. The tag was for the line's place only: ahead of taskallocator.h, so
that CPedGroupIntelligence::GetPedGroup's copy (69bb30) starts the run ahead of CTaskAllocator's inlines (69bb40 on),
as the original's does (fpc, sa_modern#3751). That place is backed by the original's own copies, and an include order of a
header the unit reads anyway is readable (CONTRIBUTING's 2026-11-24 ruling; the 12:43Z ruling of 2026-11-28 for
copies-only lines), as pchA's sa_modern#5295 and sa_modern#5296 are.

**Gates:** in the PR.
