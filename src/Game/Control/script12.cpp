#include "script.h"
#include "../Animation/AnimManager.h"
#include "../Core/General.h"
#include "../Maths/Maths.h"
#include "../Maths/Vector2D.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84a960-84aa00, #383)
#include "../Vehicles/handlingMgr.h"

bool IsVecIn2dAngledArea(CVector &vecPos, float TargetX1, float TargetY1, float TargetX2, float TargetY2,
                         float DistanceFrom1To4);
bool IsVecIn3dAngledArea(CVector &vecPos, float TargetX1, float TargetY1, float TargetZ1, float TargetX2,
                         float TargetY2, float TargetZ2, float DistanceFrom1To4);

void CTheScripts::InitialiseSpecialAnimGroup(UInt16 ArrayIndex)
{
    ScriptAttachedAnimGroups[ArrayIndex].CharModelIndex = -1;
    ScriptAttachedAnimGroups[ArrayIndex].AnimGroupName[0] = 0;
}

Bool8 CTheScripts::ScriptAttachAnimGroupToCharModel(Int32 PedModelIndex, Char *pAnimGroupName)
{
    CBaseModelInfo *pModelInfo = CModelInfo::GetModelInfo(PedModelIndex);
    int32 index1 = pModelInfo->GetAnimFileIndex();
    int32 index2 = CAnimManager::GetAnimationBlockIndex(pAnimGroupName);

    if (index1 == index2)
        return FALSE;

    pModelInfo->SetAnimFile(pAnimGroupName);
    pModelInfo->ConvertAnimFileIndex();
    return TRUE;
}

bool IsVecIn2dAngledArea(CVector &vecPos, float TargetX1, float TargetY1, float TargetX2, float TargetY2,
                         float DistanceFrom1To4)
{
    float RadiansBetweenFirstTwoPoints = CGeneral::GetRadianAngleBetweenPoints(TargetX1, TargetY1, TargetX2, TargetY2);
    float RadiansBetweenPoints1and4 = RadiansBetweenFirstTwoPoints + HALFPI;

    while (RadiansBetweenPoints1and4 < 0.0f)
        RadiansBetweenPoints1and4 += TWOPI;

    while (RadiansBetweenPoints1and4 > TWOPI)
        RadiansBetweenPoints1and4 -= TWOPI;

    // PC negates the cosine and adds (one fchs, shared by both), where Android subtracts
    float TargetX3 = TargetX2 + (DistanceFrom1To4 * CMaths::Sin(RadiansBetweenPoints1and4));
    float TargetY3 = TargetY2 + (DistanceFrom1To4 * -CMaths::Cos(RadiansBetweenPoints1and4));

    float TargetX4 = TargetX1 + (DistanceFrom1To4 * CMaths::Sin(RadiansBetweenPoints1and4));
    float TargetY4 = TargetY1 + (DistanceFrom1To4 * -CMaths::Cos(RadiansBetweenPoints1and4));

    CVector2D vec1To2(TargetX2 - TargetX1, TargetY2 - TargetY1);
    CVector2D vec1To4(TargetX4 - TargetX1, TargetY4 - TargetY1);

    float DistanceFrom1To2 = vec1To2.Magnitude();
    float DistanceFrom1To4Test = vec1To4.Magnitude();

    CVector2D vec1ToPos(vecPos.x - TargetX1, vecPos.y - TargetY1);

    vec1To2.Normalise();
    float TestDistance = DotProduct(vec1ToPos, vec1To2);

    bool IsWithinRange = false;

    if (TestDistance >= 0.0f && TestDistance <= DistanceFrom1To2)
    {
        vec1To4.Normalise();
        TestDistance = DotProduct(vec1ToPos, vec1To4);

        if (TestDistance >= 0.0f && TestDistance <= DistanceFrom1To4Test)
            IsWithinRange = true;
    }

    if (CTheScripts::DbgFlag)
        CTheScripts::DrawDebugAngledSquare(TargetX1, TargetY1, TargetX2, TargetY2, TargetX3, TargetY3, TargetX4,
                                           TargetY4);

    return IsWithinRange;
}

bool IsVecIn3dAngledArea(CVector &vecPos, float TargetX1, float TargetY1, float TargetZ1, float TargetX2,
                         float TargetY2, float TargetZ2, float DistanceFrom1To4)
{
    if (TargetZ1 > TargetZ2)
    {
        float temp = TargetZ1;
        TargetZ1 = TargetZ2;
        TargetZ2 = temp;
    }

    if (vecPos.z >= TargetZ1 && vecPos.z <= TargetZ2)
        return IsVecIn2dAngledArea(vecPos, TargetX1, TargetY1, TargetX2, TargetY2, DistanceFrom1To4);
    return false;
}
