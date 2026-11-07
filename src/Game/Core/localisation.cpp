#include "localisation.h"

// partial: unk_ba67cc is 0x84 past FrontEndMenuManager
class CMenuManager
{
public:
    uint8 _pad00[0x84];
    int8 m_PrefsLanguage;  // 0x84
};

extern CMenuManager FrontEndMenuManager;

bool8 CLocalisation::frenchGame;
bool8 CLocalisation::germanGame;
bool8 CLocalisation::nastyGame;

void CLocalisation::Initialise()
{
    nastyGame = true;
    germanGame = false;
    frenchGame = false;
}

void CLocalisation::SetNormalGame()
{
    nastyGame = true;
    frenchGame = false;
    germanGame = false;
}

void CLocalisation::SetFrenchGame()
{
    frenchGame = true;
    germanGame = false;
    nastyGame = true;
}

void CLocalisation::SetGermanGame()
{
    germanGame = true;
    frenchGame = false;
    nastyGame = false;
}

// The getters return their flags as 0 or 1 (the bool8 is compared with 0)
bool8 CLocalisation::GermanGame()
{
    return germanGame != false;
}

bool8 CLocalisation::FrenchGame()
{
    return frenchGame != false;
}

bool8 CLocalisation::Metric()
{
    return FrontEndMenuManager.m_PrefsLanguage != 0;
}

bool8 CLocalisation::Blood()
{
    return true;
}

bool8 CLocalisation::Porn()
{
    return true;
}

bool8 CLocalisation::ScreamsFromKills()
{
    return !germanGame;
}

bool8 CLocalisation::Prostitutes()
{
    return true;
}

// unlike the rest, this one's true here whatever nastyGame is
bool8 CLocalisation::KickingWhenDown()
{
    return true;
}

bool8 CLocalisation::ShootLimbs()
{
    return nastyGame != false;
}

bool8 CLocalisation::KnockDownPeds()
{
    return nastyGame != false;
}

bool8 CLocalisation::KillFrenzy()
{
    return nastyGame != false;
}

bool8 CLocalisation::StealFromDeadPed()
{
    return nastyGame != false;
}

bool8 CLocalisation::KillPeds()
{
    return nastyGame != false;
}

bool8 CLocalisation::PedsOnFire()
{
    return nastyGame != false;
}
