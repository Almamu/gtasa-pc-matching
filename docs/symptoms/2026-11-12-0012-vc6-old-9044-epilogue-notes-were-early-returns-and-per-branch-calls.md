# Under VC6, old "9044 epilogue" drafts want an early return or a call in each branch

Family: flow

**Symptom:** a RenderWare draft whose comment blames the 9044 compiler's epilogues or register order is a few bytes off
under VC6: two loads of `RwEngineInstance` and a module's `globalsOffset` swap registers (`lea esi, [eax + edx]`
against `[edx + eax]`), or a tail call's loads come in the other order.

**Try:** the shape of the code around it. `RwResourcesSetArenaSize` (8080c0) matched with the not-yet-open case as an
early `return TRUE;` instead of an if/else; `TriStripJoin` (75a660) with `RwFreeListFree` in both branches of the last
if (`stripPtr = stripPtr->next; RwFreeListFree(..., tempStrip);` / `tempStrip2->next = ...; RwFreeListFree(...)`)
instead of once after it; `RpWorldCreate` (74f760) with `memset(worldSector->texCoords, 0, sizeof(...))` instead of a
loop (the original's `rep stosd` count then loads where it does). `_rpTriStripGetStrip` (75d240) wanted the index
first in its inlined helpers' tests (`index != polygon1->vertIndex[i]`) for `cmp si, dx`.
