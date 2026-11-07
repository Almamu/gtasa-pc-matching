#include "EventSources.h"
#include "Events.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"

#ifdef NONMATCHING
// The original zeroes ebx before GetSourceEntity, keeps it across the calls and returns it when the source ped is no
// player (`mov eax, ebx`), with constants for the other three ends, `push edi` only past the ped test, and a separate
// `xor eax, eax` return when there's no source ped. This, Android's form, has `return IsPlayer()` and no ebx.
// `int iEventSourceType = EVENT_SOURCE_UNDEFINED;` at the top, an else-if chain of assignments and `return
// iEventSourceType;` at the end of the ped block (with `return EVENT_SOURCE_UNDEFINED;` after it) gets the prologue,
// the shrink-wrapped `push edi` and the block order, but sends the three constants through ebx too (`mov ebx, 3`
// ... `mov eax, ebx`), and every mix of returns and assignments tried either folds the zero away or does that.
// Who the event's source is to the ped it acts on: a ped threatening it, a friendly ped, any other player
// (IsPlayer's 1 is EVENT_SOURCE_PLAYER), or EVENT_SOURCE_UNDEFINED for any other ped or no ped at all
int CEventSource::ComputeEventSourceType(const CEvent &event, const CPed &pedActedOnByEvent)
{
    CEntity *pSource = event.GetSourceEntity();
    if (pSource && pSource->GetIsTypePed())
    {
        CPed *pSourcePed = (CPed *)pSource;
        CPedIntelligence *pPedIntelligence = pedActedOnByEvent.GetPedIntelligence();
        if (pPedIntelligence->IsThreatenedBy(*pSourcePed))
            return EVENT_SOURCE_THREAT;
        if (pPedIntelligence->IsFriendlyWith(*pSourcePed))
            return EVENT_SOURCE_FRIEND;
        return pSourcePed->IsPlayer();
    }
    return EVENT_SOURCE_UNDEFINED;
}
#endif
