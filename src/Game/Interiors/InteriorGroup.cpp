#include "InteriorGroup.h"
#include <stddef.h>

void InteriorGroup_c::Init(CEntity *pEntity, int32 groupId)
{
    for (int32 i = 0; i < 8; i++)
    {
        m_pInteriors[i] = NULL;
    }

    for (int32 i = 0; i < 16; i++)
    {
        m_pPeds[i] = NULL;
        m_pPedsToRemove[i] = NULL;
    }

    m_pEntity = pEntity;
    m_groupId = groupId;
    m_numInteriors = 0;
    m_pathsSetup = false;
    m_pedsSetup = false;

    m_lastIsVisible = m_isVisible = false;

    m_animsReferenced = false;
}
