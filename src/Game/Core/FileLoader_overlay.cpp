#include "FileLoader.h"
#include "Debug.h"
#include "../Audio/audiozones.h"
#include "zones.h"
#include "../Collision/TempColModels.h"
#include "../Control/garages.h"
#include "../Control/stuntjump.h"
#include "../ModelInfo/AtomicModelInfo.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/TimeModelInfo.h"
#include "../ModelInfo/WeaponModelInfo.h"
#include "../Renderer/occlusion.h"
#include "../Renderer/zonecull.h"
#include "../RwStuff/VisibilityPlugins.h"
#include <stdio.h>
#include <string.h>

// defined in FileLoader.cpp
void GetNameAndDamage(const char *pName, char *pObjName, bool &bDamage);
// defined in NodeNamePlugin.cpp
const char *GetFrameNodeName(RwFrame *pFrame);
// defined in TxdLoad.cpp
RwTexDictionary *RwTexDictionaryGtaStreamRead(RwStream *pStream);
// defined in Loadingscreen.cpp
void LoadingScreen(const char *pMsg, const char *pMsg2, const char *pSplashName);

const char *GetFilename(const char *pPath)
{
    const char *pLastSlash = strrchr(pPath, '\\');
    return pLastSlash ? pLastSlash + 1 : pPath;
}

void LoadingScreenLoadingFile(const char *pFilename)
{
    sprintf(gString, "Loading %s", GetFilename(pFilename));
    LoadingScreen("Loading the Game", gString, NULL);
}

void PrintGapsInModelInfoArray()
{
    int32 start = -1;

    for (int32 i = 0; i < NUM_MODEL_INFOS; i++)
    {
        if (start == -1)
        {
            if (CModelInfo::GetModelInfo(i) == NULL)
                start = i;
        }
        else if (CModelInfo::GetModelInfo(i) != NULL)
            start = -1;
    }
}

RwTexDictionary *CFileLoader::LoadTexDictionary(const char *pFilename)
{
    RwTexDictionary *pTxd = NULL;
    RwStream *pStream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, pFilename);

    if (pStream)
    {
        if (RwStreamFindChunk(pStream, rwID_TEXDICTIONARY, NULL, NULL))
            pTxd = RwTexDictionaryGtaStreamRead(pStream);
        RwStreamClose(pStream, NULL);
    }

    if (pTxd == NULL)
        pTxd = RwTexDictionaryCreate();
    return pTxd;
}

void CFileLoader::SaveTexDictionary(RwTexDictionary *pTxd, const char *pFilename)
{
    RwStream *pStream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMWRITE, pFilename);

    if (pStream)
    {
        RwTexDictionaryStreamWrite(pTxd, pStream);
        RwStreamClose(pStream, NULL);
    }
}

static RwTexture *MoveTexturesCB(RwTexture *pTexture, void *pData)
{
    RwTexDictionary *pTxd = (RwTexDictionary *)pData;
    RwTexDictionaryAddTexture(pTxd, pTexture);
    return pTexture;
}

void CFileLoader::AddTexDictionaries(RwTexDictionary *pMasterTxd, RwTexDictionary *pTxd)
{
    RwTexDictionaryForAllTextures(pTxd, MoveTexturesCB, pMasterTxd);
}

RpAtomic *CFileLoader::FindRelatedModelInfoCB(RpAtomic *pAtomic, void *data)
{
    RpClump *pClump = (RpClump *)data;
    RwFrame *pFrame;
    RwFrame *pNewFrame;
    char objName[21];
    int32 index;
    CBaseModelInfo *pModel;
    bool bDamage;

    pFrame = RpAtomicGetFrame(pAtomic);
    GetNameAndDamage(GetFrameNodeName(pFrame), objName, bDamage);
    pModel = CModelInfo::GetModelInfo(objName, &index);
    if (pModel)
    {
        CAtomicModelInfo *pAtomicModel = pModel->AsAtomicModelInfoPtr();
        CVisibilityPlugins::SetAtomicRenderCallback(pAtomic, NULL);
        if (bDamage)
        {
            CDamageAtomicModelInfo *pDamageModel = pAtomicModel->AsDamageAtomicModelInfoPtr();
            pDamageModel->SetDamagedAtomic(pAtomic);
        }
        else
            pAtomicModel->SetAtomic(pAtomic);

        RpClumpRemoveAtomic(pClump, pAtomic);
        pNewFrame = RwFrameCreate();
        RpAtomicSetFrame(pAtomic, pNewFrame);
        CVisibilityPlugins::SetModelInfoIndex(pAtomic, index);
    }
    return pAtomic;
}

