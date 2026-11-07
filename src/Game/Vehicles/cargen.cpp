#include <string.h>
#include "cargen.h"
#include "Heli.h"
#include "Vehicle.h"
#include "../Animation/CutsceneMgr.h"
#include "../Collision/ColModel.h"
#include "../Core/Camera.h"
#include "../Core/Game.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Renderer/Occlusion.h"

class CTrain;

// Partial: only the one member read here. Android has no replay, so 1 is just what this binary compares with
class CReplay
{
public:
    static uint8 Mode;
};

void CSpecialPlateHandler::Init()
{
    m_nSpecialPlates = 0;

    for (int32 i = 0; i < 15; i++)
    {
        m_aSpecialPlates[i].nCarIndex = -1;
        m_aSpecialPlates[i].szNumPlate[0] = '\0';
    }
}

int32 CSpecialPlateHandler::Find(int32 nIndex, char *str)
{
    str[0] = '\0';
    if (IsEmpty())
        return -1;

    for (int32 i = 0; i < 15; i++)
    {
        if (m_aSpecialPlates[i].nCarIndex == nIndex)
        {
            strcpy(str, m_aSpecialPlates[i].szNumPlate);
            return i;
        }
    }

    return -1;
}

void CSpecialPlateHandler::Add(int32 nCarIndex, char *szNumPlate)
{
    if (m_nSpecialPlates == 15)
        return;

    m_aSpecialPlates[m_nSpecialPlates].nCarIndex = nCarIndex;
    strcpy(m_aSpecialPlates[m_nSpecialPlates].szNumPlate, szNumPlate);
    m_nSpecialPlates++;
}

void CSpecialPlateHandler::Remove(int32 nIndex)
{
    if (nIndex < 0)
        return;

    if (m_nSpecialPlates == 0)
        return;

    m_aSpecialPlates[nIndex].nCarIndex = -1;
    m_aSpecialPlates[nIndex].szNumPlate[0] = '\0';
    if (nIndex < m_nSpecialPlates - 1)
    {
        m_aSpecialPlates[nIndex] = m_aSpecialPlates[m_nSpecialPlates - 1];
    }
    m_nSpecialPlates--;
}

void CCarGenerator::SwitchOff()
{
    GenerateCount = 0;
}

void CCarGenerator::SwitchOn()
{
    GenerateCount = 0xffff;
    NextGen = CalcNextGen();
}

UInt32 CCarGenerator::CalcNextGen()
{
    return CTimer::GetTimeInMilliseconds() + 4;
}

void CCarGenerator::Process()
{
    CVehicle *pVehicle;

    if (LatestCarID == -1)
    {
        if (CTheCarGenerators::GenerateEvenIfPlayerIsCloseCounter > 0 || CTimer::GetTimeInMilliseconds() >= NextGen)
        {
            if (GenerateCount > 0)
            {
                if (CheckIfWithinRangeOfAnyPlayers())
                    DoInternalProcessing();
            }
        }
    }

    if (LatestCarID == -1)
        return;

    pVehicle = CPools::GetVehiclePool().GetAt(LatestCarID);
    if (pVehicle)
    {
        if (pVehicle->GetStatus() == STATUS_PLAYER)
        {
            NextGen += 60000;
            LatestCarID = -1;
            bWaitUntilFarFromPlayer = true;
            pVehicle->ExtendedRemovalRange = 0;
            if (VisibleModel < 0)
                VisibleModel = -1;
        }
    }
    else
    {
        LatestCarID = -1;
    }
}

