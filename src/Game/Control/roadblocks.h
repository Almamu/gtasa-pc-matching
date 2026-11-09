// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Peds/PedType.h"
#include "../Maths/Vector.h"

class CVehicle;
class CNodeAddress;

class CScriptRoadBlock
{
public:
    CVector Coors1;
    CVector Coors2;
    bool8 bActive;
    bool8 bSafeToCreate;
    bool8 bGangRoadBlock;
};

class CRoadBlocks
{
public:
    static CNodeAddress RoadBlockNodes[325];
    static CScriptRoadBlock aScriptRoadBlocks[16];
    static bool8 bGenerateDynamicRoadBlocks;
    static int32 NumRoadBlocks;
    static bool8 InOrOut[325];
    static void RegisterScriptRoadBlock(CVector ArgCoors1, CVector ArgCoors2, bool bGangRoadBlock);
    static void Init();
    static void ClearScriptRoadBlocks();
    static void GenerateRoadBlocks();
    static bool GenerateRoadBlockPedsForCar(CVehicle *pVehicle, int nOrientationToCar, ePedType pedType);
    static void CreateRoadBlockBetween2Points(CVector Point1, CVector Point2, Bool bGangRoadBlock);
private:
    static bool GetRoadBlockNodeInfo(CNodeAddress Node, float &Width, CVector &VecAlongRoadBlock);
    static bool ClearSpaceForRoadBlockObject(CVector BoxMinTrans, CVector BoxMaxTrans);
};