void CFileLoader::LoadAtomicFile(const char *pFilename)
{
    RwStream *pStream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, pFilename);
    RpClump *pClump;

    if (RwStreamFindChunk(pStream, rwID_CLUMP, NULL, NULL))
    {
        pClump = RpClumpStreamRead(pStream);
        if (pClump)
        {
            RpClumpForAllAtomics(pClump, FindRelatedModelInfoCB, pClump);
            RpClumpDestroy(pClump);
        }
    }
    RwStreamClose(pStream, NULL);
}

void CFileLoader::LoadClumpFile(const char *pFilename)
{
    RwStream *pStream;
    RpClump *pClump;

    pStream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, pFilename);
    while (RwStreamFindChunk(pStream, rwID_CLUMP, NULL, NULL))
    {
        pClump = RpClumpStreamRead(pStream);
        if (pClump)
        {
            RwFrame *pFrame = RpClumpGetFrame(pClump);
            CClumpModelInfo *pModel = (CClumpModelInfo *)CModelInfo::GetModelInfo(GetFrameNodeName(pFrame), NULL);
            if (pModel)
                pModel->SetClump(pClump);
            else
                RpClumpDestroy(pClump);
        }
    }
    RwStreamClose(pStream, NULL);
}

void CFileLoader::ReloadObjectTypes(const char *pFilename)
{
}

void SetBaseModelInfoFlags(CBaseModelInfo *pModelInfo, uint32 flags)
{
    pModelInfo->SetDrawLast(flags & 0xc);  // 4 draws last; 8, additive, draws last too
    pModelInfo->SetDrawAdditive(flags & 8);
    pModelInfo->SetDontWriteZBuffer(flags & 0x40);
    pModelInfo->SetDontCastShadowsOn(flags & 0x80);
    pModelInfo->SetIsBackFaceCulled(!(flags & 0x200000));
}

void SetAtomicModelInfoFlags(CAtomicModelInfo *pModelInfo, uint32 flags)
{
    SetBaseModelInfoFlags(pModelInfo, flags);
    pModelInfo->SetWetRoadReflection(flags & 1);
    pModelInfo->SetIsCodeGlass(flags & 0x200);
    pModelInfo->SetIsArtistGlass(flags & 0x400);
    pModelInfo->SetIsGarageDoor(flags & 0x800);
    pModelInfo->SetIsTree(flags & 0x2000);
    pModelInfo->SetIsPalmTree(flags & 0x4000);
    pModelInfo->SetDontCollideWithFlyer(flags & 0x8000);
    pModelInfo->SetIsTag(flags & 0x100000);
    pModelInfo->SetDoesNotProvideCover(flags & 0x400000);
    pModelInfo->SetIsDisplayInWetOnly(flags & 0x80000);
}

void SetClumpModelInfoFlags(CClumpModelInfo *pModelInfo, uint32 flags)
{
    SetBaseModelInfoFlags(pModelInfo, flags);
    pModelInfo->SetIsDoor(flags & 0x20);
}

