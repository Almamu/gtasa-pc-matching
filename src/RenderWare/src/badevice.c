#include "plcore/badevice.h"

#include <string.h>

#include "bacamera.h"
#include "baraster.h"
#include "plcore/baerr.h"
#include "plcore/bafsys.h"
#include "plcore/bamatrix.h"
#include "plcore/bamemory.h"
#include "plcore/bastream.h"
#include "plcore/batkreg.h"
#include "plcore/bavector.h"

/* not declared by the SDK's headers, and their own files have no header here yet (Android's declarations) */
RwBool _rwMemoryOpen(const RwMemoryFunctions *memFuncs);
void _rwMemoryClose(void);
void _rwFreeListEnable(RwBool enable);
RwFreeList *_rwFreeListFreeReal(RwFreeList *freeList, void *pData);
RwDevice *_rwDeviceGetHandle(void);
RwBool _rwPipeAttach(void);
void *_rwColorOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rwColorClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rwMatrixOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rwMatrixClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rwFrameOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rwFrameClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rwImageOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rwImageClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rwTextureOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rwTextureClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rwRenderPipelineOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rwRenderPipelineClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rwChunkGroupOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rwChunkGroupClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rwIm3DOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rwIm3DClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rwResourcesOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rwResourcesClose(void *instance, RwInt32 offset, RwInt32 size);

static RwUInt32 engineInstancesOpened;

static RwPluginRegistry engineTKList = {sizeof(RwGlobals), sizeof(RwGlobals), 0, 0, NULL, NULL};

void *RwEngineInstance;

static RwGlobals staticGlobals;

/* _rwMsbBit follows engineTKList in the SDK object's .data (and in the game's), but has no label of its own there yet */

#ifdef NONMATCHING
/* FAKEMATCH (#501): a plain static function in Android, inlined into RwEngineInit by the SDK's compiler; cl only does that
   as __forceinline. Only RwEngineInit, a draft, uses it */
static __forceinline RwBool CorePluginAttach(void)
{
    RwInt32 state = 0;

    /* sizes of rwFrameGlobals (4), rwImageGlobals (0x220), rwTextureGlobals (0x34) and the chunk group module's globals
       (4), which aren't declared here yet */
    state |= RwEngineRegisterPlugin(sizeof(rwErrorGlobals), rwID_ERRORMODULE, _rwErrorOpen, _rwErrorClose);
    state |= RwEngineRegisterPlugin(sizeof(rwVectorGlobals), rwID_VECTORMODULE, _rwVectorOpen, _rwVectorClose);
    state |= RwEngineRegisterPlugin(0, rwID_COLORMODULE, _rwColorOpen, _rwColorClose);
    state |= RwEngineRegisterPlugin(sizeof(rwMatrixGlobals), rwID_MATRIXMODULE, _rwMatrixOpen, _rwMatrixClose);
    state |= RwEngineRegisterPlugin(4, rwID_FRAMEMODULE, _rwFrameOpen, _rwFrameClose);
    state |=
        RwEngineRegisterPlugin(sizeof(rwStreamGlobals), rwID_STREAMMODULE, _rwStreamModuleOpen, _rwStreamModuleClose);
    state |= RwEngineRegisterPlugin(sizeof(rwCameraGlobals), rwID_CAMERAMODULE, _rwCameraOpen, _rwCameraClose);
    state |= RwEngineRegisterPlugin(0x220, rwID_IMAGEMODULE, _rwImageOpen, _rwImageClose);
    state |= RwEngineRegisterPlugin(sizeof(rwRasterGlobals), rwID_RASTERMODULE, _rwRasterOpen, _rwRasterClose);
    state |= RwEngineRegisterPlugin(0x34, rwID_TEXTUREMODULE, _rwTextureOpen, _rwTextureClose);
    state |=
        RwEngineRegisterPlugin(sizeof(rwPipeGlobals), rwID_PIPEMODULE, _rwRenderPipelineOpen, _rwRenderPipelineClose);
    state |= RwEngineRegisterPlugin(4, rwID_CHUNKGROUPMODULE, _rwChunkGroupOpen, _rwChunkGroupClose);
    state |= _rwPipeAttach();
    state |= RwEngineRegisterPlugin(sizeof(rwImmediGlobals), rwID_IMMEDIATEMODULE, _rwIm3DOpen, _rwIm3DClose);
    state |=
        RwEngineRegisterPlugin(sizeof(rwResourcesGlobals), rwID_RESOURCESMODULE, _rwResourcesOpen, _rwResourcesClose);

    /* each registration returns its offset, or -1 on failure: OR-ing them leaves the sign bit set if any failed */
    return state >= 0;
}
#endif

