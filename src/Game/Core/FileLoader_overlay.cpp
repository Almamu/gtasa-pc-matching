#include "FileLoader.h"
#include "Debug.h"
#include "../ModelInfo/AtomicModelInfo.h"
#include "../ModelInfo/ClumpModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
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