int32 CFileLoader::LoadObject(const char *pLine)
{
    int32 modelIndex;
    char name[21];
    char txdName[21];
    float lodDist;
    uint32 flags;

    if (sscanf(pLine, "%d %s %s %f %d", &modelIndex, name, txdName, &lodDist, &flags) != 5 || lodDist < 4.0f)
    {
        int32 numberLod;
        float lodDists[2];

        if (sscanf(pLine, "%d %s %s %d", &modelIndex, name, txdName, &numberLod) != 4)
            return -1;

        switch (numberLod)
        {
        case 1:
            sscanf(pLine, "%d %s %s %d %f %d", &modelIndex, name, txdName, &numberLod, &lodDist, &flags);
            break;
        case 2:
            sscanf(pLine, "%d %s %s %d %f %f %d", &modelIndex, name, txdName, &numberLod, &lodDist, &lodDists[0],
                   &flags);
            break;
        case 3:
            sscanf(pLine, "%d %s %s %d %f %f %f %d", &modelIndex, name, txdName, &numberLod, &lodDist, &lodDists[0],
                   &lodDists[1], &flags);
            break;
        }
    }

    CAtomicModelInfo *pModelInfo;
    if (flags & 0x1000)  // a damageable object: a second atomic for its damaged state
        pModelInfo = CModelInfo::AddDamageAtomicModel(modelIndex);
    else
        pModelInfo = CModelInfo::AddAtomicModel(modelIndex);

    pModelInfo->SetLodDistance(lodDist);
    pModelInfo->SetModelName(name);
    pModelInfo->SetTexDictionary(txdName);
    SetAtomicModelInfoFlags(pModelInfo, flags);

    return modelIndex;
}

int32 CFileLoader::LoadTimeObject(const char *pLine)
{
    int32 modelIndex;
    char name[21];
    char txdName[21];
    float lodDist;
    uint32 flags;
    int32 timeOn, timeOff;

    if (sscanf(pLine, "%d %s %s %f %d %d %d", &modelIndex, name, txdName, &lodDist, &flags, &timeOn, &timeOff) != 7 ||
        lodDist < 4.0f)
    {
        int32 numberLod;
        float lodDists[2];

        if (sscanf(pLine, "%d %s %s %d", &modelIndex, name, txdName, &numberLod) != 4)
            return -1;

        switch (numberLod)
        {
        case 1:
            sscanf(pLine, "%d %s %s %d %f %d %d %d", &modelIndex, name, txdName, &numberLod, &lodDist, &flags, &timeOn,
                   &timeOff);
            break;
        case 2:
            sscanf(pLine, "%d %s %s %d %f %f %d %d %d", &modelIndex, name, txdName, &numberLod, &lodDist, &lodDists[0],
                   &flags, &timeOn, &timeOff);
            break;
        case 3:
            sscanf(pLine, "%d %s %s %d %f %f %f %d %d %d", &modelIndex, name, txdName, &numberLod, &lodDist,
                   &lodDists[0], &lodDists[1], &flags, &timeOn, &timeOff);
            break;
        }
    }

    CTimeModelInfo *pModelInfo = CModelInfo::AddTimeModel(modelIndex);
    CTimeInfo *pTimeInfo = pModelInfo->GetTimeInfo();

    pModelInfo->SetLodDistance(lodDist);
    pModelInfo->SetModelName(name);
    pModelInfo->SetTexDictionary(txdName);

    pTimeInfo->SetTimes(timeOn, timeOff);

    SetAtomicModelInfoFlags(pModelInfo, flags);

    CTimeInfo *pOtherTimeInfo = pTimeInfo->FindOtherTimeModel(name);
    if (pOtherTimeInfo)
        pOtherTimeInfo->SetOtherTimeModel(modelIndex);

    return modelIndex;
}

int32 CFileLoader::LoadWeaponObject(const char *pLine)
{
    int32 index;
    char name[21];
    char txdName[21];
    char animFileName[16];
    int32 numLods;
    float lodDist;

    sscanf(pLine, "%d %s %s %s %d %f", &index, name, txdName, animFileName, &numLods, &lodDist);

    CWeaponModelInfo *pModelInfo = CModelInfo::AddWeaponModel(index);
    pModelInfo->SetModelName(name);
    pModelInfo->SetLodDistance(lodDist);
    pModelInfo->SetTexDictionary(txdName);
    pModelInfo->SetAnimFile(animFileName);
    pModelInfo->SetColModel(&CTempColModels::ms_colModelWeapon, false);

    return index;
}

