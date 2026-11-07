// Partial: declarations are added as decompiled units need them.
#pragma once

#include <stddef.h>

struct ListLink
{
    ListLink *pNext;
    ListLink *pPrev;
};
typedef struct ListLink ListLink;

// The bodies are from their inlined copies (CAnimBlendClumpData, CCutsceneMgr::SetCutsceneAnim)
inline void ClearListLink(ListLink *pLink)
{
    pLink->pNext = NULL;
    pLink->pPrev = NULL;
}

inline void RemoveListLink(ListLink *pLink)
{
    if (pLink->pPrev)
        pLink->pPrev->pNext = pLink->pNext;
    if (pLink->pNext)
        pLink->pNext->pPrev = pLink->pPrev;
    ClearListLink(pLink);
}
