#include "EventGroup.h"
#include "Events.h"

CEventGroup::CEventGroup(CPed *pPed)
{
    m_pPed = pPed;
    m_iNoOfEvents = 0;
    for (int i = 0; i < MAX_NUM_EVENTS; i++)
        m_events[i] = NULL;
}