#ifdef NONMATCHING
/* the SDK's badevice.obj (48 build 9044) has the game's bytes: it loads RwEngineInstance before fl->entrySize, cl 13 after it */
static void *MallocWrapper(RwFreeList *fl, RwUInt32 hint)
{
    return RwMalloc(fl->entrySize, hint);
}
#endif

#ifdef NONMATCHING
/* matches byte for byte, but it's static and only RwEngineInit (a draft) refers to it, so the matching build doesn't
   emit it */
static RwFreeList *FreeWrapper(RwFreeList *fl, void *pData)
{
    RwFree(pData);

    return fl;
}
#endif

#ifdef NONMATCHING
/* FAKEMATCH (#501): a plain static function in Android, inlined into RwEngineOpen by the SDK's compiler; cl only does that
   as __forceinline. Only RwEngineOpen, a draft, uses it */
static __forceinline RwBool EngineOpen(RwDevice *device, RwEngineOpenParams *initParams)
{
    RwEngineInstance = RwMalloc(engineTKList.sizeOfStruct, rwMEMHINTDUR_GLOBAL);
    if (RwEngineInstance)
    {
        void *instance = RwEngineInstance;

        memcpy(instance, &staticGlobals, sizeof(RwGlobals));

        _rwDeviceSystemRequest(device, rwDEVICESYSTEMREGISTER, &RWSRCGLOBAL(dOpenDevice), &RWSRCGLOBAL(memoryFuncs), 0);

        if (_rwDeviceSystemRequest(device, rwDEVICESYSTEMOPEN, NULL, initParams, 0))
        {
            _rwDeviceSystemRequest(device, rwDEVICESYSTEMSTANDARDS, RWSRCGLOBAL(stdFunc), NULL,
                                   sizeof(RWSRCGLOBAL(stdFunc)) / sizeof(RwStandardFunc));

            engineInstancesOpened++;

            return TRUE;
        }

        RwEngineInstance = &staticGlobals;

        memcpy(&staticGlobals, instance, sizeof(RwGlobals));

        RwFree(instance);

        return FALSE;
    }

    /* PC's puts the static globals back, which Android's doesn't */
    RwEngineInstance = &staticGlobals;

    RWERRORCORE((E_RW_NOMEM, engineTKList.sizeOfStruct));

    return FALSE;
}
#endif

/* FAKEMATCH (#501): cl inlines this into every caller in the file, the SDK's compiler and the game don't */
#pragma auto_inline(off)
RwBool _rwDeviceSystemRequest(RwDevice *device, RwInt32 requestID, void *pOut, void *pInOut, RwInt32 numIn)
{
    RwBool result;

    result = device->fpSystem(requestID, pOut, pInOut, numIn);
    if (!result)
    {
        /* requests the device doesn't handle: the defaults for a device with a single sub system */
        switch (requestID)
        {
        case rwDEVICESYSTEMGETNUMSUBSYSTEMS:
            *(RwInt32 *)pOut = 1;
            result = TRUE;
            break;

        case rwDEVICESYSTEMGETSUBSYSTEMINFO:
            result = (numIn == 0);
            if (result)
            {
                RwSubSystemInfo *subSystemInfo = (RwSubSystemInfo *)pOut;

                rwstrcpy(subSystemInfo->name, RWSTRING("Only rendering sub system"));
            }
            break;

        case rwDEVICESYSTEMGETCURRENTSUBSYSTEM:
            *(RwInt32 *)pOut = 0;
            result = TRUE;
            break;

        case rwDEVICESYSTEMSETSUBSYSTEM:
            result = (numIn == 0);
            break;

        case rwDEVICESYSTEMFINALIZESTART:
        case rwDEVICESYSTEMINITIATESTOP:
            result = TRUE;
            break;

        default:
            break;
        }

        if (!result)
        {
            RWERRORCORE((E_RW_SYSTEMREQUEST, requestID));
        }
    }

    return result;
}
#pragma auto_inline(on)

RwUInt32 _rwGetNumEngineInstances(void)
{
    return engineInstancesOpened;
}

RwUInt32 RwEngineGetVersion(void)
{
    return rwLIBRARYCURRENTVERSION;
}

RwInt32 RwEngineRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor initCB,
                               RwPluginObjectDestructor termCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlugin(&engineTKList, size, pluginID, initCB, termCB, NULL);

    return plug;
}

RwInt32 RwEngineGetPluginOffset(RwUInt32 pluginID)
{
    RwInt32 offset;

    offset = _rwPluginRegistryGetPluginOffset(&engineTKList, pluginID);

    return offset;
}

RwInt32 RwEngineGetNumSubSystems(void)
{
    RwInt32 numSubSystems = 1;

    /* PC's doesn't test the result, as Android's does */
    _rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETNUMSUBSYSTEMS, &numSubSystems, NULL, 0);

    return numSubSystems;
}

