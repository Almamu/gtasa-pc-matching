#include "script.h"
#include "garages.h"
#include "pickups.h"
#include "../Buildings/Building.h"
#include "../Collision/ColModel.h"
#include "../Core/Camera.h"
#include "../Core/Entity.h"
#include "../Core/Fire.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Event/Events.h"
#include "../Maths/Maths.h"
#include "../Maths/matrix.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/PedModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/CivilianPed.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/copped.h"
#include "../Peds/population.h"
#include "../Renderer/2DEffect.h"
#include "../Renderer/specialfx.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskCarAccessories.h"
#include "../Text/messages.h"
#include "../Text/text.h"
#include "../Vehicles/Boat.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/explosion.h"
#include <string.h>

// Camera.cpp
extern bool gPlayerPedVisible;

// Android declares it in PedIntelligence.h with GetDecisionMakerTypes inline; PC calls it out of line (004684f0)
class CDecisionMakerTypes
{
public:
    enum
    {
        MAX_NUM_DECISION_MAKER_TYPES = 20,
    };
    static bool m_bIsActive[MAX_NUM_DECISION_MAKER_TYPES];
    static UInt16 ScriptReferenceIndex[MAX_NUM_DECISION_MAKER_TYPES];
    static CDecisionMakerTypes *GetDecisionMakerTypes();
};

void CTheScripts::DrawScriptSpheres()
{
    UInt32 loop;

    for (loop = 0; loop < 16; loop++)
    {
        if (ScriptSphereArray[loop].bUsed)
        {
            // COLMISSIONMARKER's red, green and blue
            C3dMarkers::PlaceMarkerSet(ScriptSphereArray[loop].UniqueId, MARKER3D_CYLINDER2,
                                       ScriptSphereArray[loop].Centre, ScriptSphereArray[loop].Radius, 255, 0, 0, 228,
                                       2048, 0.1f, 0);
        }
    }
}

#ifdef NONMATCHING
// The same instructions as the original's, but its loop padding before the second loop is a 2-byte `lea ebx, [ebx]` where
// cl emits a 6-byte one, so everything after it sits 4 bytes later here. The original's fill after its `ret` isn't padding
// (docs/symptoms/*some-of-the-original-isnt-what-cl-emits*): the bytes look rewritten after compiling.
void CTheScripts::AddToBuildingSwapArray(CBuilding *pBildng, Int32 OldModIndx, Int32 NewModIndx)
{
    Bool8 Found;
    UInt16 loop;

    if (pBildng->GetIplIndex() != 0)
        return;

    loop = 0;
    Found = FALSE;
    while (loop < 25 && !Found)
    {
        if (BuildingSwapArray[loop].pBuilding == pBildng)
            Found = TRUE;
        else
            loop++;
    }

    if (Found)
    {
        if (NewModIndx == BuildingSwapArray[loop].OldModelIndex)
        {
            BuildingSwapArray[loop].pBuilding = NULL;
            BuildingSwapArray[loop].NewModelIndex = -1;
            BuildingSwapArray[loop].OldModelIndex = -1;
        }
        else
        {
            BuildingSwapArray[loop].NewModelIndex = NewModIndx;
        }
    }
    else
    {
        loop = 0;
        while (loop < 25 && !Found)
        {
            if (BuildingSwapArray[loop].pBuilding == NULL)
                Found = TRUE;
            else
                loop++;
        }

        if (Found)
        {
            BuildingSwapArray[loop].pBuilding = pBildng;
            BuildingSwapArray[loop].NewModelIndex = NewModIndx;
            BuildingSwapArray[loop].OldModelIndex = OldModIndx;
        }
    }
}
#endif

void CTheScripts::AddToInvisibilitySwapArray(CEntity *pEnt, bool bVisible)
{
    Bool8 Found;
    UInt16 loop;

    // PC clears both before the IPL check: the original's xors come before its test
    loop = 0;
    Found = FALSE;
    if (pEnt->GetIplIndex() != 0)
        return;

    while (loop < 20 && !Found)
    {
        if (InvisibilitySettingArray[loop].pEntity == pEnt)
            Found = TRUE;
        else
            loop++;
    }

    if (Found)
    {
        if (bVisible)
            InvisibilitySettingArray[loop].pEntity = NULL;
    }
    else
    {
        if (bVisible == false)
        {
            loop = 0;
            while (loop < 20 && !Found)
            {
                if (InvisibilitySettingArray[loop].pEntity == NULL)
                    Found = TRUE;
                else
                    loop++;
            }

            if (Found)
                InvisibilitySettingArray[loop].pEntity = pEnt;
        }
    }
}

void CTheScripts::UndoBuildingSwaps()
{
    UInt16 loop;

    for (loop = 0; loop < 25; loop++)
    {
        if (BuildingSwapArray[loop].pBuilding)
        {
            BuildingSwapArray[loop].pBuilding->ReplaceWithNewModel(BuildingSwapArray[loop].OldModelIndex);
            BuildingSwapArray[loop].pBuilding = NULL;
            BuildingSwapArray[loop].NewModelIndex = -1;
            BuildingSwapArray[loop].OldModelIndex = -1;
        }
    }
}

