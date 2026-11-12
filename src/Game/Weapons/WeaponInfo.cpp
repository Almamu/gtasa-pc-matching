#include <string.h>
#include "WeaponInfo.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (855d50-855df0, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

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

CWeaponInfo *CWeaponInfo::GetWeaponInfo(eWeaponType WeaponType, int8 nSkillLevel)
{
    // the skill levels' entries follow the standard ones: poor, pro and special for the 11 weapons from the pistol
    int16 WeaponTypeSlot = WEAPONTYPE_LAST_WEAPONTYPE;

    if (nSkillLevel == WEAPONSKILL_POOR)
        WeaponTypeSlot = WeaponType + WEAPONTYPE_LAST_WEAPONTYPE - WEAPONTYPE_PISTOL;
    else if (nSkillLevel == WEAPONSKILL_STD)
        WeaponTypeSlot = WeaponType;
    else if (nSkillLevel == WEAPONSKILL_PRO)
        WeaponTypeSlot = WeaponType + WEAPONTYPE_LAST_WEAPONTYPE - WEAPONTYPE_PISTOL + 11;
    else if (nSkillLevel == WEAPONSKILL_SPECIAL)
        WeaponTypeSlot = WeaponType + WEAPONTYPE_LAST_WEAPONTYPE - WEAPONTYPE_PISTOL + 22;

    return &aWeaponInfo[WeaponTypeSlot];
}

#ifdef NONMATCHING
// The same but for the switch's default: the original switches in eax, with sub and dec, and reloads WeaponType from its
// argument slot for a return of its own (mov eax, [esp + 4]; add eax, 45h; ret), which comes after the else. This keeps a copy
// in ecx and shares the else's return. Tried: if/else chains, the switch outside the if, the test inverted around all of
// it, the local set from WeaponType first, and switching on a cast or on WeaponType - WEAPONTYPE_TEC9
// The test the positive way round, with the body inside it and `return -1` after, gives the original's blocks but for
// the default, which still jumps into the else's `add`. Only a volatile read of WeaponType in the default reloads it
// from the argument slot, and then the default is the dispatch's fall-through (31 bytes) in any case order, with its
// return inside or after the switch. Also tried (n3c2): Android's line layout (the range test positive around the rest,
// `return -1` last), the default first or as its own return, switching on a local copy with no default (9 instructions off)
// (gp3d, 2026-11-12) Statement-level batch variants (helpers/gp3d: every sink/hoist into arms, break/return, tail-merge
// in/out, `T x; x = e;` splits and joins, case splits, if/else flips, adjacent swaps, statement moves, lone-call brackets,
// 1-8 valued-locals probes), greedy, scored by nd.py: no natural change. WeaponType reassigned in the cases (7), the copy taken up front (10), every case returning (11). The only full match found leaves the default without a value and adds a dead `nWeaponIndex = WeaponType;` in the TEC9 case, so the original likely lets cl reuse the argument slot. Not kept.
int32 CWeaponInfo::GetSkillStatIndex(eWeaponType WeaponType)
{
    if (WeaponType < WEAPONTYPE_PISTOL || WeaponType > WEAPONTYPE_TEC9)
        return -1;

    int32 nWeaponIndex;

    if (WeaponType > WEAPONTYPE_M4)
    {
        switch (WeaponType)
        {
        case WEAPONTYPE_COUNTRYRIFLE:
            nWeaponIndex = 12;
            break;
        case WEAPONTYPE_TEC9:
            nWeaponIndex = 6;
            break;
        default:
            nWeaponIndex = WeaponType;
            break;
        }
    }
    else
        nWeaponIndex = WeaponType - WEAPONTYPE_PISTOL;

    // 69: the pistol's skill stat
    return nWeaponIndex + 69;
}
#endif

eWeaponType CWeaponInfo::FindWeaponType(const char *pString)
{
    for (int32 i = 0; i <= WEAPONTYPE_ARMOUR; i++)
    {
        if (!_stricmp(pString, ms_aWeaponNames[i]))
            return (eWeaponType)i;
    }

    return WEAPONTYPE_UNARMED;
}

// 0x872CE8: 0.04f, a const global apart from the pool of literals, whose copy elsewhere is 0x858CEC (a literal here would
// be folded into that one)
extern const float unk_872ce8;

float CWeaponInfo::GetTargetHeadRange()
{
    return m_fWeaponRange * unk_872ce8 * (m_SkillLevel + 2);
}

int32 CWeaponInfo::GetWeaponReloadTime()
{
    if (IsWeaponFlagSet(WEAPONINFO_RELOAD))
        return IsWeaponFlagSet(WEAPONINFO_TWIN_PISTOL) ? 2000 : 1000;

    if (IsWeaponFlagSet(WEAPONINFO_LONG_RELOAD))
        return 1000;

    Int32 Time = 400;

    if (GetReloadSampleTimeA(false) + 100 > Time)
        Time = GetReloadSampleTimeA(false) + 100;
    else if (GetReloadSampleTimeA(true) + 100 > Time)
        Time = GetReloadSampleTimeA(true) + 100;
    else if (GetReloadSampleTimeB(false) + 100 > Time)
        Time = GetReloadSampleTimeB(false) + 100;
    else if (GetReloadSampleTimeB(true) + 100 > Time)
        Time = GetReloadSampleTimeB(true) + 100;

    return Time;
}