#ifdef NONMATCHING
/* the SDK's badevice.obj (48 build 9044) has the game's bytes: it returns the request's 0 on failure (test, jne), where cl 13 makes the
   result branchless (neg, sbb, and), also with the test inverted or a result local */
RwSubSystemInfo *RwEngineGetSubSystemInfo(RwSubSystemInfo *subSystemInfo, RwInt32 subSystemIndex)
{
    if (!_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETSUBSYSTEMINFO, subSystemInfo, NULL,
                                subSystemIndex))
    {
        return NULL;
    }

    return subSystemInfo;
}
#endif

RwInt32 RwEngineGetCurrentSubSystem(void)
{
    RwInt32 subSystemNumber;

    if (_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETCURRENTSUBSYSTEM, &subSystemNumber, NULL,
                                0))
    {
        return subSystemNumber;
    }

    return -1;
}

RwBool RwEngineSetSubSystem(RwInt32 subSystemIndex)
{
    if (!_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMSETSUBSYSTEM, NULL, NULL, subSystemIndex))
    {
        return FALSE;
    }

    return TRUE;
}

RwInt32 RwEngineGetNumVideoModes(void)
{
    RwInt32 numModes;

    if (_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETNUMMODES, &numModes, NULL, 0))
    {
        return numModes;
    }

    return -1;
}

#ifdef NONMATCHING
/* the SDK's badevice.obj (48 build 9044) has the game's bytes: it returns the request's 0 on failure (test, jne), where cl 13 makes the
   result branchless (neg, sbb, and), also with the test inverted or a result local */
RwVideoMode *RwEngineGetVideoModeInfo(RwVideoMode *modeinfo, RwInt32 modeIndex)
{
    if (!_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETMODEINFO, modeinfo, NULL, modeIndex))
    {
        return NULL;
    }

    return modeinfo;
}
#endif

RwInt32 RwEngineGetCurrentVideoMode(void)
{
    RwInt32 curMode;

    if (_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETMODE, &curMode, NULL, 0))
    {
        return curMode;
    }

    return -1;
}

RwBool RwEngineSetVideoMode(RwInt32 modeIndex)
{
    if (!_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMUSEMODE, NULL, NULL, modeIndex))
    {
        return FALSE;
    }

    return TRUE;
}

RwInt32 RwEngineGetTextureMemorySize(void)
{
    RwInt32 texMem;

    if (_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETTEXMEMSIZE, &texMem, NULL, 0))
    {
        return texMem;
    }

    return -1;
}

RwInt32 RwEngineGetMaxTextureSize(void)
{
    RwInt32 maxTexSize;

    if (_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETMAXTEXTURESIZE, &maxTexSize, NULL, 0))
    {
        return maxTexSize;
    }

    return -1;
}

RwBool RwEngineSetFocus(RwBool enable)
{
    if (!_rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMFOCUS, NULL, NULL, enable))
    {
        return FALSE;
    }

    return TRUE;
}

RwMetrics *RwEngineGetMetrics(void)
{
    return RWSRCGLOBAL(metrics);
}

#ifdef NONMATCHING
/* the SDK's badevice.obj (48 build 9044) has the game's bytes: it loads RwEngineInstance into eax and keeps lea esi, [eax + 0x10], and
   rotates eax, ecx, edx for the later loads, where cl 13 loads straight into esi (add esi, 0x10) */
RwBool RwEngineStop(void)
{
    RwBool result;
    RwDevice *const device = &RWSRCGLOBAL(dOpenDevice);

    _rwDeviceSystemRequest(device, rwDEVICESYSTEMINITIATESTOP, NULL, NULL, 0);

    _rwPluginRegistryDeInitObject(&engineTKList, RwEngineInstance);

    result = _rwDeviceSystemRequest(device, rwDEVICESYSTEMSTOP, NULL, NULL, 0);
    if (result)
    {
        RWSRCGLOBAL(engineStatus) = rwENGINESTATUSOPENED;
    }

    return result;
}
#endif

#ifdef NONMATCHING
/* the SDK's badevice.obj (48 build 9044) has the game's bytes: it loads RwEngineInstance into eax and keeps lea esi, [eax + 0x10], and
   rotates eax, ecx, edx for the later loads, where cl 13 loads straight into esi (add esi, 0x10) */
RwBool RwEngineStart(void)
{
    RwDevice *const device = &RWSRCGLOBAL(dOpenDevice);

    if (_rwDeviceSystemRequest(device, rwDEVICESYSTEMSTART, NULL, NULL, 0))
    {
        if (_rwPluginRegistryInitObject(&engineTKList, RwEngineInstance))
        {
            RwImageSetGamma(RWSRCGLOBAL(dOpenDevice).gammaCorrection);

            _rwDeviceSystemRequest(device, rwDEVICESYSTEMFINALIZESTART, NULL, NULL, 0);

            RWSRCGLOBAL(engineStatus) = rwENGINESTATUSSTARTED;

            return TRUE;
        }

        _rwDeviceSystemRequest(device, rwDEVICESYSTEMSTOP, NULL, NULL, 0);
    }

    return FALSE;
}
#endif