void CTheScripts::UndoEntityInvisibilitySettings()
{
    UInt16 loop;

    for (loop = 0; loop < 20; loop++)
    {
        if (InvisibilitySettingArray[loop].pEntity)
        {
            InvisibilitySettingArray[loop].pEntity->m_nFlags.bIsVisible = true;
            InvisibilitySettingArray[loop].pEntity->m_nFlags.bUsesCollision = true;
            InvisibilitySettingArray[loop].pEntity = NULL;
        }
    }
}
// Android's, with PC's differences: 830 (DISPLAY_TEXT) has no line limit, label checks or aspect correction and stores
// the script's coordinates as they are; 845 and 897 convert with single constants; the flag of 825, 845, 854, 868 and 870
// is cleared first and set when true; 816 and 817 go through pPlayer. 825 and 854 swap through their own temporary:
// the original keeps it in another frame slot than 845's temp_float.
Int8 CRunningScript::ProcessCommands800To899(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CVehicle *pVehicle;
    CPed *pPed, *pSecondPed;
    CObject *pObj;
    CPlayerInfo *pPlayer;
    Int32 PlayerSlot;
    CPedGroup *pPedGroup;
    float NewX, NewY, NewZ;
    float MinX, MinY, MinZ;
    float MaxX, MaxY, MaxZ;
    float temp_float;
    float temp_swap;  // ours: 825's and 854's swaps
    Int16 NumberOfEnts;
    Int32 PickupIndex, ActualIndex;
    Int16 GarageIndex;
    Char GarageName[10];
    char *pString;
    Char TextLabel[10];
    CVector TempCoors;
    CVector PlayerPos;
    ePedType NewPedType;
    UInt32 NewPedOccupation;
    UInt16 Tries;
    Int32 CarPoolIndex, RandomCarIndex;
    CRGBA tempRGBA;
    float fHeading;
    float TargetRotation, RotationStep;
    float RotationDifference1, RotationDifference2;
    float XDest, YDest, ZDest;
    float XDiff, YDiff, ZDiff;
    float XIncrement, YIncrement, ZIncrement;
    float XComponent, YComponent, ZComponent;
    Int32 ModelIndex, ArrayIndex;
    Bool8 ObjectHasCollided;
    CVector BBoxVMin, BBoxVMax;
    CMatrix temp_mat;
    CVector Point1, Point2, Point3, Point4;

    switch (CurrCommand)
    {
    case 801:  // COMMAND_EXPLODE_CHAR_HEAD
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        {
            CPedDamageResponseCalculator damageResponseCalculator(NULL, 1000.0f, WEAPONTYPE_SNIPERRIFLE,
                                                                  PED_SPHERE_HEAD, false);
            CEventDamage event(NULL, CTimer::GetTimeInMilliseconds(), WEAPONTYPE_SNIPERRIFLE, PED_SPHERE_HEAD, 0, false,
                               pPed->m_nPedFlags.bInVehicle);
            if (event.AffectsPed(pPed))
                damageResponseCalculator.ComputeDamageResponse(pPed, event.GetDamageResponseData(), true);
            else
                event.GetDamageResponseData().SetDamageCalculated();
            pPed->GetPedIntelligence()->AddEvent(event, false);
        }
        return 0;
    case 803:  // COMMAND_ANCHOR_BOAT
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            ((CBoat *)pVehicle)->m_nBoatFlags.bLockedToXY = true;
        else
            ((CBoat *)pVehicle)->m_nBoatFlags.bLockedToXY = false;
        return 0;
    case 805:  // COMMAND_START_CAR_FIRE
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        TempCoors = pVehicle->GetPosition();
        ScriptParams[0] = gFireManager.StartScriptFire(TempCoors, pVehicle, 0.8f, true, 0, 1);
        StoreParameters(1);
        return 0;
    case 806:  // COMMAND_START_CHAR_FIRE
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        TempCoors = pPed->GetPosition();
        ScriptParams[0] = gFireManager.StartScriptFire(TempCoors, pPed, 0.8f, true, 0, 1);
        StoreParameters(1);
        return 0;
    case 807:  // COMMAND_GET_RANDOM_CAR_OF_TYPE_IN_AREA
        CollectParameters(5);
        CarPoolIndex = CPools::GetVehiclePool().GetSize();
        RandomCarIndex = -1;
        while (CarPoolIndex-- && RandomCarIndex == -1)
        {
            pVehicle = CPools::GetVehiclePool().GetSlot(CarPoolIndex);
            if (pVehicle)
            {
                if (pVehicle->GetVehicleAppearance() == APR_CAR || pVehicle->GetVehicleAppearance() == APR_BIKE)
                {
                    if (!pVehicle->GetIsLawEnforcer())
                    {
                        if ((pVehicle->GetModelIndex() == ScriptParams[4] || ScriptParams[4] < 0) &&
                            pVehicle->CanBeDeleted())
                        {
                            if (pVehicle->IsWithinArea(*(float *)&ScriptParams[0], *(float *)&ScriptParams[1],
                                                       *(float *)&ScriptParams[2], *(float *)&ScriptParams[3]))
                            {
                                RandomCarIndex = CPools::GetVehiclePool().GetIndex(pVehicle);
                                pVehicle->SetVehicleCreatedBy(MISSION_VEHICLE);
                                if (IsThisAMissionScript)
                                    CTheScripts::MissionCleanUp.AddEntityToList(RandomCarIndex, CLEANUP_CAR);
                            }
                        }
                    }
                }
            }
        }
        ScriptParams[0] = RandomCarIndex;
        StoreParameters(1);
        return 0;
    case 809:  // COMMAND_HAS_RESPRAY_HAPPENED
        return 0;
    case 810:  // COMMAND_SET_CAMERA_ZOOM
        CollectParameters(1);
        if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_FOLLOWPED)
            TheCamera.SetZoomValueFollowPedScript(ScriptParams[0]);
        else if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_CAM_ON_A_STRING)
            TheCamera.SetZoomValueCamStringScript(ScriptParams[0]);
        return 0;
    case 811:  // COMMAND_CREATE_PICKUP_WITH_AMMO
        CollectParameters(6);
        ModelIndex = ScriptParams[0];
        if (ModelIndex < 0)
        {
            ArrayIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ArrayIndex].Index;
        }
        NewX = *(float *)&ScriptParams[3];
        NewY = *(float *)&ScriptParams[4];
        NewZ = *(float *)&ScriptParams[5];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY) + 0.5f;
        PickupIndex = CPickups::GetActualPickupIndex(CollectNextParameterWithoutIncreasingPC());
        PickupIndex = CPickups::GenerateNewOne(CVector(NewX, NewY, NewZ), ModelIndex, ScriptParams[1], ScriptParams[2],
                                               0, false, NULL);
        ScriptParams[0] = PickupIndex;
        StoreParameters(1);
        return 0;
    case 812:  // COMMAND_SET_CAR_RAM_CAR
        return 0;
    case 816:  // COMMAND_SET_PLAYER_NEVER_GETS_TIRED
        CollectParameters(2);
        pPlayer = &CWorld::Players[ScriptParams[0]];
        if (ScriptParams[1])
            pPlayer->DoesNotGetTired = true;
        else
            pPlayer->DoesNotGetTired = false;
        return 0;
    case 817:  // COMMAND_SET_PLAYER_FAST_RELOAD
        CollectParameters(2);
        pPlayer = &CWorld::Players[ScriptParams[0]];
        if (ScriptParams[1])
            pPlayer->FastReload = true;
        else
            pPlayer->FastReload = false;
        return 0;
    case 818:  // COMMAND_SET_CHAR_BLEEDING
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            pPed->m_nPedFlags.bPedIsBleeding = true;
        else
            pPed->m_nPedFlags.bPedIsBleeding = false;
        return 0;
    case 821:  // COMMAND_SET_FREE_RESPRAYS
        CollectParameters(1);
        if (ScriptParams[0])
            CGarages::RespraysAreFree = true;
        else
            CGarages::RespraysAreFree = false;
        return 0;
    case 823:  // COMMAND_SET_CHAR_VISIBLE
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed == FindPlayerPed(-1))
            gPlayerPedVisible = ScriptParams[1] != 0;
        if (ScriptParams[1])
            pPed->m_nFlags.bIsVisible = true;
        else
            pPed->m_nFlags.bIsVisible = false;
        return 0;
    case 824:  // COMMAND_SET_CAR_VISIBLE
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            pVehicle->m_nFlags.bIsVisible = true;
        else
            pVehicle->m_nFlags.bIsVisible = false;
        return 0;
    case 825:  // COMMAND_IS_AREA_OCCUPIED
        CollectParameters(11);
        MinX = *(float *)&ScriptParams[0];
        MinY = *(float *)&ScriptParams[1];
        MinZ = *(float *)&ScriptParams[2];
        MaxX = *(float *)&ScriptParams[3];
        MaxY = *(float *)&ScriptParams[4];
        MaxZ = *(float *)&ScriptParams[5];
        if (MinX > MaxX)
        {
            temp_swap = MinX;
            MinX = MaxX;
            MaxX = temp_swap;
        }
        if (MinY > MaxY)
        {
            temp_swap = MinY;
            MinY = MaxY;
            MaxY = temp_swap;
        }
        if (MinZ > MaxZ)
        {
            temp_swap = MinZ;
            MinZ = MaxZ;
            MaxZ = temp_swap;
        }
        LatestCmpFlagResult = FALSE;
        CWorld::FindObjectsIntersectingCube(CVector(MinX, MinY, MinZ), CVector(MaxX, MaxY, MaxZ), &NumberOfEnts, 2,
                                            NULL, ScriptParams[6], ScriptParams[7], ScriptParams[8], ScriptParams[9],
                                            ScriptParams[10]);
        if (NumberOfEnts > 0)
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 830:  // COMMAND_DISPLAY_TEXT
        CollectParameters(2);
        ReadTextLabelFromScript(TextLabel, 8);
        pString = TheText.Get(TextLabel);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextAtX =
            *(float *)&ScriptParams[0];
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextAtY =
            *(float *)&ScriptParams[1];
        strncpy(CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextLabel, TextLabel,
                8);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].NumberToInsert1 = -1;
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].NumberToInsert2 = -1;
        CTheScripts::NumberOfIntroTextLinesThisFrame++;
        return 0;
    case 831:  // COMMAND_SET_TEXT_SCALE
        CollectParameters(2);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextXScale =
            *(float *)&ScriptParams[0];
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextYScale =
            *(float *)&ScriptParams[1];
        return 0;
    case 832:  // COMMAND_SET_TEXT_COLOUR
        CollectParameters(4);
        tempRGBA = CRGBA(ScriptParams[0], ScriptParams[1], ScriptParams[2], ScriptParams[3]);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextColor = tempRGBA;
        return 0;
    case 833:  // COMMAND_SET_TEXT_JUSTIFY
        CollectParameters(1);
        if (ScriptParams[0])
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextJustify = true;
        else
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextJustify = false;
        return 0;
    case 834:  // COMMAND_SET_TEXT_CENTRE
        CollectParameters(1);
        if (ScriptParams[0])
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextCentre = true;
        else
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextCentre = false;
        return 0;
    case 835:  // COMMAND_SET_TEXT_WRAPX
        CollectParameters(1);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextWrapX =
            *(float *)&ScriptParams[0];
        return 0;
    case 836:  // COMMAND_SET_TEXT_CENTRE_SIZE
        CollectParameters(1);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextCentreSize =
            *(float *)&ScriptParams[0];
        return 0;
    case 837:  // COMMAND_SET_TEXT_BACKGROUND
        CollectParameters(1);
        if (ScriptParams[0])
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextBackgrnd = true;
        else
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextBackgrnd = false;
        return 0;
    case 840:  // COMMAND_SET_TEXT_PROPORTIONAL
        CollectParameters(1);
        if (ScriptParams[0])
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextProportional = true;
        else
            CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextProportional = false;
        return 0;
    case 841:  // COMMAND_SET_TEXT_FONT
        CollectParameters(1);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextFontStyle = ScriptParams[0];
        return 0;
    case 845:  // COMMAND_ROTATE_OBJECT
        CollectParameters(4);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        fHeading = pObj->GetHeading() * RADTODEG;
        if (fHeading < 0.0f)
            fHeading += 360.0f;
        TargetRotation = *(float *)&ScriptParams[1];
        RotationStep = *(float *)&ScriptParams[2];
        LatestCmpFlagResult = FALSE;
        if (fHeading == TargetRotation)
        {
            LatestCmpFlagResult = TRUE;
        }
        else
        {
            RotationDifference1 = TargetRotation - fHeading;
            RotationDifference2 = fHeading - TargetRotation;
            if (RotationDifference1 < 0.0f)
                RotationDifference1 += 360.0f;
            if (RotationDifference2 < 0.0f)
                RotationDifference2 += 360.0f;
            if (RotationDifference1 < RotationDifference2)
            {
                if (RotationDifference1 < RotationStep)
                    temp_float = TargetRotation;
                else
                    temp_float = fHeading + RotationStep;
            }
            else
            {
                if (RotationDifference2 < RotationStep)
                    temp_float = TargetRotation;
                else
                    temp_float = fHeading - RotationStep;
            }
            ObjectHasCollided = FALSE;
            if (ScriptParams[3])
            {
                TempCoors = pObj->GetPosition();
                // FAKEMATCH (#1103): without the cast cl loads temp_mat's address before it stores the argument
                temp_mat.SetRotateZ((float)(temp_float * (PI / 180.0f)));
                temp_mat.Translate(TempCoors);
                BBoxVMin = CModelInfo::GetModelInfo(pObj->GetModelIndex())->GetColModel().GetBoundBox().m_vecMin;
                BBoxVMax = CModelInfo::GetModelInfo(pObj->GetModelIndex())->GetColModel().GetBoundBox().m_vecMax;
                Point1 = CVector(BBoxVMin.x, BBoxVMin.y, BBoxVMin.z);
                Point2 = CVector(BBoxVMax.x, BBoxVMin.y, BBoxVMax.z);
                Point3 = CVector(BBoxVMax.x, BBoxVMax.y, BBoxVMin.z);
                Point4 = CVector(BBoxVMin.x, BBoxVMax.y, BBoxVMax.z);
                Point1 = temp_mat * Point1;
                Point2 = temp_mat * Point2;
                Point3 = temp_mat * Point3;
                Point4 = temp_mat * Point4;
                MinX = MIN(Point4.x, MIN(Point3.x, MIN(Point2.x, Point1.x)));
                MaxX = MAX(Point4.x, MAX(Point3.x, MAX(Point2.x, Point1.x)));
                MinY = MIN(Point4.y, MIN(Point3.y, MIN(Point2.y, Point1.y)));
                MaxY = MAX(Point4.y, MAX(Point3.y, MAX(Point2.y, Point1.y)));
                CWorld::FindObjectsIntersectingAngledCollisionBox(
                    CModelInfo::GetModelInfo(pObj->GetModelIndex())->GetColModel().GetBoundBox(), temp_mat, TempCoors, MinX, MinY, MaxX,
                    MaxY, &NumberOfEnts, 2, NULL, false, true, true, false, false);
                if (NumberOfEnts > 0)
                    ObjectHasCollided = TRUE;
            }
            if (ObjectHasCollided)
            {
                LatestCmpFlagResult = TRUE;
            }
            else
            {
                pObj->SetHeading(temp_float * (PI / 180.0f));
                pObj->UpdateRwMatrix();
                pObj->UpdateRwFrame();
                if (temp_float == TargetRotation)
                    LatestCmpFlagResult = TRUE;
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 846:  // COMMAND_SLIDE_OBJECT
        CollectParameters(8);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        TempCoors = pObj->GetPosition();
        XDest = *(float *)&ScriptParams[1];
        YDest = *(float *)&ScriptParams[2];
        ZDest = *(float *)&ScriptParams[3];
        if (TempCoors.x == XDest && TempCoors.y == YDest && TempCoors.z == ZDest)
        {
            LatestCmpFlagResult = TRUE;
        }
        else
        {
            XDiff = TempCoors.x - XDest;
            YDiff = TempCoors.y - YDest;
            ZDiff = TempCoors.z - ZDest;
            XIncrement = *(float *)&ScriptParams[4];
            YIncrement = *(float *)&ScriptParams[5];
            ZIncrement = *(float *)&ScriptParams[6];
            if (XDiff >= 0.0f)
            {
                if (XDiff > XIncrement)
                    TempCoors.x = TempCoors.x - XIncrement;
                else
                    TempCoors.x = XDest;
            }
            else
            {
                XDiff = -XDiff;
                if (XDiff > XIncrement)
                    TempCoors.x = TempCoors.x + XIncrement;
                else
                    TempCoors.x = XDest;
            }
            if (YDiff >= 0.0f)
            {
                if (YDiff > YIncrement)
                    TempCoors.y = TempCoors.y - YIncrement;
                else
                    TempCoors.y = YDest;
            }
            else
            {
                YDiff = -YDiff;
                if (YDiff > YIncrement)
                    TempCoors.y = TempCoors.y + YIncrement;
                else
                    TempCoors.y = YDest;
            }
            if (ZDiff >= 0.0f)
            {
                if (ZDiff > ZIncrement)
                    TempCoors.z = TempCoors.z - ZIncrement;
                else
                    TempCoors.z = ZDest;
            }
            else
            {
                ZDiff = -ZDiff;
                if (ZDiff > ZIncrement)
                    TempCoors.z = TempCoors.z + ZIncrement;
                else
                    TempCoors.z = ZDest;
            }
            ObjectHasCollided = FALSE;
            if (ScriptParams[7])
            {
                temp_mat = pObj->GetMatrix();
                temp_mat.tx = TempCoors.x;
                temp_mat.ty = TempCoors.y;
                temp_mat.tz = TempCoors.z;
                BBoxVMin = CModelInfo::GetModelInfo(pObj->GetModelIndex())->GetColModel().GetBoundBox().m_vecMin;
                BBoxVMax = CModelInfo::GetModelInfo(pObj->GetModelIndex())->GetColModel().GetBoundBox().m_vecMax;
                Point1 = CVector(BBoxVMin.x, BBoxVMin.y, BBoxVMin.z);
                Point2 = CVector(BBoxVMax.x, BBoxVMin.y, BBoxVMax.z);
                Point3 = CVector(BBoxVMax.x, BBoxVMax.y, BBoxVMin.z);
                Point4 = CVector(BBoxVMin.x, BBoxVMax.y, BBoxVMax.z);
                Point1 = temp_mat * Point1;
                Point2 = temp_mat * Point2;
                Point3 = temp_mat * Point3;
                Point4 = temp_mat * Point4;
                MinX = MIN(Point4.x, MIN(Point3.x, MIN(Point2.x, Point1.x)));
                MaxX = MAX(Point4.x, MAX(Point3.x, MAX(Point2.x, Point1.x)));
                MinY = MIN(Point4.y, MIN(Point3.y, MIN(Point2.y, Point1.y)));
                MaxY = MAX(Point4.y, MAX(Point3.y, MAX(Point2.y, Point1.y)));
                CWorld::FindObjectsIntersectingAngledCollisionBox(
                    CModelInfo::GetModelInfo(pObj->GetModelIndex())->GetColModel().GetBoundBox(), temp_mat, TempCoors, MinX, MinY, MaxX,
                    MaxY, &NumberOfEnts, 2, NULL, false, true, true, false, false);
                if (NumberOfEnts > 0)
                    ObjectHasCollided = TRUE;
            }
            if (ObjectHasCollided)
            {
                LatestCmpFlagResult = TRUE;
            }
            else
            {
                pObj->Teleport(TempCoors, false);
                if (TempCoors.x == XDest && TempCoors.y == YDest && TempCoors.z == ZDest)
                    LatestCmpFlagResult = TRUE;
                else
                    LatestCmpFlagResult = FALSE;
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 847:  // COMMAND_REMOVE_CHAR_ELEGANTLY
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed && pPed->GetCharCreatedBy() == MISSION_CHAR)
        {
            if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
            {
                CTheScripts::RemoveThisPed(pPed);
            }
            else
            {
                pPed->SetCharCreatedBy(RANDOM_CHAR);
                pPedGroup = CPedGroups::GetPedsGroup(pPed);
                if (pPedGroup)
                {
                    if (pPedGroup->GetGroupMembership()->IsFollower(pPed))
                        pPedGroup->GetGroupMembership()->RemoveMember(pPed);
                }
                CPopulation::ms_nTotalMissionPeds--;
                pPed->m_nPedFlags.bFadeOut = true;
                CWorld::RemoveReferencesToDeletedObject(pPed);
            }
        }
        if (IsThisAMissionScript)
            CTheScripts::MissionCleanUp.RemoveEntityFromList(ScriptParams[0], CLEANUP_CHAR);
        return 0;
    case 848:  // COMMAND_SET_CHAR_STAY_IN_SAME_PLACE
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            pPed->SetStayInSamePlaceFlag(true);
        else
            pPed->SetStayInSamePlaceFlag(false);
        return 0;
    case 854:  // COMMAND_IS_EXPLOSION_IN_AREA
        CollectParameters(7);
        MinX = *(float *)&ScriptParams[1];
        MinY = *(float *)&ScriptParams[2];
        MinZ = *(float *)&ScriptParams[3];
        MaxX = *(float *)&ScriptParams[4];
        MaxY = *(float *)&ScriptParams[5];
        MaxZ = *(float *)&ScriptParams[6];
        if (MinX > MaxX)
        {
            temp_swap = MinX;
            MinX = MaxX;
            MaxX = temp_swap;
        }
        if (MinY > MaxY)
        {
            temp_swap = MinY;
            MinY = MaxY;
            MaxY = temp_swap;
        }
        if (MinZ > MaxZ)
        {
            temp_swap = MinZ;
            MinZ = MaxZ;
            MaxZ = temp_swap;
        }
        LatestCmpFlagResult = FALSE;
        if (CExplosion::TestForExplosionInArea(ScriptParams[0], MinX, MaxX, MinY, MaxY, MinZ, MaxZ))
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 860:  // COMMAND_PLACE_OBJECT_RELATIVE_TO_CAR
        CollectParameters(5);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[1]);
        CPhysical::PlacePhysicalRelativeToOtherPhysical(
            pVehicle, pObj,
            CVector(*(float *)&ScriptParams[2], *(float *)&ScriptParams[3], *(float *)&ScriptParams[4]));
        return 0;
    case 861:  // COMMAND_MAKE_OBJECT_TARGETTABLE
        CollectParameters(2);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        {
            CPlayerPed *pPlayerPed = CWorld::Players[CWorld::PlayerInFocus].pPed;
            if (ScriptParams[1])
            {
                pObj->SetObjectTargettable(TRUE);
            }
            else
            {
                pObj->SetObjectTargettable(FALSE);
                if (pObj == pPlayerPed->GetWeaponLockOnTarget())
                    pPlayerPed->SetWeaponLockOnTarget(NULL);
            }
        }
        return 0;
    case 863:  // COMMAND_ADD_ARMOUR_TO_CHAR
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pPed->m_nArmour += ScriptParams[1];
        if (pPed->IsPlayer())
        {
            PlayerSlot = CWorld::FindPlayerSlotWithPedPointer(pPed);
            pPed->m_nArmour = MIN(pPed->m_nArmour, CWorld::Players[PlayerSlot].MaxArmour);
        }
        else
        {
            pPed->m_nArmour = MIN(pPed->m_nArmour, 100.0f);
        }
        pPed->m_nArmour = MAX(pPed->m_nArmour, 0.0f);
        return 0;
    case 864:  // COMMAND_OPEN_GARAGE
        ReadTextLabelFromScript(GarageName, 8);
        GarageIndex = CGarages::FindGarageIndex(GarageName);
        if (GarageIndex >= 0)
            CGarages::aGarages[GarageIndex].OpenThisGarage();
        return 0;
    case 865:  // COMMAND_CLOSE_GARAGE
        ReadTextLabelFromScript(GarageName, 8);
        GarageIndex = CGarages::FindGarageIndex(GarageName);
        if (GarageIndex >= 0)
            CGarages::aGarages[GarageIndex].CloseThisGarage();
        return 0;
    case 866:  // COMMAND_WARP_CHAR_FROM_CAR_TO_COORD
        CollectParameters(4);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        pPed->GetPedIntelligence()->FlushImmediately(true);
        NewZ += pPed->GetDistanceFromCentreOfMassToBaseOfModel();
        pPed->Teleport(CVector(NewX, NewY, NewZ), false);
        CTheScripts::ClearSpaceForMissionEntity(CVector(NewX, NewY, NewZ), pPed);
        return 0;
    case 867:  // COMMAND_SET_VISIBILITY_OF_CLOSEST_OBJECT_OF_TYPE
        CollectParameters(6);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        {
            Int16 NumOfEntities;
            CEntity *pEntityArray[16];
            CEntity *pClosestObj;
            float ClosestDist;
            CVector ObjPos, DiffVector;
            float Radius;
            UInt16 loop;
            float ObjDistance;

            Radius = *(float *)&ScriptParams[3];
            ModelIndex = ScriptParams[4];
            ClosestDist = Radius * 2.0f;
            pClosestObj = NULL;
            if (ModelIndex < 0)
            {
                ArrayIndex = -ModelIndex;
                ModelIndex = CTheScripts::UsedObjectArray[ArrayIndex].Index;
            }
            CWorld::FindObjectsOfTypeInRange(ModelIndex, CVector(NewX, NewY, NewZ), Radius, true, &NumOfEntities, 16,
                                             pEntityArray, true, false, false, true, true);
            if (NumOfEntities == 0)
                CWorld::FindLodOfTypeInRange(ModelIndex, CVector(NewX, NewY, NewZ), Radius, true, &NumOfEntities, 16,
                                             pEntityArray);
            for (loop = 0; loop < NumOfEntities; loop++)
            {
                ObjPos = pEntityArray[loop]->GetPosition();
                DiffVector = ObjPos - CVector(NewX, NewY, NewZ);
                ObjDistance = DiffVector.Magnitude();
                if (ObjDistance < ClosestDist)
                {
                    ClosestDist = ObjDistance;
                    pClosestObj = pEntityArray[loop];
                }
            }
            if (pClosestObj)
            {
                if (ScriptParams[5])
                {
                    pClosestObj->m_nFlags.bUsesCollision = true;
                    pClosestObj->m_nFlags.bIsVisible = true;
                    CTheScripts::AddToInvisibilitySwapArray(pClosestObj, true);
                }
                else
                {
                    pClosestObj->m_nFlags.bUsesCollision = false;
                    pClosestObj->m_nFlags.bIsVisible = false;
                    CTheScripts::AddToInvisibilitySwapArray(pClosestObj, false);
                }
            }
        }
        return 0;
    case 868:  // COMMAND_HAS_CHAR_SPOTTED_CHAR
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pSecondPed = CPools::GetPedPool().GetAt(ScriptParams[1]);
        LatestCmpFlagResult = FALSE;
        if (pPed->OurPedCanSeeThisEntity(pSecondPed, true))
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 870:  // COMMAND_HAS_OBJECT_BEEN_DAMAGED
        CollectParameters(1);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        if (pObj->IsObjectDamaged())
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 874:  // COMMAND_WARP_CHAR_INTO_CAR
        CollectParameters(2);
        {
            const int iPedID = ScriptParams[0];
            const int iVehicleID = ScriptParams[1];
            pPed = CPools::GetPedPool().GetAt(iPedID);
            pVehicle = CPools::GetVehiclePool().GetAt(iVehicleID);
            pPed->GetPedIntelligence()->FlushImmediately(false);
            CTaskSimpleCarSetPedInAsDriver task(pVehicle, NULL);
            task.SetIsWarpingPedIntoCar();
            task.ProcessPed(pPed);
        }
        return 0;
    case 877:  // COMMAND_PRINT_WITH_2_NUMBERS_BIG
        ReadTextLabelFromScript(TextLabel, 8);
        pString = TheText.Get(TextLabel);
        CollectParameters(4);
        CMessages::AddBigMessageWithNumber(pString, ScriptParams[2], ScriptParams[3] - 1, ScriptParams[0],
                                           ScriptParams[1], -1, -1, -1, -1);
        return 0;
    case 883:  // COMMAND_SET_CAMERA_BEHIND_PLAYER
        TheCamera.SetCameraDirectlyBehindForFollowPed_CamOnAString();
        return 0;
    case 886:  // COMMAND_CREATE_RANDOM_CHAR
        CollectParameters(3);
        NewPedType = PEDTYPE_COP;
        Tries = 0;
        while ((NewPedType != PEDTYPE_CIVMALE) && (NewPedType != PEDTYPE_CIVFEMALE) && (Tries < 5))
        {
            NewPedOccupation =
                CPopulation::ChooseCivilianOccupation(false, false, -1, -1, -1, false, false, false, NULL);
            if (CModelInfo::GetModelInfo(NewPedOccupation)->GetRwObject())
                NewPedType = ((CPedModelInfo *)CModelInfo::GetModelInfo(NewPedOccupation))->GetDefaultPedType();
            Tries++;
        }
        if (!CModelInfo::GetModelInfo(NewPedOccupation)->GetRwObject())
        {
            NewPedOccupation = 7;
            NewPedType = ((CPedModelInfo *)CModelInfo::GetModelInfo(NewPedOccupation))->GetDefaultPedType();
        }
        pPed = new CCivilianPed(NewPedType, NewPedOccupation);
        pPed->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleStandStill(999999, true, false, 8.0f), false);
        pPed->SetCharCreatedBy(MISSION_CHAR);
        pPed->m_nPedFlags.bAllowMedicsToReviveMe = false;
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        NewZ += 1.0f;
        TempCoors = CVector(NewX, NewY, NewZ);
        pPed->SetPosition(TempCoors);
        pPed->SetOrientation(0.0f, 0.0f, 0.0f);
        CTheScripts::ClearSpaceForMissionEntity(TempCoors, pPed);
        if (IsThisAMissionScript)
            pPed->m_nFlags.bIsStaticWaitingForCollision = true;
        CWorld::Add(pPed);
        CPopulation::ms_nTotalMissionPeds++;
        ScriptParams[0] = CPools::GetPedPool().GetIndex(pPed);
        StoreParameters(1);
        if (IsThisAMissionScript)
            CTheScripts::MissionCleanUp.AddEntityToList(ScriptParams[0], CLEANUP_CHAR);
        return 0;
    case 894:  // COMMAND_IS_SNIPER_BULLET_IN_AREA
        return 0;
    case 897:  // COMMAND_SET_OBJECT_VELOCITY
        CollectParameters(4);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        pObj->SetMoveSpeed(NewX / 50.0f, NewY / 50.0f, NewZ / 50.0f);
        return 0;
    case 898:  // COMMAND_SET_OBJECT_COLLISION
        CollectParameters(2);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            pObj->m_nFlags.bUsesCollision = true;
        else
            pObj->m_nFlags.bUsesCollision = false;
        return 0;
    case 899:  // COMMAND_IS_ICECREAM_JINGLE_ON
        return 0;
    }
    return -1;
}

