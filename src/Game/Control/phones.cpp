#include "phones.h"
#include "../Animation/AnimBlendAssociation.h"
#include "../Animation/AnimManager.h"
#include "../Buildings/Building.h"
#include "../Core/ModelIndices.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Peds/Ped.h"
#include "../Text/messages.h"
// for handling.cfg's units: the original's file works them out at startup after MIN_HORIZONTAL_ACCEL (84a180)
#include "../Vehicles/handlingMgr.h"

static UInt32 PhoneEnableControlsTimer;
static bool bDisplayingPhoneMessage;
static CPhone *pPhoneDisplayingMessages;
static bool bPickingUpPhone;
static CPed *pCallBackPed;

void PhonePickUpCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CPhone *pPhone = (CPhone *)pData;
    uint16 TotalPhoneMessageTime = 0;

    for (uint16 Message = 0; Message < 6; Message++)
    {
        if (pPhone->apMessages[Message])
        {
            CMessages::AddMessage(pPhone->apMessages[Message], 3000, 0, true);
            TotalPhoneMessageTime += 3000;
        }
    }

    PhoneEnableControlsTimer = CTimer::m_snTimeInMilliseconds + TotalPhoneMessageTime;
    bDisplayingPhoneMessage = true;
    pPhoneDisplayingMessages = pPhone;
    bPickingUpPhone = false;

    if (pPhone->nState == SCRIPT_RINGING_MESSAGEONCE)
    {
        pPhone->nState = SCRIPT_QUIET_MESSAGEONCE;
    }
    else
    {
        pPhone->nState = SCRIPT_QUIET_MESSAGEREPEATEDLY;
        pPhone->TimeStuffHappened = CTimer::m_snTimeInMilliseconds;
    }

    // Android calls SetMoveState here, and the original has the store itself where everything else calls it (0x5dec00)
    pCallBackPed->m_eMoveState = PEDMOVE_STILL;
    CAnimManager::BlendAnimation((RpClump *)pCallBackPed->GetRwObject(), pCallBackPed->m_motionAnimGroup, ANIM_STD_IDLE,
                                 8.0f);

    if (pAnim->GetBlendAmount() > 0.5f && pCallBackPed)
        CAnimManager::BlendAnimation((RpClump *)pCallBackPed->GetRwObject(), ANIM_STD_PED, ANIM_STD_PHONE_TALK, 8.0f);

    pCallBackPed = NULL;
}

void PhonePutDownCB(CAnimBlendAssociation *pAnim, void *pData)
{
    CPed *pPed = (CPed *)pData;

    pAnim->SetFlag(4);
    pAnim->SetBlendDelta(-1000.0f);
    CPad::GetPad(0)->EnableControlsPhones();

    if (pAnim->GetBlendAmount() > 0.5f)
        pPed->m_nPedFlags.bUpdateAnimHeading = true;

    if (pPed->GetPedState() == PED_MAKE_PHONECALL)
        pPed->SetPedState(PED_IDLE);
}

CPhoneInfo::CPhoneInfo()
{
}

CPhoneInfo::~CPhoneInfo()
{
}

CPhoneInfo gPhoneInfo;

CPhone::CPhone()
{
}

CPhone::~CPhone()
{
}

void CPhoneInfo::Initialise()
{
    CBuildingPool &BuildingPool = CPools::GetBuildingPool();
    CBuilding *pBuilding;
    Int32 i;

    bDisplayingPhoneMessage = false;
    pPhoneDisplayingMessages = NULL;
    bPickingUpPhone = false;
    pCallBackPed = NULL;

    nNumPhones = 0;
    nNumScriptPhones = 0;

    i = BuildingPool.GetSize();
    while (i--)
    {
        pBuilding = BuildingPool.GetSlot(i);
        if (pBuilding)
        {
            if (pBuilding->GetModelIndex() == MI_PHONEBOOTH1)
            {
                ms_aPhone[nNumPhones].nState = VACANT;
                ms_aPhone[nNumPhones].vecPosition = pBuilding->GetPosition();
                ms_aPhone[nNumPhones].pEntity = pBuilding;
                nNumPhones++;
            }
        }
    }
}

void CPhoneInfo::Shutdown()
{
    nNumPhones = 0;
    nNumScriptPhones = 0;
}

