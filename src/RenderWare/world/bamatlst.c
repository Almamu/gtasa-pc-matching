#include <rwcore.h>
#include <rpworld.h>

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the world plugin's ID */
#define rwPLUGIN_ID rwID_WORLDPLUGIN

#define RWERROR(ecode)                                  \
do                                                      \
{                                                       \
    RwError _rwErrorCode;                               \
                                                        \
    _rwErrorCode.pluginID = rwPLUGIN_ID;                \
    _rwErrorCode.errorCode = _rwerror ecode;            \
                                                        \
    RwErrorSet(&_rwErrorCode);                          \
}                                                       \
while (0)

/* how many entries a full material list grows by: name ours, not the original's (unconfirmed) */
#define rpMATERIALLISTGRANULARITY 20

RpMaterialList *_rpMaterialListDeinitialize(RpMaterialList *matList)
{
    RpMaterial **materialArray = matList->materials;

    if (materialArray)
    {
        RwInt32 materialCount = matList->numMaterials;
        RwInt32 nI;

        for (nI = 0; nI < materialCount; nI++)
        {
            RpMaterialDestroy(materialArray[nI]);
            materialArray[nI] = NULL;
        }

        RwFree(materialArray);
        matList->materials = NULL;
    }

    matList->numMaterials = 0;
    matList->space = 0;

    return matList;
}

RpMaterialList *_rpMaterialListInitialize(RpMaterialList *matList)
{
    matList->space = 0;
    matList->materials = NULL;
    matList->numMaterials = 0;

    return matList;
}

RpMaterial **_rpMaterialListAlloc(RwUInt32 count)
{
    RpMaterial **result;
    RwUInt32 memSize = sizeof(RpMaterial *) * count;

    result = (RpMaterial **)RwMalloc(memSize, rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_MATLIST);

    return result;
}

RpMaterialList *_rpMaterialListCopy(RpMaterialList *matListOut, const RpMaterialList *matListIn)
{
    RwInt32 i;

    matListOut->numMaterials = matListIn->numMaterials;
    matListOut->space = matListIn->space;
    matListOut->materials = NULL;

    if (matListIn->materials)
    {
        matListOut->materials = _rpMaterialListAlloc(matListOut->space);
        if (!matListOut->materials)
        {
            size_t memSize = sizeof(RpMaterial *) * matListOut->space;
            RWERROR((E_RW_NOMEM, memSize));
            return NULL;
        }

        for (i = 0; i < matListOut->numMaterials; i++)
        {
            matListOut->materials[i] = matListIn->materials[i];
            matListOut->materials[i]->refCount++;
        }

        for (; i < matListOut->space; i++)
            matListOut->materials[i] = NULL;
    }

    return matListOut;
}

RpMaterial *_rpMaterialListGetMaterial(const RpMaterialList *matList, RwInt32 matIndex)
{
    return matList->materials[matIndex];
}

RpMaterialList *_rpMaterialListSetSize(RpMaterialList *matList, RwInt32 size)
{
    if (matList->space < size)
    {
        RpMaterial **materials;
        size_t memSize = sizeof(RpMaterial *) * size;

        if (matList->materials)
            materials = (RpMaterial **)RwRealloc(matList->materials, memSize,
                                                 rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_MATLIST);
        else
            materials = (RpMaterial **)RwMalloc(memSize, rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_MATLIST);

        if (!materials)
        {
            RWERROR((E_RW_NOMEM, memSize));
            return NULL;
        }

        matList->materials = materials;
        matList->space = size;
    }

    return matList;
}

RwInt32 _rpMaterialListAppendMaterial(RpMaterialList *matList, RpMaterial *material)
{
    RpMaterial **materials;
    RwUInt32 count;
    size_t memSize;

    if (matList->space > matList->numMaterials)
    {
        matList->materials[matList->numMaterials] = material;
        material->refCount++;
        matList->numMaterials++;
    }
    else
    {
        count = matList->space + rpMATERIALLISTGRANULARITY;
        memSize = sizeof(RpMaterial *) * count;

        if (matList->materials)
            materials = (RpMaterial **)RwRealloc(matList->materials, memSize,
                                                 rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_MATLIST);
        else
            materials = _rpMaterialListAlloc(count);

        if (!materials)
        {
            RWERROR((E_RW_NOMEM, memSize));
            return -1;
        }

        matList->materials = materials;
        matList->space += rpMATERIALLISTGRANULARITY;

        materials[matList->numMaterials] = material;
        material->refCount++;
        matList->numMaterials++;
    }
    return matList->numMaterials - 1;
}

RwInt32 _rpMaterialListFindMaterialIndex(const RpMaterialList *matList, const RpMaterial *material)
{
    RwInt32 numMats = matList->numMaterials;

    while (numMats-- > 0)
    {
        if (matList->materials[numMats] == material)
            break;
    }

    return numMats;
}

static RwUInt32 MaterialListStreamGetSizeActual(const RpMaterialList *matList)
{
    RwUInt32 size = sizeof(RwInt32) + sizeof(RwInt32) * matList->numMaterials;

    return size;
}

