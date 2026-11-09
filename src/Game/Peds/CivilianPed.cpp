#include "CivilianPed.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (8509c0-850a60, #383)
#include "../Vehicles/handlingMgr.h"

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