int32 CFileLoader::LoadClumpObject(const char *pLine)
{
    int32 id = -1;
    char name[24];
    char txdname[24];
    CClumpModelInfo *pModel;

    if (sscanf(pLine, "%d %s %s", &id, name, txdname) != 3)
        return -1;

    pModel = CModelInfo::AddClumpModel(id);
    pModel->SetModelName(name);
    pModel->SetTexDictionary(txdname);
    pModel->SetColModel(&CTempColModels::ms_colModelBBox, false);
    return id;
}

int32 CFileLoader::LoadAnimatedClumpObject(const char *pLine)
{
    int32 id = -1;
    char name[24];
    char txdname[24];
    char animFileName[16] = "null";
    CClumpModelInfo *pModel;
    float lodDistance = 2000.0f;
    int flags;

    if (sscanf(pLine, "%d %s %s %s %f %d", &id, name, txdname, animFileName, &lodDistance, &flags) != 6)
        return -1;

    pModel = CModelInfo::AddClumpModel(id);
    pModel->SetModelName(name);
    pModel->SetTexDictionary(txdname);
    pModel->SetLodDistance(lodDistance);
    pModel->SetAnimFile(animFileName);

    SetClumpModelInfoFlags(pModel, flags);

    if (strcmp(animFileName, "null"))
        pModel->SetIsAnimated(true);
    return id;
}

int32 CFileLoader::LoadPathHeader(const char *pLine, int32 &type)
{
    char *PathName[21];  // the DWARF's type: an array of pointers, used as the name's (large enough) buffer
    int32 nPathIndex;

    sscanf(pLine, "%d %d %s", &type, &nPathIndex, PathName);
    return nPathIndex;
}

void CFileLoader::LoadGarage(const char *pLine)
{
    float x1, y1, z1;
    float x2, y2;
    float x3, y3;
    float ztop;
    int32 flag;
    int32 type;
    char cBuffer[8];

    if (sscanf(pLine, "%f %f %f %f %f %f %f %f %d %d %s", &x1, &y1, &z1, &x2, &y2, &x3, &y3, &ztop, &flag, &type,
               cBuffer) == 11)
        CGarages::AddOne(x1, y1, z1, x2, y2, x3, y3, ztop, type, 0, cBuffer, flag);
}

void CFileLoader::LoadStuntJump(const char *pLine)
{
    float fCamX, fCamY, fCamZ;
    float fStartMinX, fStartMinY, fStartMinZ;
    float fStartMaxX, fStartMaxY, fStartMaxZ;
    float fEndMinX, fEndMinY, fEndMinZ;
    float fEndMaxX, fEndMaxY, fEndMaxZ;
    int32 iScore;

    if (sscanf(pLine, "%f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %d", &fStartMinX, &fStartMinY, &fStartMinZ,
               &fStartMaxX, &fStartMaxY, &fStartMaxZ, &fEndMinX, &fEndMinY, &fEndMinZ, &fEndMaxX, &fEndMaxY, &fEndMaxZ,
               &fCamX, &fCamY, &fCamZ, &iScore) == 16)
    {
        CStuntJumpManager::AddOne(
            CBoundBox(CVector(fStartMinX, fStartMinY, fStartMinZ), CVector(fStartMaxX, fStartMaxY, fStartMaxZ)),
            CBoundBox(CVector(fEndMinX, fEndMinY, fEndMinZ), CVector(fEndMaxX, fEndMaxY, fEndMaxZ)),
            CVector(fCamX, fCamY, fCamZ), iScore);
    }
}

void CFileLoader::LoadCarGenerator(const char *pLine, int32 level)
{
    CFileCarGenerator carGen;

    if (sscanf(pLine, "%f %f %f %f %d %d %d %d %d %d %d %d", &carGen.m_x, &carGen.m_y, &carGen.m_z, &carGen.m_r,
               &carGen.m_modelID, &carGen.m_col1, &carGen.m_col2, &carGen.m_flagVal, &carGen.m_alarmChance,
               &carGen.m_lockedChance, &carGen.m_minDelay, &carGen.m_maxDelay) == 12)
        LoadCarGenerator(&carGen, level);
}

