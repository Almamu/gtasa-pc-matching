#include "ObjectData.h"
#include "Object.h"
#include "../Collision/ColModel.h"
#include "../Core/FileLoader.h"
#include "../Core/FileMgr.h"
#include "../Effects/fxManager.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"

#include <stdio.h>
#include <string.h>

extern float gravity;

CObjectInfo CObjectData::ms_aObjectInfo[160];

void CObjectData::SetObjectData(int32 nModelIndex, CObject &obj)
{
    int16 nIndex = CModelInfo::GetModelInfo(nModelIndex)->GetDynamicIndex();

    if (nIndex != -1)
    {
        CObjectInfo *pInfo = &ms_aObjectInfo[nIndex];
        obj.m_pObjectInfo = pInfo;

        obj.SetMass(pInfo->m_fMass);
        obj.SetTurnMass(pInfo->m_fTurnMass);
        obj.SetAirResistance(pInfo->m_fAirResistance);
        obj.SetElasticity(pInfo->m_fElasticity);
        obj.SetBuoyancyConstant(pInfo->m_fBuoyancyConstant);
        obj.SetDamageEffect(pInfo->m_nCollisionDamageEffect);

        if (pInfo->m_fMass >= 99998.0f)
        {
            obj.m_nPhysicalFlags.bInfiniteMass = true;
            obj.m_nPhysicalFlags.bInfiniteMassFixed = true;
            obj.m_nPhysicalFlags.bDoGravity = false;

            if (pInfo->m_nCollisionDamageEffect == 0)
                obj.SetIgnoresExplosions(true);
        }

        uint8 nCollisionSpecial = pInfo->m_nCollisionSpecial;
        if (nCollisionSpecial == 6)
        {
            obj.m_nPhysicalFlags.bDoorPhysics = true;
            obj.m_nObjectFlags.bWasDoorLocked = false;
            obj.m_nObjectFlags.bDoorOpenedEnough = false;
        }
        else if (nCollisionSpecial == 7)
        {
            obj.m_nPhysicalFlags.bDoorPhysics = true;
            obj.m_nPhysicalFlags.bInfiniteMass = true;
            obj.m_nPhysicalFlags.bInfiniteMassFixed = true;
            obj.m_nObjectFlags.bWasDoorLocked = true;
            obj.m_nObjectFlags.bDoorOpenedEnough = false;
        }
        else if (nCollisionSpecial == 8)
        {
            obj.m_nPhysicalFlags.bHangingPhysics = true;
            obj.SetCentreOfMass(0.0f, 0.0f,
                                CModelInfo::GetModelInfo(nModelIndex)->GetColModel().GetBoundBoxMin().z * 0.8f);
        }
        else if (nCollisionSpecial == 9)
        {
            obj.m_nPhysicalFlags.bPoolBallPhysics = true;
            obj.m_nPhysicalFlags.bDoGravity = false;
        }
    }
    else
    {
        obj.m_pObjectInfo = &ms_aObjectInfo[0];
        obj.SetMass(99999.0f);
        obj.SetTurnMass(99999.0f);
        obj.m_nPhysicalFlags.bInfiniteMass = true;
        obj.m_nPhysicalFlags.bInfiniteMassFixed = true;
        obj.m_nPhysicalFlags.bDoGravity = false;
        obj.SetIgnoresExplosions(true);
    }
}

