#include "CivilianPed.h"

// Matches (try-func.py) but isn't accepted yet: it has exception funclets, and in an object that includes RenderWare's
// headers build.py's ready object gives the funclets' reference to _eh_funcinfo_5ddb70 a name from the wrong place
// (cl leaves rwplcore.h's #pragma comment records after the string table), so the link can't resolve it.
CCivilianPed::CCivilianPed(ePedType PedType, UInt32 PedModelIndex)
    : CPed(PedType)
{
    SetModelIndex(PedModelIndex);
    m_PedSpeechAudioEntity.Initialise(this);
}

CCivilianPed::~CCivilianPed()
{
}

void CCivilianPed::ProcessControl()
{
    if (CharCreatedBy == REPLAY_CHAR)
        return;
    CPed::ProcessControl();
    if (GetWasPostponed())
        return;
    if (GetPedState() == PED_DEAD)
        return;
    GetWeapon()->Update(this);
}