#ifdef NONMATCHING
/* the SDK's badevice.obj (48 build 9044) has the game's bytes: it loads RwEngineInstance for engineStatus into ecx before the
   decrement, cl 13 into eax after it (a byte shorter); swapping the two statements moves the store too */
RwBool RwEngineClose(void)
{
    RwBool result = FALSE;
    RwDevice *target = &RWSRCGLOBAL(dOpenDevice);

    result = _rwDeviceSystemRequest(target, rwDEVICESYSTEMCLOSE, NULL, NULL, 0);
    if (result)
    {
        void *instance = RwEngineInstance;

        RwEngineInstance = &staticGlobals;

        memcpy(&staticGlobals, instance, sizeof(RwGlobals));

        RwFree(instance);

        engineInstancesOpened--;
        RWSRCGLOBAL(engineStatus) = rwENGINESTATUSINITED;
    }

    return result;
}
#endif

#ifdef NONMATCHING
/* the SDK's badevice.obj (48 build 9044) has the game's bytes: it pushes ebx with the other three registers on entry, where cl 13
   pushes it only before _rwDeviceGetHandle, so the frame offsets and epilogues differ (also with device declared at the top).
   With EngineOpen inlined, the rest is the same */
RwBool RwEngineOpen(RwEngineOpenParams *initParams)
{
    RwBool result = FALSE;

    if (!RwEngineInstance)
    {
        RwEngineInstance = &staticGlobals;
    }

    result = (RWSRCGLOBAL(engineStatus) == rwENGINESTATUSINITED);
    if (result)
    {
        result = (initParams != NULL);
        if (result)
        {
            RwDevice *const device = _rwDeviceGetHandle();

            result = (NULL != device);
            if (result)
            {
                result = EngineOpen(device, initParams);
                if (result)
                {
                    RWSRCGLOBAL(engineStatus) = rwENGINESTATUSOPENED;
                }
            }
        }
        else
        {
            RWERRORCORE((E_RW_NULLP));
        }
    }
    else
    {
        RWERRORCORE((E_RW_BADENGINESTATE));
    }

    return result;
}
#endif

RwBool RwEngineTerm(void)
{
    RwBool result = (engineInstancesOpened == 0);

    if (result)
    {
        _rwPluginRegistryClose();
        _rwFileSystemClose();
        _rwMemoryClose();

        RWSRCGLOBAL(engineStatus) = rwENGINESTATUSIDLE;
    }

    return result;
}

#ifdef NONMATCHING
/* the SDK's badevice.obj (48 build 9044) has the game's bytes: it keeps one of the inlined CorePluginAttach's spilled results in
   memFuncs' argument slot, where cl 13 gives it a slot of its own (sub esp, 0x1c against 0x18). Everything else matches,
   docs/symptoms/*keeps-locals-in-argument-slots* */
RwBool RwEngineInit(const RwMemoryFunctions *memFuncs, RwUInt32 initFlags, RwUInt32 resArenaSize)
{
    RwBool result = FALSE;

    RwEngineInstance = &staticGlobals;

    if (initFlags & rwENGINEINITNOFREELISTS)
    {
        RWSRCGLOBAL(memoryAlloc) = MallocWrapper;
        RWSRCGLOBAL(memoryFree) = FreeWrapper;
        _rwFreeListEnable(FALSE);
    }
    else
    {
        RWSRCGLOBAL(memoryAlloc) = _rwFreeListAllocReal;
        RWSRCGLOBAL(memoryFree) = _rwFreeListFreeReal;
        _rwFreeListEnable(TRUE);
    }

    RWSRCGLOBAL(resArenaInitSize) = resArenaSize;

    if (RWSRCGLOBAL(engineStatus) == rwENGINESTATUSIDLE)
    {
        /* open each module in turn; on a failure, close the ones already opened, in reverse order */
        result = _rwStringOpen();
        if (result)
        {
            result = _rwMemoryOpen(memFuncs);
            if (result)
            {
                result = _rwFileSystemOpen();
                if (result)
                {
                    result = _rwPluginRegistryOpen();
                    if (result)
                    {
                        if (!CorePluginAttach())
                        {
                            result = FALSE;
                        }
                        else
                        {
                            result = _rwDeviceRegisterPlugin();
                            if (result)
                            {
                                RWSRCGLOBAL(engineStatus) = rwENGINESTATUSINITED;

                                return result;
                            }
                        }

                        _rwPluginRegistryClose();
                    }

                    _rwFileSystemClose();
                }

                _rwMemoryClose();
            }

            _rwStringClose();
        }
    }

    return result;
}
#endif