void CObjectData::Initialise(char *pFilename, bool bReload)
{
    UInt32 loop;
    bool bFound;

    ms_aObjectInfo[0].m_fMass = 99999.0f;
    ms_aObjectInfo[0].m_fTurnMass = 99999.0f;
    ms_aObjectInfo[0].m_fAirResistance = 0.99f;
    ms_aObjectInfo[0].m_fElasticity = 0.1f;
    ms_aObjectInfo[0].m_fBuoyancyConstant = 99999.0f * 0.008f * (100.0f / 50.0f);
    ms_aObjectInfo[0].m_fUprootLimit = 0.0f;
    ms_aObjectInfo[0].m_fCollisionDamageMultiplier = 1.0f;
    ms_aObjectInfo[0].m_nCollisionDamageEffect = 0;
    ms_aObjectInfo[0].m_nCollisionSpecial = 0;
    ms_aObjectInfo[0].m_CamAvoidThis = 2;

    ms_aObjectInfo[1] = ms_aObjectInfo[0];
    ms_aObjectInfo[1].m_CamAvoidThis = 0;

    ms_aObjectInfo[2] = ms_aObjectInfo[0];
    ms_aObjectInfo[2].m_nCollisionSpecial = 4;

    ms_aObjectInfo[3] = ms_aObjectInfo[0];
    ms_aObjectInfo[3].m_nCollisionSpecial = 4;
    ms_aObjectInfo[3].m_CamAvoidThis = 0;

    ms_aObjectInfo[4] = ms_aObjectInfo[0];
    ms_aObjectInfo[4].m_nCollisionSpecial = 5;

    int32 fid;
    char *pLine;

    CFileMgr::SetDir("");
    fid = CFileMgr::OpenFile(pFilename, "rb");

    int32 nObjectIndex = 5;

    for (pLine = CFileLoader::LoadLine(fid); pLine; pLine = CFileLoader::LoadLine(fid))
    {
        if (*pLine == ';' || *pLine == '\0')
            continue;

        if (*pLine == '*')
            break;
        memset(&ms_aObjectInfo[nObjectIndex], 0, sizeof(CObjectInfo));

        char name[256];
        char fxName[256];
        int32 fxMode;
        int32 causesExplosion;
        float fPercentSubmerged;
        UInt32 Num1, Num2, CamAvoid;

        sscanf(pLine, "%s %f %f %f %f %f %f %f %d %d %d %d %d %f %f %f %s %f %f %f %f %f %d %d", name,
               &ms_aObjectInfo[nObjectIndex].m_fMass, &ms_aObjectInfo[nObjectIndex].m_fTurnMass,
               &ms_aObjectInfo[nObjectIndex].m_fAirResistance, &ms_aObjectInfo[nObjectIndex].m_fElasticity,
               &fPercentSubmerged, &ms_aObjectInfo[nObjectIndex].m_fUprootLimit,
               &ms_aObjectInfo[nObjectIndex].m_fCollisionDamageMultiplier, &Num1, &Num2, &CamAvoid, &causesExplosion,
               &fxMode, &ms_aObjectInfo[nObjectIndex].m_fxOffset.x, &ms_aObjectInfo[nObjectIndex].m_fxOffset.y,
               &ms_aObjectInfo[nObjectIndex].m_fxOffset.z, fxName, &ms_aObjectInfo[nObjectIndex].m_smashMult,
               &ms_aObjectInfo[nObjectIndex].m_breakVelX, &ms_aObjectInfo[nObjectIndex].m_breakVelY,
               &ms_aObjectInfo[nObjectIndex].m_breakVelZ, &ms_aObjectInfo[nObjectIndex].m_breakVelRand,
               &ms_aObjectInfo[nObjectIndex].m_gunBreakMode, &ms_aObjectInfo[nObjectIndex].m_produceSparks);

        ms_aObjectInfo[nObjectIndex].m_pFxSysBP = NULL;
        ms_aObjectInfo[nObjectIndex].m_fxMode = fxMode;
        if (fxMode > 0)
            ms_aObjectInfo[nObjectIndex].m_pFxSysBP = g_fxMan.FindFxSystemBP(fxName);

        ms_aObjectInfo[nObjectIndex].m_fBuoyancyConstant =
            ms_aObjectInfo[nObjectIndex].m_fMass * (100.0f / fPercentSubmerged) * gravity;
        ms_aObjectInfo[nObjectIndex].m_nCollisionDamageEffect = Num1;
        ms_aObjectInfo[nObjectIndex].m_nCollisionSpecial = Num2;
        ms_aObjectInfo[nObjectIndex].m_CamAvoidThis = CamAvoid;
        ms_aObjectInfo[nObjectIndex].m_causesExplosion = causesExplosion;

        CBaseModelInfo *pModelInfo = CModelInfo::GetModelInfo(name, NULL);
        if (pModelInfo)
        {
            if (ms_aObjectInfo[nObjectIndex].m_fMass == ms_aObjectInfo[0].m_fMass &&
                ms_aObjectInfo[nObjectIndex].m_fCollisionDamageMultiplier ==
                    ms_aObjectInfo[0].m_fCollisionDamageMultiplier &&
                ms_aObjectInfo[nObjectIndex].m_nCollisionDamageEffect == ms_aObjectInfo[0].m_nCollisionDamageEffect &&
                (ms_aObjectInfo[nObjectIndex].m_nCollisionSpecial == ms_aObjectInfo[0].m_nCollisionSpecial ||
                 ms_aObjectInfo[nObjectIndex].m_nCollisionSpecial == ms_aObjectInfo[2].m_nCollisionSpecial))
            {
                if (ms_aObjectInfo[nObjectIndex].m_nCollisionSpecial == ms_aObjectInfo[0].m_nCollisionSpecial)
                {
                    if (ms_aObjectInfo[nObjectIndex].m_CamAvoidThis == 0)
                        pModelInfo->SetDynamicIndex(1);
                    else
                        pModelInfo->SetDynamicIndex(0);
                }
                else
                {
                    if (ms_aObjectInfo[nObjectIndex].m_CamAvoidThis == 0)
                        pModelInfo->SetDynamicIndex(3);
                    else
                        pModelInfo->SetDynamicIndex(2);
                }
            }
            else
            {
                bFound = false;
                loop = 0;
                while (loop < nObjectIndex && !bFound)
                {
                    if ((ms_aObjectInfo[nObjectIndex].m_fMass == ms_aObjectInfo[loop].m_fMass) &&
                        (ms_aObjectInfo[nObjectIndex].m_fTurnMass == ms_aObjectInfo[loop].m_fTurnMass) &&
                        (ms_aObjectInfo[nObjectIndex].m_fAirResistance == ms_aObjectInfo[loop].m_fAirResistance) &&
                        (ms_aObjectInfo[nObjectIndex].m_fElasticity == ms_aObjectInfo[loop].m_fElasticity) &&
                        (ms_aObjectInfo[nObjectIndex].m_fBuoyancyConstant ==
                         ms_aObjectInfo[loop].m_fBuoyancyConstant) &&
                        (ms_aObjectInfo[nObjectIndex].m_fUprootLimit == ms_aObjectInfo[loop].m_fUprootLimit) &&
                        (ms_aObjectInfo[nObjectIndex].m_fCollisionDamageMultiplier ==
                         ms_aObjectInfo[loop].m_fCollisionDamageMultiplier) &&
                        (ms_aObjectInfo[nObjectIndex].m_nCollisionDamageEffect ==
                         ms_aObjectInfo[loop].m_nCollisionDamageEffect) &&
                        (ms_aObjectInfo[nObjectIndex].m_nCollisionSpecial ==
                         ms_aObjectInfo[loop].m_nCollisionSpecial) &&
                        (ms_aObjectInfo[nObjectIndex].m_CamAvoidThis == ms_aObjectInfo[loop].m_CamAvoidThis) &&
                        (ms_aObjectInfo[nObjectIndex].m_causesExplosion == ms_aObjectInfo[loop].m_causesExplosion) &&
                        (ms_aObjectInfo[nObjectIndex].m_fxMode == ms_aObjectInfo[loop].m_fxMode) &&
                        (ms_aObjectInfo[nObjectIndex].m_fxOffset.x == ms_aObjectInfo[loop].m_fxOffset.x) &&
                        (ms_aObjectInfo[nObjectIndex].m_fxOffset.y == ms_aObjectInfo[loop].m_fxOffset.y) &&
                        (ms_aObjectInfo[nObjectIndex].m_fxOffset.z == ms_aObjectInfo[loop].m_fxOffset.z) &&
                        (ms_aObjectInfo[nObjectIndex].m_pFxSysBP == ms_aObjectInfo[loop].m_pFxSysBP) &&
                        (ms_aObjectInfo[nObjectIndex].m_smashMult == ms_aObjectInfo[loop].m_smashMult) &&
                        (ms_aObjectInfo[nObjectIndex].m_breakVelX == ms_aObjectInfo[loop].m_breakVelX) &&
                        (ms_aObjectInfo[nObjectIndex].m_breakVelY == ms_aObjectInfo[loop].m_breakVelY) &&
                        (ms_aObjectInfo[nObjectIndex].m_breakVelZ == ms_aObjectInfo[loop].m_breakVelZ) &&
                        (ms_aObjectInfo[nObjectIndex].m_breakVelRand == ms_aObjectInfo[loop].m_breakVelRand) &&
                        (ms_aObjectInfo[nObjectIndex].m_gunBreakMode == ms_aObjectInfo[loop].m_gunBreakMode) &&
                        (ms_aObjectInfo[nObjectIndex].m_produceSparks == ms_aObjectInfo[loop].m_produceSparks))
                    {
                        bFound = true;
                        pModelInfo->SetDynamicIndex(loop);
                    }
                    else
                        loop++;
                }

                if (!bFound)
                {
                    pModelInfo->SetDynamicIndex(nObjectIndex);
                    nObjectIndex++;
                }
            }
        }
    }

    CFileMgr::CloseFile(fid);
}