void CFileLoader::LoadZone(const char *pLine)
{
    char name[21];
    char text_label[10];
    RwV3d min, max;
    int32 type;
    int32 level;

    if (sscanf(pLine, "%s %d %f %f %f %f %f %f %d %s", name, &type, &min.x, &min.y, &min.z, &max.x, &max.y, &max.z,
               &level, text_label) == 10)
        CTheZones::CreateZone(name, (eZoneType)type, min.x, min.y, min.z, max.x, max.y, max.z, (eLevelName)level,
                              text_label);
}

void CFileLoader::LoadCullZone(const char *pLine)
{
    CVector posn;
    float Vec1X, Vec1Y, MinZ, Vec2X, Vec2Y, MaxZ;
    int32 Flags;
    int32 wantedLevelDrop = 0;
    float MirrorNormalX, MirrorNormalY, MirrorNormalZ, MirrorV;

    if (sscanf(pLine, "%f %f %f %f %f %f %f %f %f %d %f %f %f %f", &posn.x, &posn.y, &posn.z, &Vec1X, &Vec1Y, &MinZ,
               &Vec2X, &Vec2Y, &MaxZ, &Flags, &MirrorNormalX, &MirrorNormalY, &MirrorNormalZ, &MirrorV) == 14)
    {
        CCullZones::AddMirrorAttributeZone(posn, Vec1X, Vec1Y, MinZ, Vec2X, Vec2Y, MaxZ, Flags, MirrorV, MirrorNormalX,
                                           MirrorNormalY, MirrorNormalZ);
    }
    else
    {
        sscanf(pLine, "%f %f %f %f %f %f %f %f %f %d %d", &posn.x, &posn.y, &posn.z, &Vec1X, &Vec1Y, &MinZ, &Vec2X,
               &Vec2Y, &MaxZ, &Flags, &wantedLevelDrop);
        CCullZones::AddCullZone(posn, Vec1X, Vec1Y, MinZ, Vec2X, Vec2Y, MaxZ, Flags, wantedLevelDrop);
    }
}

void CFileLoader::LoadOcclusionVolume(const char *pLine, const char *pFilename)
{
    CVector posn;
    float width, length, height;
    float zRot, yRot = 0.0f, xRot = 0.0f;
    Int32 flags = 0;

    sscanf(pLine, "%f %f %f %f %f %f %f %f %f %d ", &posn.x, &posn.y, &posn.z, &width, &length, &height, &zRot, &yRot,
           &xRot, &flags);

    posn.z += height * 0.5f;

    bool bInterior = false;

    Int32 StrLength = strlen(pFilename);
    if (pFilename[StrLength - 7] == 'i' && pFilename[StrLength - 6] == 'n' && pFilename[StrLength - 5] == 't')
        bInterior = true;

    COcclusion::AddOne(posn.x, posn.y, posn.z, width, length, height, zRot, yRot, xRot, flags, bInterior);
}

void CFileLoader::LoadAudioZone(const char *pLine)
{
    char Name[16];
    Int32 Sound, Active;
    float MinCoorsX, MinCoorsY, MinCoorsZ;
    float MaxCoorsX, MaxCoorsY, MaxCoorsZ;
    float Range;

    if (sscanf(pLine, "%s %d %d %f %f %f %f %f %f", Name, &Sound, &Active, &MinCoorsX, &MinCoorsY, &MinCoorsZ,
               &MaxCoorsX, &MaxCoorsY, &MaxCoorsZ) == 9)
    {
        CAudioZones::RegisterAudioBox(Name, Sound, Active != 0, MinCoorsX, MinCoorsY, MinCoorsZ, MaxCoorsX, MaxCoorsY,
                                      MaxCoorsZ);
    }
    else
    {
        sscanf(pLine, "%s %d %d %f %f %f %f", Name, &Sound, &Active, &MinCoorsX, &MinCoorsY, &MinCoorsZ, &Range);
        CAudioZones::RegisterAudioSphere(Name, Sound, Active != 0, MinCoorsX, MinCoorsY, MinCoorsZ, Range);
    }
}
