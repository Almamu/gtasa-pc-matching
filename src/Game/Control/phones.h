// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Animation/AnimBlendAssociation.h"
#include "../Core/dma.h"
#include "../Maths/Vector.h"

class CEntity;

typedef enum
{
    VACANT,
    OCCUPIED,
    DESTROYED,
    SCRIPT_DISABLED,
    SCRIPT_RINGING_MESSAGEONCE,
    SCRIPT_RINGING_MESSAGEREPEATEDLY,
    SCRIPT_RINGING_MESSAGEREPEATEDLY_ALREADY,
    SCRIPT_QUIET_MESSAGEONCE,
    SCRIPT_QUIET_MESSAGEREPEATEDLY,
    SCRIPT_RINGING_NOMESSAGE,
} ePhoneState;

class CPhone
{
public:
    CVector vecPosition;
    GxtChar *apMessages[6];
    UInt32 TimeStuffHappened;
    CEntity *pEntity;
    ePhoneState nState;
    bool bNearBy;
    CPhone();
    ~CPhone();
};

class CPhoneInfo
{
public:
    Int32 nNumPhones;
    Int32 nNumScriptPhones;
    CPhone ms_aPhone[50];
    CPhoneInfo();
    ~CPhoneInfo();
    void Initialise();
    void Shutdown();
    int32 FindNearestFreePhone(CVector *vecPos);
    bool PhoneAtThisPosition(CVector vecPos);
    void Update();
    Int32 GrabPhone(float CoorX, float CoorY);
    void SetPhoneMessage_Repeatedly(Int32 Index, GxtChar *pMessage1, GxtChar *pMessage2, GxtChar *pMessage3,
                                    GxtChar *pMessage4, GxtChar *pMessage5, GxtChar *pMessage6);
    void SetPhoneMessage_JustOnce(Int32 Index, GxtChar *pMessage1, GxtChar *pMessage2, GxtChar *pMessage3,
                                  GxtChar *pMessage4, GxtChar *pMessage5, GxtChar *pMessage6);
    bool HasMessageBeenDisplayed(Int32 Index);
    bool8 IsMessageBeingDisplayed(Int32 Index);
    // libGTASA's DWARF declares these (phones.h:74, :75); no libGTASA unit defines them
    bool Save();
    bool Load();
};

extern CPhoneInfo gPhoneInfo;

void PhonePickUpCB(CAnimBlendAssociation *pAnim, void *pData);
void PhonePutDownCB(CAnimBlendAssociation *pAnim, void *pData);
