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
    enum
    {
        MAXNUMROADBLOCKS = 325
    };
    enum
    {
        MAXNUMSCRIPTROADBLOCKS = 16
    };

    static CNodeAddress RoadBlockNodes[MAXNUMROADBLOCKS];
    static CScriptRoadBlock aScriptRoadBlocks[MAXNUMSCRIPTROADBLOCKS];
    static bool bGenerateDynamicRoadBlocks;
    static int32 NumRoadBlocks;
    static bool8 InOrOut[MAXNUMROADBLOCKS];
    static void RegisterScriptRoadBlock(CVector ArgCoors1, CVector ArgCoors2, bool bGangRoadBlock);
    static void Init();
    // Android's (roadblocks.h:40) and libGTASA's DWARF's, after Init; no libGTASA unit defines it, and nothing on PC
    // calls it. It pays carctrl.cpp's count window (GenerateOneRandomCar, 430050) for sprite2d.h's
    // radiosityVertexBuffer, which went for TempVertexBuffer.m_2d (#3749). carctrl's room is 0..+32 (crU's cwprobe on
    // main 85dc4753c after #3777): one symbol fewer breaks 430050
    static void GenerateFile();
    static void ClearScriptRoadBlocks();
    static void GenerateRoadBlocks();
    static bool GenerateRoadBlockPedsForCar(CVehicle *pVehicle, int nOrientationToCar, ePedType pedType);
    static void CreateRoadBlockBetween2Points(CVector Point1, CVector Point2, Bool bGangRoadBlock);
private:
    static bool GetRoadBlockNodeInfo(CNodeAddress Node, float &Width, CVector &VecAlongRoadBlock);
    static bool ClearSpaceForRoadBlockObject(CVector BoxMinTrans, CVector BoxMaxTrans);
};
