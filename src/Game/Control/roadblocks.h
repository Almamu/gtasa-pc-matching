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
    static void RegisterScriptRoadBlock(CVector ArgCoors1, CVector ArgCoors2, bool bGangRoadBlock);
    static void Init();
    static void ClearScriptRoadBlocks();
    static bool GenerateRoadBlockPedsForCar(CVehicle *pVehicle, int nOrientationToCar, ePedType pedType);
private:
    static bool ClearSpaceForRoadBlockObject(CVector BoxMinTrans, CVector BoxMaxTrans);
};
