#include <string.h>
#include "WeaponInfo.h"
#include "../Core/Entity.h"  // as Android's (TweakFloat's: libGTASA's DWARF has the typedef from Entity.h here)
// the original's file works out Camera.h and handlingMgr.h's constants at startup (855d50-855df0, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"
#include "../Core/Stats.h"

CWeaponInfo aWeaponInfo[80];

tAnimAimOffsets CWeaponInfo::ms_aWeaponAimOffsets[21];

char *CWeaponInfo::ms_aWeaponNames[] = {
    "UNARMED",      "BRASSKNUCKLE", "GOLFCLUB",    "NIGHTSTICK",     "KNIFE",       "BASEBALLBAT",
    "SHOVEL",       "POOLCUE",      "KATANA",      "CHAINSAW",       "DILDO1",      "DILDO2",
    "VIBE1",        "VIBE2",        "FLOWERS",     "CANE",           "GRENADE",     "TEARGAS",
    "MOLOTOV",      "ROCKET",       "ROCKET_HS",   "FREEFALL_BOMB",  "PISTOL",      "PISTOL_SILENCED",
    "DESERT_EAGLE", "SHOTGUN",      "SAWNOFF",     "SPAS12",         "MICRO_UZI",   "MP5",
    "AK47",         "M4",           "TEC9",        "COUNTRYRIFLE",   "SNIPERRIFLE", "RLAUNCHER",
    "RLAUNCHER_HS", "FTHROWER",     "MINIGUN",     "SATCHEL_CHARGE", "DETONATOR",   "SPRAYCAN",
    "EXTINGUISHER", "CAMERA",       "NIGHTVISION", "INFRARED",       "PARACHUTE",   "",
    "ARMOUR",
};

void CWeaponInfo::Shutdown()
{
}

// An if chain where libGTASA has a switch (its tbb on 128): PC's compares each jump past their arm, and under cl 13 any
// switch on the four skill levels is a jump table, so PC's text isn't mobile's switch (docs/symptoms 2026-11-21-0448)
CWeaponInfo *CWeaponInfo::GetWeaponInfo(eWeaponType WeaponType, int8 nSkillLevel)
{
    // the skill levels' entries follow the standard ones: poor, pro and special for the 11 weapons from the pistol
    int16 WeaponTypeSlot = WEAPONTYPE_LAST_WEAPONTYPE;

    if (nSkillLevel == WEAPONSKILL_POOR)
        WeaponTypeSlot = WeaponType + WEAPONTYPE_LAST_WEAPONTYPE - WEAPONTYPE_PISTOL;
    else if (nSkillLevel == WEAPONSKILL_STD)
        WeaponTypeSlot = WeaponType;
    else if (nSkillLevel == WEAPONSKILL_PRO)
        WeaponTypeSlot = WeaponType + WEAPONTYPE_LAST_WEAPONTYPE - WEAPONTYPE_PISTOL + NUM_WEAPON_TYPES_WITH_SKILL;
    else if (nSkillLevel == WEAPONSKILL_SPECIAL)
        WeaponTypeSlot = WeaponType + WEAPONTYPE_LAST_WEAPONTYPE - WEAPONTYPE_PISTOL + 2 * NUM_WEAPON_TYPES_WITH_SKILL;

    return &aWeaponInfo[WeaponTypeSlot];
}

// The switch has no default, so nWeaponIndex has no value there (no weapon in the range reaches it): cl gives the undefined
// value WeaponType's argument slot, and the dead default's return reloads it (mov eax, [esp + 4]). With
// `default: nWeaponIndex = WeaponType;` cl switches on a copy in ecx and shares the else's return (40 bytes). The skill
// stats are from the pistol's (69): the TEC9 uses the micro uzi's and the country rifle the sniper rifle's
int32 CWeaponInfo::GetSkillStatIndex(eWeaponType WeaponType)
{
    if (WeaponType < WEAPONTYPE_PISTOL || WeaponType > WEAPONTYPE_TEC9)
        return -1;

    int32 nWeaponIndex;

    if (WeaponType > WEAPONTYPE_M4)
    {
        switch (WeaponType)
        {
        case WEAPONTYPE_TEC9:
            nWeaponIndex = WEAPONTYPE_MICRO_UZI - WEAPONTYPE_PISTOL;
            break;
        case WEAPONTYPE_COUNTRYRIFLE:
            nWeaponIndex = WEAPONTYPE_SNIPERRIFLE - WEAPONTYPE_PISTOL;
            break;
        }
    }
    else
        nWeaponIndex = WeaponType - WEAPONTYPE_PISTOL;

    return nWeaponIndex + WEAPONTYPE_PISTOL_SKILL;
}

eWeaponType CWeaponInfo::FindWeaponType(const char *pString)
{
    for (int32 i = 0; i <= WEAPONTYPE_ARMOUR; i++)
    {
        if (!_stricmp(pString, ms_aWeaponNames[i]))
            return (eWeaponType)i;
    }

    return WEAPONTYPE_UNARMED;
}

// 0x872CE8: 0.04f, this file's own .rdata apart from the pool of literals, whose copy elsewhere is 0x858CEC. libGTASA's
// DWARF has it as a TweakFloat of this file (no DW_AT_external) at 189, right before GetTargetHeadRange (191), as Android's
// text spells it
static TweakFloat HEAD_RANGE_MULT = 0.04f;

float CWeaponInfo::GetTargetHeadRange()
{
    return m_fWeaponRange * HEAD_RANGE_MULT * (m_SkillLevel + 2);
}

int32 CWeaponInfo::GetWeaponReloadTime()
{
    if (IsWeaponFlagSet(WEAPONINFO_RELOAD))
    {
        // the rows can't tell this `else return 1000;` from an else-less `return 1000;` and a blank line (sel)
        if (IsWeaponFlagSet(WEAPONINFO_TWIN_PISTOL))
            return 2000;
        else
            return 1000;
    }
    else if (IsWeaponFlagSet(WEAPONINFO_LONG_RELOAD))
        return 1000;
    else
    {
        // The original's DWARF has this local, as nMaxReloadSampleTime (WeaponInfo.cpp:209), in a lexical block, and one
        // inlined call per test on every other line (210, 212, 214, 216): an else-if chain storing into it, not
        // Android's returns. Its tests sit one tab deeper than the `if(` / `else if(` tests at 198:5 and 205:10
        // (210:6, 212:11), so the chain is in the block; the rows can't tell `else {` from a bare `{`
        int32 nMaxReloadSampleTime = 400;
        if (GetReloadSampleTimeA(false) + 100 > nMaxReloadSampleTime)
            nMaxReloadSampleTime = GetReloadSampleTimeA(false) + 100;
        else if (GetReloadSampleTimeA(true) + 100 > nMaxReloadSampleTime)
            nMaxReloadSampleTime = GetReloadSampleTimeA(true) + 100;
        else if (GetReloadSampleTimeB(false) + 100 > nMaxReloadSampleTime)
            nMaxReloadSampleTime = GetReloadSampleTimeB(false) + 100;
        else if (GetReloadSampleTimeB(true) + 100 > nMaxReloadSampleTime)
            nMaxReloadSampleTime = GetReloadSampleTimeB(true) + 100;

        return nMaxReloadSampleTime;
    }
}