RwUInt32 _rpMaterialListStreamGetSize(const RpMaterialList *matList)
{
    RwInt32 i;
    RwUInt32 size = rwCHUNKHEADERSIZE + MaterialListStreamGetSizeActual(matList);

    for (i = 0; i < matList->numMaterials; i++)
    {
        RwInt32 j = i;

        while (j--)
        {
            if (matList->materials[j] == matList->materials[i])
                break;
        }

        if (j < 0)
            size += RpMaterialStreamGetSize(matList->materials[i]) + rwCHUNKHEADERSIZE;
    }

    return size;
}

#ifdef NONMATCHING
/* The SDK's compiler (48 build 9044) inlines _rpMaterialListStreamGetSize here, as cl does at /d2inlS100. All that differs
 * is the three early returns: the original puts an epilogue right after
 * each test, the first two returning the call's zero in eax and the third ("xor eax, eax") shared with the loops'
 * returns, while cl sends all of them to one "xor eax, eax" epilogue at the end. */
const RpMaterialList *_rpMaterialListStreamWrite(const RpMaterialList *matList, RwStream *stream)
{
    RwInt32 i, j;

    if (!RwStreamWriteChunkHeader(stream, rwID_MATLIST, _rpMaterialListStreamGetSize(matList)))
        return NULL;

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, MaterialListStreamGetSizeActual(matList)))
        return NULL;

    if (!RwStreamWriteInt32(stream, &matList->numMaterials, sizeof(RwInt32)))
        return NULL;

    for (i = 0; i < matList->numMaterials; i++)
    {
        j = i;
        while (j--)
        {
            if (matList->materials[j] == matList->materials[i])
                break;
        }

        if (!RwStreamWriteInt32(stream, &j, sizeof(RwInt32)))
            return NULL;
    }

    for (i = 0; i < matList->numMaterials; i++)
    {
        j = i;
        while (j--)
        {
            if (matList->materials[j] == matList->materials[i])
                break;
        }

        if (j < 0)
        {
            if (!RpMaterialStreamWrite(matList->materials[i], stream))
                return NULL;
        }
    }

    return matList;
}

#endif

#ifdef NONMATCHING
/* The SDK's compiler (48 build 9044) inlines _rpMaterialListSetSize and _rpMaterialListDeinitialize here. cl inlines
 * _rpMaterialListDeinitialize by itself at /d2inlS100, and _rpMaterialListSetSize only when it's __forceinline (early=128
 * against a limit of 105). With that, all that differs is the len == 0 return: the original gives it an
 * epilogue of its own right after the test, while cl jumps to the final return's "mov eax, esi" after the loop. */
RpMaterialList *_rpMaterialListStreamRead(RwStream *stream, RpMaterialList *matList)
{
    RwInt32 len;
    RwInt32 *matindex;
    RwInt32 i;
    RwUInt32 size, version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
        return NULL;

    if (version >= rwLIBRARYBASEVERSION && version <= rwLIBRARYCURRENTVERSION)
    {
        RwBool status;

        status = RwStreamReadInt32(stream, &len, sizeof(RwInt32)) != NULL;
        if (!status)
            return NULL;

        _rpMaterialListInitialize(matList);

        if (len == 0)
            return matList;

        if (!_rpMaterialListSetSize(matList, len))
        {
            _rpMaterialListDeinitialize(matList);
            return NULL;
        }

        matindex = (RwInt32 *)RwMalloc(sizeof(RwInt32) * len, rwMEMHINTDUR_FUNCTION | rwID_MATERIALMODULE);

        status = RwStreamReadInt32(stream, matindex, sizeof(RwInt32) * len) != NULL;
        if (!status)
        {
            RwFree(matindex);
            _rpMaterialListDeinitialize(matList);
            return NULL;
        }

        for (i = 0; i < len; i++)
        {
            RpMaterial *material;

            if (matindex[i] < 0)
            {
                if (RwStreamFindChunk(stream, rwID_MATERIAL, NULL, &version))
                {
                    if (version >= rwLIBRARYBASEVERSION && version <= rwLIBRARYCURRENTVERSION)
                    {
                        material = RpMaterialStreamRead(stream);
                        if (!material)
                        {
                            RwFree(matindex);
                            _rpMaterialListDeinitialize(matList);
                            return NULL;
                        }
                    }
                    else
                    {
                        RWERROR((E_RW_BADVERSION));
                        RwFree(matindex);
                        _rpMaterialListDeinitialize(matList);
                        return NULL;
                    }
                }
                else
                {
                    RwFree(matindex);
                    _rpMaterialListDeinitialize(matList);
                    return NULL;
                }
            }
            else
            {
                material = _rpMaterialListGetMaterial(matList, matindex[i]);
                material->refCount++;
            }

            _rpMaterialListAppendMaterial(matList, material);
            RpMaterialDestroy(material);
        }

        RwFree(matindex);

        return matList;
    }

    RWERROR((E_RW_BADVERSION));
    return NULL;
}
#endif
