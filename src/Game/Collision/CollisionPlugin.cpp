#include <rwcore.h>
#include <rpworld.h>
#include "CollisionPlugin.h"
#include "ColModel.h"
#include "../Core/FileLoader.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../RwStuff/MemoryMgr.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (849390-849430, #383)
#include "../Vehicles/handlingMgr.h"

// defined in osw.cpp
extern int32 PC_Scratch[16384];

// the plugin's RenderWare ID: Rockstar's vendor ID (0x253F2) and plugin 0xFA; name ours, not the original's (unconfirmed)
#define rwID_COLLISIONPLUGIN 0x253F2FA

// what RpClumpRegisterPlugin returns, which Android doesn't keep
// in the reverse of the original's .bss order, as the precompiled header lays out the last defined first
static CClumpModelInfo *gpCollisionModelInfo;
static int32 gPluginOffset;

void *ClumpCollisionConstructor(void *object, int32 offsetInObject, int32 sizeInObject)
{
    return object;
}

void *ClumpCollisionCopyConstructor(void *dstObject, const void *srcObject, int32 offsetInObject, int32 sizeInObject)
{
    return dstObject;
}

void *ClumpCollisionDestructor(void *object, int32 offsetInObject, int32 sizeInObject)
{
    return object;
}

// the record's version, as libGTASA's DWARF declares it here (CollisionPlugin.cpp:78, just ahead of
// ClumpCollisionStreamRead at 93; its own numbering, one up from FileLoader.cpp's COLLTYPE1-4)
enum
{
    COLLTYPE0,
    COLLTYPE1,
    COLLTYPE2,
    COLLTYPE3,
};

static RwStream *ClumpCollisionStreamRead(RwStream *stream, int32 binaryLength, void *object, int32 offsetInObject,
                                          int32 sizeInObject)
{
    CMemoryMgr::LockScratchPad();

    RwStreamRead(stream, PC_Scratch, binaryLength);

    CColModel *pColModel = new CColModel;

    // the header: a four-character tag (read as a little-endian word), the size of what follows, the model's name
    // (22 bytes) and ID (2), then the model from PC_Scratch[8] on. The tag gives the record's version first, 0 for
    // none, as LoadCollisionFile's iCollType does, and without one the whole buffer goes to the first version's loader
    int32 iCollType;
    switch (PC_Scratch[0])
    {
    case 0x4C4C4F43:  // "COLL"
        iCollType = COLLTYPE1;
        break;
    case 0x324C4F43:  // "COL2"
        iCollType = COLLTYPE2;
        break;
    case 0x334C4F43:  // "COL3"
        iCollType = COLLTYPE3;
        break;
    default:
        iCollType = COLLTYPE0;
        break;
    }

    switch (iCollType)
    {
    case COLLTYPE1:
        CFileLoader::LoadCollisionModel((uint8 *)&PC_Scratch[8], *pColModel, NULL);
        break;
    case COLLTYPE2:
        CFileLoader::LoadCollisionModelVer2((uint8 *)&PC_Scratch[8], PC_Scratch[1] - 24, *pColModel, NULL);
        break;
    case COLLTYPE3:
        CFileLoader::LoadCollisionModelVer3((uint8 *)&PC_Scratch[8], PC_Scratch[1] - 24, *pColModel, NULL);
        break;
    default:
        CFileLoader::LoadCollisionModel((uint8 *)PC_Scratch, *pColModel, NULL);
        break;
    }

    pColModel->MakeMultipleAlloc();

    gpCollisionModelInfo->SetColModel(pColModel, true);
    gpCollisionModelInfo->SetCollisionWasStreamedWithModel(true);

    CMemoryMgr::ReleaseScratchPad();

    return stream;
}

static RwStream *ClumpCollisionStreamWrite(RwStream *stream, int32 binaryLength, const void *object,
                                           int32 offsetInObject, int32 sizeInObject)
{
    return stream;
}

static int32 ClumpCollisionStreamGetSize(const void *object, int32 offsetInObject, int32 sizeInObject)
{
    return -1;
}

bool CCollisionPlugin::PluginAttach()
{
    gPluginOffset = RpClumpRegisterPlugin(0, rwID_COLLISIONPLUGIN, ClumpCollisionConstructor, ClumpCollisionDestructor,
                                       ClumpCollisionCopyConstructor);

    RpClumpRegisterPluginStream(rwID_COLLISIONPLUGIN, ClumpCollisionStreamRead, ClumpCollisionStreamWrite,
                                ClumpCollisionStreamGetSize);

    return true;
}

void CCollisionPlugin::SetModelInfo(CClumpModelInfo *pModelInfo)
{
    gpCollisionModelInfo = pModelInfo;
}