#ifdef NONMATCHING
// One register and the order of a few loads differ: the original has the three likelihoods and MinDelay loaded before it
// stores MinDelay, and the two bits in al and dl; every order of the assignments tried puts the loads elsewhere
void CCarGenerator::Setup(const float ix, const float iy, const float iz, const float new_rot, const int visible_model,
                          const Int16 remap1_for_car, const Int16 remap2_for_car, const Bool8 high_priority,
                          const UInt8 alarm_likelihood, const UInt8 locked_likelihood, const UInt16 imin_delay,
                          const UInt16 imax_delay, const uint8 level, const Bool8 ignore_population_limit)
{
    SetX(ix);
    SetY(iy);
    SetZ(iz);

    rot = (UInt8)(new_rot * 0.71111107f); // 256 / 360, a bit under what cl folds that to: only this value is in the binary

    VisibleModel = visible_model;
    if (remap1_for_car != -1)
        car_remap1 = remap1_for_car;
    else
        car_remap1 = 0xff;
    if (remap2_for_car != -1)
        car_remap2 = remap2_for_car;
    else
        car_remap2 = 0xff;

    ChanceOfCarAlarm = alarm_likelihood;
    ChanceOfCarLocked = locked_likelihood;
    MinDelay = imin_delay;
    bIgnorePopulationLimit = ignore_population_limit;
    bPlayerHasAlreadyOwnedCar = false;
    bHighPriority = high_priority;
    MaxDelay = imax_delay;

    LatestCarID = -1;

    bWaitUntilFarFromPlayer = false;
    NextGen = CTimer::GetTimeInMilliseconds() + 1;

    GenerateCount = 0;

    m_level = level;
    m_used = true;
}

#endif

#ifdef NONMATCHING
// The original copies the col model to ecx before reading its radius, which moves the three Coords to eax, ecx and edx
// and changes the order of the arguments' setup; the rest is the same. A CBoundingBox base, GetBoundSphere and locals
// didn't give the copy
Bool8 CCarGenerator::CheckForBlockage(int32 CarModel)
{
    float BoundingRadius;
    CEntity *collidingObjs[8];
    CBaseModelInfo *pBaseModelInfo = CModelInfo::GetModelInfo(CarModel);

    if (pBaseModelInfo->HasColModel())
    {
        CColModel &colModel = pBaseModelInfo->GetColModel();
        BoundingRadius = colModel.GetBoundRadius();
    }
    else
    {
        BoundingRadius = 2.0f;
    }

    Int16 Num;

    CWorld::FindObjectsKindaColliding(CVector(GetX(), GetY(), GetZ()), BoundingRadius, true, &Num, 8, collidingObjs,
                                      false, true, true, false, false);

    for (int32 i = 0; i < Num; i++)
    {
        CColModel &colModel2 = CModelInfo::GetModelInfo(collidingObjs[i]->GetModelIndex())->GetColModel();

        if (pBaseModelInfo->HasColModel())
        {
            CColModel &colModel = CModelInfo::GetModelInfo(CarModel)->GetColModel();
            if (GetZ() + colModel.GetBoundBoxMin().z <
                    collidingObjs[i]->GetPosition().z + colModel2.GetBoundBoxMax().z + 1.0f &&
                GetZ() + colModel.GetBoundBoxMax().z >
                    collidingObjs[i]->GetPosition().z + colModel2.GetBoundBoxMin().z - 1.0f)
            {
                bWaitUntilFarFromPlayer = true;
                return true;
            }
        }
        else
        {
            if (GetZ() - 1.0f < collidingObjs[i]->GetPosition().z + colModel2.GetBoundBoxMax().z + 1.0f &&
                GetZ() + 1.0f > collidingObjs[i]->GetPosition().z + colModel2.GetBoundBoxMin().z - 1.0f)
            {
                bWaitUntilFarFromPlayer = true;
                return true;
            }
        }
    }

    return false;
}

#endif

