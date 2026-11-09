#include "roadblocks.h"
#include "pathfind.h"
#include "../Core/FileMgr.h"
#include "../Core/World.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Vehicles/Vehicle.h"

CNodeAddress CRoadBlocks::RoadBlockNodes[325];

// Equivalent: The same instructions, but for the unrolled loop's first test: the original has the long form of je (0f 84) for a target
// that's in reach of the short one, 4 bytes more. A for with a break and an early return for C == 16 give the same je
void CRoadBlocks::RegisterScriptRoadBlock(CVector ArgCoors1, CVector ArgCoors2, bool bGangRoadBlock)
{
    Int32 C = 0;

    while (C < 16 && aScriptRoadBlocks[C].bActive)
    {
        C++;
    }

    if (C < 16)
    {
        aScriptRoadBlocks[C].bActive = true;
        aScriptRoadBlocks[C].bSafeToCreate = true;
        aScriptRoadBlocks[C].Coors1 = ArgCoors1;
        aScriptRoadBlocks[C].Coors2 = ArgCoors2;
        aScriptRoadBlocks[C].bGangRoadBlock = bGangRoadBlock;
    }
}

// Equivalent: the original's loop padding is a 3-byte lea esp, [esp] where cl has 7 bytes, and junk follows its ret
void CRoadBlocks::Init()
{
    Int32 R;

    bGenerateDynamicRoadBlocks = false;

    for (R = 0; R < 325; R++)
    {
        InOrOut[R] = true;
    }

    int32 FileID = CFileMgr::OpenFile("data\\paths\\roadblox.dat", "rb");

    CFileMgr::Read(FileID, (char *)&NumRoadBlocks, 4);
    CFileMgr::Read(FileID, (char *)RoadBlockNodes, 325 * 4);

    CFileMgr::CloseFile(FileID);

    ClearScriptRoadBlocks();
}

void CRoadBlocks::ClearScriptRoadBlocks()
{
    for (Int32 C = 0; C < 16; C++)
    {
        aScriptRoadBlocks[C].bActive = false;
    }
}

bool CRoadBlocks::ClearSpaceForRoadBlockObject(CVector BoxMinTrans, CVector BoxMaxTrans)
{
    Int16 NumObjectsInRange, Obj;
    CEntity *ObjectsInTheWay[2];
    CEntity *pObject;
    bool bCanDelete;

    CWorld::FindObjectsIntersectingCube(BoxMinTrans, BoxMaxTrans, &NumObjectsInRange, 2, ObjectsInTheWay, false, true,
                                        true, true, false);

    if (NumObjectsInRange > 2)
    {
        return false;
    }

    if (NumObjectsInRange > 0)
    {
        for (Obj = 0; Obj < NumObjectsInRange; Obj++)
        {
            pObject = ObjectsInTheWay[Obj];
            bCanDelete = false;

            if (pObject->GetIsTypeVehicle() && ((CVehicle *)pObject)->CanBeDeleted())
            {
                if (((CVehicle *)pObject)->m_nVehicleFlags.bCreateRoadBlockPeds)
                {
                    continue;
                }

                bCanDelete = true;
            }
            else if (pObject->GetIsTypePed() && ((CPed *)pObject)->CanBeDeleted())
            {
                bCanDelete = true;
            }
            else if (pObject->GetIsTypeObject() && ((CObject *)pObject)->ObjectCreatedBy != RANDOM_OBJECT &&
                     ((CObject *)pObject)->CanBeDeleted())
            {
                bCanDelete = true;
            }

            if (!bCanDelete)
            {
                return false;
            }

            CWorld::Remove(pObject);
            delete pObject;
        }
    }

    return true;
}
