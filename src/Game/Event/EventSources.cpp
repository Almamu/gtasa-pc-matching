#include "EventSources.h"
#include "Events.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"

// Who the event's source is to the ped it acts on: a ped threatening it, a friendly ped, any other player
// (IsPlayer's 1 is EVENT_SOURCE_PLAYER), or EVENT_SOURCE_UNDEFINED for any other ped or no ped at all
int CEventSource::ComputeEventSourceType(const CEvent &event, const CPed &pedActedOnByEvent)
{
    int iEventSourceType = EVENT_SOURCE_UNDEFINED;
    CEntity *pSource = event.GetSourceEntity();
    if (pSource && pSource->GetIsTypePed())
    {
        CPed *pSourcePed = (CPed *)pSource;
        CPedIntelligence *pPedIntelligence = pedActedOnByEvent.GetPedIntelligence();
        if (pPedIntelligence->IsThreatenedBy(*pSourcePed))
            iEventSourceType = EVENT_SOURCE_THREAT;
        else if (pPedIntelligence->IsFriendlyWith(*pSourcePed))
            iEventSourceType = EVENT_SOURCE_FRIEND;
        else if (pSourcePed->IsPlayer())
            iEventSourceType = EVENT_SOURCE_PLAYER;
    }
    // FAKEMATCH (#1751): the store isn't needed; it keeps the 0 in ebx for the no-player end
    else
        iEventSourceType = EVENT_SOURCE_UNDEFINED;
    return iEventSourceType;
}