#ifdef NONMATCHING
// One fild comes two instructions earlier in the original, building the CVector for IsPositionOccluded. An inline for
// the three coordinates made it worse
Bool8 CCarGenerator::CheckIfWithinRangeOfAnyPlayers()
{
    float XDiff, YDiff, ZDiff;
    float Distance, DotProd;
    const CVector &PlayerPos = FindPlayerCentreOfWorld(CWorld::PlayerInFocus);
    bool IsBoatVisible = false;

    XDiff = PlayerPos.x - GetX();
    YDiff = PlayerPos.y - GetY();
    ZDiff = PlayerPos.z - GetZ();

    if (CMaths::Abs(ZDiff) > 50.0f)
        return false;

    Distance = CMaths::Sqrt(XDiff * XDiff + YDiff * YDiff);

    if (VisibleModel > 0 &&
        ((CVehicleModelInfo *)CModelInfo::GetModelInfo(VisibleModel))->GetVehicleClass() == VEHICLE_TYPE_BOAT &&
        Distance < 240.0f * TheCamera.GenerationDistMultiplier &&
        TheCamera.IsSphereVisible(CVector(GetX(), GetY(), GetZ()), 0.0f) &&
        !COcclusion::IsPositionOccluded(CVector(GetX(), GetY(), GetZ()), 0.0f))
    {
        IsBoatVisible = true;
    }

    if (!(Distance < 160.0f * TheCamera.GenerationDistMultiplier || IsBoatVisible))
    {
        if (bWaitUntilFarFromPlayer)
        {
            bWaitUntilFarFromPlayer = false;
        }

        return false;
    }

    if (CTheCarGenerators::GenerateEvenIfPlayerIsCloseCounter)
        return true;

    if (bWaitUntilFarFromPlayer)
        return false;

    float z = GetZ();
    if (!(z >= 950.0f && CGame::currArea == AREA_MAIN_MAP) && !(z < 950.0f && CGame::currArea != AREA_MAIN_MAP))
    {
        if (Distance < 160.0f * TheCamera.GenerationDistMultiplier - 20.0f && !bHighPriority)
            return false;

        const CVector &PlayerSpeed = FindPlayerSpeed(-1);

        DotProd = XDiff * PlayerSpeed.x + YDiff * PlayerSpeed.y;

        if (DotProd > 0.0f)
            return false;

        return true;
    }

    return false;
}

#endif

void CTheCarGenerators::Process()
{
    if (FindPlayerTrain(-1) || CCutsceneMgr::IsCutsceneProcessing() || CReplay::Mode == 1)
        return;

    Int32 i;

    ProcessCounter++;
    if (ProcessCounter == 4)
        ProcessCounter = 0;

    for (i = ProcessCounter; i < 500; i += 4)
    {
        if (CarGeneratorArray[i].m_used)
        {
            CarGeneratorArray[i].Process();
        }
    }

    if (GenerateEvenIfPlayerIsCloseCounter > 0)
    {
        GenerateEvenIfPlayerIsCloseCounter--;
    }
}

Int32 CTheCarGenerators::CreateCarGenerator(const float x, const float y, const float z, const float rot,
                                            const int VisMod, const Int16 car_rmap1, const Int16 car_rmap2,
                                            const Bool8 high_priority, const UInt8 chance_of_alarm,
                                            const UInt8 chance_of_locked, const UInt16 imin_delay,
                                            const UInt16 imax_delay, const uint8 level,
                                            const Bool8 ignore_population_limit)
{
    if (VisMod != -1 && (VisMod < 400 || VisMod > 630))
        return -1;

    int32 i;

    for (i = 0; i < 500; i++)
    {
        if (!CarGeneratorArray[i].m_used)
        {
            CarGeneratorArray[i].Setup(x, y, z, rot, VisMod, car_rmap1, car_rmap2, high_priority, chance_of_alarm,
                                       chance_of_locked, imin_delay, imax_delay, level, ignore_population_limit);
            NumOfCarGenerators++;
            return i;
        }
    }

    return -1;
}

void CTheCarGenerators::RemoveCarGenerators(uint8 level)
{
    for (int32 i = 0; i < 500; i++)
    {
        if (CarGeneratorArray[i].m_level == level)
        {
            CarGeneratorArray[i].m_used = false;
            CarGeneratorArray[i].m_level = 0;
            NumOfCarGenerators--;
        }
    }
}

void CTheCarGenerators::Init()
{
    NumOfCarGenerators = 0;
    ProcessCounter = 0;
    GenerateEvenIfPlayerIsCloseCounter = 0;

    m_SpecialPlateHandler.Init();

    for (int32 i = 0; i < 500; i++)
    {
        CarGeneratorArray[i].m_used = false;
    }
}