#ifdef NONMATCHING
// The same but for the loop's pointer: the original keeps it at vecPosition.y (edi or edx, with x at -4), and this keeps it at
// vecPosition.x. Tried a CVector local with z cleared, a CVector local with Magnitude2D, and the difference used directly
int32 CPhoneInfo::FindNearestFreePhone(CVector *vecPos)
{
    Int32 nNearestPhoneIndex = -1, i;
    float fNearest = 60.0f, fDistance;

    for (i = 0; i < nNumPhones; i++)
    {
        if (gPhoneInfo.ms_aPhone[i].nState == VACANT)
        {
            fDistance = (ms_aPhone[i].vecPosition - *vecPos).Magnitude2D();
            if (fDistance < fNearest)
            {
                nNearestPhoneIndex = i;
                fNearest = fDistance;
            }
        }
    }

    return nNearestPhoneIndex;
}
#endif

bool CPhoneInfo::PhoneAtThisPosition(CVector vecPos)
{
    Int32 i, nNearestPhoneIndex = -1;  // nNearestPhoneIndex unused
    CVector vecOffset;

    for (i = 0; i < nNumPhones; i++)
    {
        if (vecPos.x == ms_aPhone[i].vecPosition.x && vecPos.y == ms_aPhone[i].vecPosition.y)
            return true;
    }

    return false;
}

#ifdef NONMATCHING
// The same but for the loop's pointer: the original keeps it at vecPosition.y (edi or edx, with x at -4), and this keeps it at
// vecPosition.x. Tried a CVector local with z cleared, a CVector local with Magnitude2D, and the difference used directly
Int32 CPhoneInfo::GrabPhone(float CoorX, float CoorY)
{
    Int32 i, nNearestPhoneIndex = -1;
    float fNearest = 100.0f, fDistance;
    CPhone SwapPhone;

    for (i = nNumScriptPhones; i < nNumPhones; i++)
    {
        fDistance = (ms_aPhone[i].vecPosition - CVector(CoorX, CoorY, 0.0f)).Magnitude2D();
        if (fDistance < fNearest)
        {
            fNearest = fDistance;
            nNearestPhoneIndex = i;
        }
    }

    ms_aPhone[nNearestPhoneIndex].nState = SCRIPT_DISABLED;

    SwapPhone = ms_aPhone[nNumScriptPhones];
    ms_aPhone[nNumScriptPhones] = ms_aPhone[nNearestPhoneIndex];
    ms_aPhone[nNearestPhoneIndex] = SwapPhone;

    return nNumScriptPhones++;
}
#endif

void CPhoneInfo::SetPhoneMessage_Repeatedly(Int32 Index, GxtChar *pMessage1, GxtChar *pMessage2, GxtChar *pMessage3,
                                            GxtChar *pMessage4, GxtChar *pMessage5, GxtChar *pMessage6)
{
    if (pMessage1)
    {
        ms_aPhone[Index].apMessages[0] = pMessage1;
        ms_aPhone[Index].apMessages[1] = pMessage2;
        ms_aPhone[Index].apMessages[2] = pMessage3;
        ms_aPhone[Index].apMessages[3] = pMessage4;
        ms_aPhone[Index].apMessages[4] = pMessage5;
        ms_aPhone[Index].apMessages[5] = pMessage6;
        ms_aPhone[Index].nState = SCRIPT_RINGING_MESSAGEREPEATEDLY;
    }
    else
    {
        ms_aPhone[Index].nState = SCRIPT_DISABLED;
    }
}

void CPhoneInfo::SetPhoneMessage_JustOnce(Int32 Index, GxtChar *pMessage1, GxtChar *pMessage2, GxtChar *pMessage3,
                                          GxtChar *pMessage4, GxtChar *pMessage5, GxtChar *pMessage6)
{
    if (pMessage1)
    {
        ms_aPhone[Index].apMessages[0] = pMessage1;
        ms_aPhone[Index].apMessages[1] = pMessage2;
        ms_aPhone[Index].apMessages[2] = pMessage3;
        ms_aPhone[Index].apMessages[3] = pMessage4;
        ms_aPhone[Index].apMessages[4] = pMessage5;
        ms_aPhone[Index].apMessages[5] = pMessage6;
        ms_aPhone[Index].nState = SCRIPT_RINGING_MESSAGEONCE;
    }
    else
    {
        ms_aPhone[Index].nState = SCRIPT_DISABLED;
    }
}

bool CPhoneInfo::HasMessageBeenDisplayed(Int32 Index)
{
    if (!bDisplayingPhoneMessage &&
        (ms_aPhone[Index].nState == SCRIPT_RINGING_MESSAGEREPEATEDLY_ALREADY ||
         ms_aPhone[Index].nState == SCRIPT_QUIET_MESSAGEONCE || ms_aPhone[Index].nState == SCRIPT_QUIET_MESSAGEREPEATEDLY))
        return true;

    return false;
}

bool8 CPhoneInfo::IsMessageBeingDisplayed(Int32 Index)
{
    return pPhoneDisplayingMessages == &ms_aPhone[Index];
}