int32 CTheScripts::GetNewUniqueScriptThingIndex(int32 ArrayIndex, UInt8 ArrayToUse)
{
    int32 UniqueId = -1;

    switch (ArrayToUse)
    {
    case SCRIPT_THING_SPHERE:
        if (ScriptSphereArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptSphereArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptSphereArray[ArrayIndex].ReferenceIndex = 1;
        UniqueId = (ScriptSphereArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_EFFECT_SYSTEM:
        if (ScriptEffectSystemArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptEffectSystemArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptEffectSystemArray[ArrayIndex].ReferenceIndex = 1;
        UniqueId = (ScriptEffectSystemArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_SEARCHLIGHT:
        if (ScriptSearchLightArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptSearchLightArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptSearchLightArray[ArrayIndex].ReferenceIndex = 1;
        UniqueId = (ScriptSearchLightArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_CHECKPOINT:
        if (ScriptCheckpointArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptCheckpointArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptCheckpointArray[ArrayIndex].ReferenceIndex = 1;
        UniqueId = (ScriptCheckpointArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_SEQUENCE_TASK:
        if (ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex < 0xFFFE)
            ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex++;
        else
            ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex = 1;
        ScriptSequenceTaskArray[ArrayIndex].bUsed = TRUE;
        UniqueId = (ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_FIRE:
        if (gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex < 0xFFFE)
            gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex++;
        else
            gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex = 1;
        UniqueId = (gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_2D_EFFECT:
        if (CScripted2dEffects::ScriptReferenceIndex[ArrayIndex] < 0xFFFE)
            CScripted2dEffects::ScriptReferenceIndex[ArrayIndex]++;
        else
            CScripted2dEffects::ScriptReferenceIndex[ArrayIndex] = 1;
        UniqueId = (CScripted2dEffects::ScriptReferenceIndex[ArrayIndex] << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_DECISION_MAKER:
        if (CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex] < 0xFFFE)
            CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex]++;
        else
            CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex] = 1;
        UniqueId = (CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex] << 16) | ArrayIndex;
        break;
    case SCRIPT_THING_PED_GROUP:
        if (CPedGroups::ScriptReferenceIndex[ArrayIndex] < 0xFFFE)
            CPedGroups::ScriptReferenceIndex[ArrayIndex]++;
        else
            CPedGroups::ScriptReferenceIndex[ArrayIndex] = 1;
        UniqueId = (CPedGroups::ScriptReferenceIndex[ArrayIndex] << 16) | ArrayIndex;
        break;
    }
    return UniqueId;
}

int32 CTheScripts::GetActualScriptThingIndex(int32 Index, UInt8 ArrayToUse)
{
    UInt32 ReferenceIndexOfThisThing;
    int32 ArrayIndex;

    if (Index == -1)
        return -1;

    ArrayIndex = Index & 0xFFFF;
    ReferenceIndexOfThisThing = (UInt32)Index >> 16;

    // a miss breaks out to the one `return -1`: the original has a single exit for every miss, and its own return for each hit
    switch (ArrayToUse)
    {
    case SCRIPT_THING_SPHERE:
        if (ReferenceIndexOfThisThing != ScriptSphereArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptSphereArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_EFFECT_SYSTEM:
        if (ReferenceIndexOfThisThing != ScriptEffectSystemArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptEffectSystemArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_SEARCHLIGHT:
        if (ReferenceIndexOfThisThing != ScriptSearchLightArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptSearchLightArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_CHECKPOINT:
        if (ReferenceIndexOfThisThing != ScriptCheckpointArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptCheckpointArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_SEQUENCE_TASK:
        if (ReferenceIndexOfThisThing != ScriptSequenceTaskArray[ArrayIndex].ReferenceIndex)
            break;
        if (ScriptSequenceTaskArray[ArrayIndex].bUsed == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_FIRE:
        if (ReferenceIndexOfThisThing != gFireManager.m_Fires[ArrayIndex].ScriptReferenceIndex)
            break;
        if (gFireManager.m_Fires[ArrayIndex].m_bCreatedByScript == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_2D_EFFECT:
        if (ReferenceIndexOfThisThing != CScripted2dEffects::ScriptReferenceIndex[ArrayIndex])
            break;
        if (CScripted2dEffects::ms_activated[ArrayIndex] == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_DECISION_MAKER:
        if (ReferenceIndexOfThisThing != CDecisionMakerTypes::GetDecisionMakerTypes()->ScriptReferenceIndex[ArrayIndex])
            break;
        if (CDecisionMakerTypes::GetDecisionMakerTypes()->m_bIsActive[ArrayIndex] == FALSE)
            break;
        return ArrayIndex;
    case SCRIPT_THING_PED_GROUP:
        if (ReferenceIndexOfThisThing != CPedGroups::ScriptReferenceIndex[ArrayIndex])
            break;
        if (CPedGroups::ms_activeGroups[ArrayIndex] == FALSE)
            break;
        return ArrayIndex;
    }
    return -1;
}

#ifdef NONMATCHING
// The same instructions as the original's, but its loop padding is a 2-byte `lea ecx, [ecx]` where cl emits a 3-byte one,
// so everything after it sits a byte later here; the original's stray 0x36 after its `ret` is that byte
// (docs/symptoms/*some-of-the-original-isnt-what-cl-emits*).
int32 CTheScripts::AddScriptSphere(UInt32 SphereId, CVector CentreCoords, float Radius)
{
    UInt32 Index = 0;

    // original bug: no check that a free slot was found (Index 16 writes past the array)
    while (ScriptSphereArray[Index].bUsed && Index < 16)
        Index++;
    ScriptSphereArray[Index].bUsed = TRUE;
    ScriptSphereArray[Index].UniqueId = SphereId + Index;
    ScriptSphereArray[Index].Centre = CentreCoords;
    ScriptSphereArray[Index].Radius = Radius;
    return GetNewUniqueScriptThingIndex(Index, SCRIPT_THING_SPHERE);
}
#endif

void CTheScripts::RemoveScriptSphere(int32 ScriptSphereIndex)
{
    int32 ActualIndex = GetActualScriptThingIndex(ScriptSphereIndex, SCRIPT_THING_SPHERE);
    if (ActualIndex != -1)
    {
        ScriptSphereArray[ActualIndex].bUsed = FALSE;
        ScriptSphereArray[ActualIndex].UniqueId = 0;
    }
}
