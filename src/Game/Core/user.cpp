#include "user.h"
#include <stddef.h>

class CZone
{
public:
    GxtChar *GetTranslatedName();
};

class CHud
{
public:
    static int32 m_ZoneState;
    static GxtChar *m_pLastZoneName;
    static void SetZoneName(GxtChar *pZoneName, bool8 forced);
    static void SetVehicleName(GxtChar *pVehName);
};

class CText
{
public:
    GxtChar *Get(const char *key);
};

extern CText TheText;

class CVehicleModelInfo
{
public:
    char m_pad[0x32];
    char m_gameName[1];
};

class CModelInfo
{
public:
    static CVehicleModelInfo *ms_modelInfoPtrs[];
};

class CVehicle
{
public:
    char m_pad[0x22];
    int16 m_modelIndex;
};

CPlaceName::CPlaceName()
{
    pNavZone = NULL;
    Timer = 0;
}

void CPlaceName::Init()
{
    pNavZone = NULL;
    Timer = 0;
}

void CPlaceName::ProcessAfterFrontEndShutDown()
{
    CHud::m_ZoneState = 0;
    CHud::m_pLastZoneName = NULL;
    Timer = 250;
}

void CPlaceName::Display()
{
    // the original's bug: with no zone this passes an uninitialised pointer on, which Android fixed
    GxtChar *DisplayName;
    if (pNavZone)
        DisplayName = pNavZone->GetTranslatedName();
    CHud::SetZoneName(DisplayName, false);
}

CCurrentVehicle::CCurrentVehicle()
{
    pCurrentVehicle = NULL;
}

void CCurrentVehicle::Init()
{
    pCurrentVehicle = NULL;
}

void CCurrentVehicle::Display()
{
    if (pCurrentVehicle)
    {
        const char *AsciiDisplayName = CModelInfo::ms_modelInfoPtrs[pCurrentVehicle->m_modelIndex]->m_gameName;
        GxtChar *DisplayName = TheText.Get(AsciiDisplayName);
        CHud::SetVehicleName(DisplayName);
    }
    else
        CHud::SetVehicleName(NULL);
}

void CUserDisplay::Init()
{
    PlaceName.Init();
    OnscnTimer.Init();
    CurrentVehicle.Init();
}

void CUserDisplay::Process()
{
    PlaceName.Process();
    OnscnTimer.Process();
    CurrentVehicle.Process();
}
