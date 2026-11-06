#include "bacamera.h"

#include "pipe/p2/bapipe.h"
#include "plcore/baerr.h"

#define RWCAMERAGLOBAL(var) (RWPLUGINOFFSET(rwCameraGlobals, RwEngineInstance, cameraModule.globalsOffset)->var)

/* Only declared, as a C definition has the asm label's own name and the build would have two of it. Android has
 * cameraTKList = {sizeof(RwCamera), sizeof(RwCamera), 0, 0, NULL, NULL}, _rwCameraFreeListBlockSize = 4 and
 * _rwCameraFreeListPreallocBlocks = 1; the asm has {0x184, 0x184, 0, 0, NULL, NULL}, 4 and 1. */
extern RwPluginRegistry cameraTKList;

/* FAKEMATCH (#404): _rwCameraFreeListBlockSize, _rwCameraFreeListPreallocBlocks, _rwCameraFreeList and cameraModule are
 * static in Android; the tools can't handle static here yet */
extern RwInt32 _rwCameraFreeListBlockSize;
extern RwInt32 _rwCameraFreeListPreallocBlocks;
RwFreeList _rwCameraFreeList;

RwModuleInfo cameraModule;

/* RenderWare's (macros, not in the SDK headers) */
#define RwFrameGetLTMMacro(_f) (&(_f)->ltm)
/* Android tests normal < 0.0f; PC takes the sign bit (sar 31, inc), so -0.0f is 0 here */
#define rwFrustumPlaneSetClosest(p) \
    { \
        (p)->closestX = (RwUInt8)(1 + (((const RwSplitBits *)&(p)->plane.normal.x)->nInt >> 31)); \
        (p)->closestY = (RwUInt8)(1 + (((const RwSplitBits *)&(p)->plane.normal.y)->nInt >> 31)); \
        (p)->closestZ = (RwUInt8)(1 + (((const RwSplitBits *)&(p)->plane.normal.z)->nInt >> 31)); \
    }

/* FAKEMATCH (#458): CameraUpdateZShiftScale, CameraBuildPerspClipPlanes, CameraBuildParallelClipPlanes,
 * CameraBuildParallelViewMatrix and CameraSync are static in Android and the SDK's object. cl gives a static function
 * that's only called directly a register convention of its own, where the original passes the camera on the stack;
 * CameraSync is a draft, only declared in the matching build, for RwCameraCreate to take its address */
RwCamera *CameraUpdateZShiftScale(RwCamera *camera);
void CameraBuildPerspClipPlanes(RwCamera *camera);
void CameraBuildParallelClipPlanes(RwCamera *camera);
RwCamera *CameraBuildParallelViewMatrix(RwCamera *camera);
RwObjectHasFrame *CameraSync(RwObjectHasFrame *type);

RwCamera *CameraUpdateZShiftScale(RwCamera *camera)
{
    RwReal zOutInf, zOutSup;
    RwReal zInInf, zInSup;

    zOutInf = RwIm2DGetNearScreenZ();
    zOutSup = RwIm2DGetFarScreenZ();

    /* FAKEMATCH (#459): Android has if (projectionType == rwPARALLEL) with both planes loaded in each arm; only a
     * switch gives the original's sub/je, and only an already loaded plane its fld/fdivr */
    zInSup = camera->farPlane;

    switch (camera->projectionType)
    {
        case rwPARALLEL:
            zInInf = camera->nearPlane;
            break;
        default:
            zInSup = 1.0f / zInSup;
            zInInf = camera->nearPlane;
            zInInf = 1.0f / zInInf;
            break;
    }

    {
        RwReal zScale, zShift;
        RwSplitBits zInWid;
        RwReal zOutWid;
        /* keep the depth range a little inside the device's near and far screen Z */
        const RwReal zDelta = (zOutSup - zOutInf) * 0.0001f;

        zOutSup -= zDelta;
        zOutInf += zDelta;

        zOutWid = zOutSup - zOutInf;

        zInWid.nReal = zInSup - zInInf;

        zScale = zOutWid / zInWid.nReal;
        zShift = 0.5f * ((zOutSup + zOutInf) - (zScale * (zInSup + zInInf)));

        camera->zScale = zScale;
        camera->zShift = zShift;
    }

    return camera;
}

#ifdef NONMATCHING
/* The original (the SDK's own object, stamped 48 build 9044, has the same bytes) is 0x6a0 bytes against cl's 0xadd: its
 * own x87 scheduling, copies of the corners through ebp and the frame, which cl doesn't reproduce */
void CameraBuildPerspClipPlanes(RwCamera *camera)
{
    RwMatrix *cameraLTM = RwFrameGetLTMMacro(RwCameraGetFrame(camera));
    RwInt32 i;
    RwV3d vRight, vUp;
    RwV3d vTmp, vCOP, vTmp2;
    RwReal recip;

    RwV3dScale(&vCOP, &cameraLTM->right, -camera->viewOffset.x);
    RwV3dIncrementScaled(&vCOP, &cameraLTM->up, camera->viewOffset.y);

    RwV3dScale(&vRight, &cameraLTM->right, camera->viewWindow.x);
    RwV3dAdd(&vTmp, &cameraLTM->at, &vRight);
    RwV3dScale(&vUp, &cameraLTM->up, camera->viewWindow.y);
    RwV3dAdd(&vTmp, &vTmp, &vUp);

    RwV3dScale(&vRight, &vRight, 2.0f);
    RwV3dScale(&vUp, &vUp, 2.0f);

    camera->frustumCorners[0] = vTmp;
    RwV3dSub(&vTmp, &vTmp, &vRight);
    camera->frustumCorners[1] = vTmp;
    RwV3dSub(&vTmp, &vTmp, &vUp);
    camera->frustumCorners[2] = vTmp;
    RwV3dAdd(&vTmp, &vTmp, &vRight);
    camera->frustumCorners[3] = vTmp;

    for (i = 0; i < 4; i++)
    {
        RwV3dSub(&vTmp, &camera->frustumCorners[i], &vCOP);
        RwV3dAdd(&camera->frustumCorners[i], &vCOP, &cameraLTM->pos);
        RwV3dIncrementScaled(&camera->frustumCorners[i], &vTmp, camera->nearPlane);
        RwV3dAdd(&camera->frustumCorners[i + 4], &vCOP, &cameraLTM->pos);
        RwV3dIncrementScaled(&camera->frustumCorners[i + 4], &vTmp, camera->farPlane);
    }

    camera->frustumPlanes[0].plane.normal = cameraLTM->at;
    camera->frustumPlanes[0].plane.distance = RwV3dDotProduct(&camera->frustumCorners[4], &cameraLTM->at);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[0]);

    RwV3dNegate(&camera->frustumPlanes[1].plane.normal, &camera->frustumPlanes[0].plane.normal);
    camera->frustumPlanes[1].plane.distance =
        RwV3dDotProduct(&camera->frustumCorners[0], &camera->frustumPlanes[1].plane.normal);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[1]);

    RwV3dSub(&vTmp, &camera->frustumCorners[1], &camera->frustumCorners[5]);
    RwV3dSub(&vTmp2, &camera->frustumCorners[6], &camera->frustumCorners[5]);
    RwV3dCrossProduct(&camera->frustumPlanes[2].plane.normal, &vTmp, &vTmp2);
    _rwV3dNormalizeMacro(recip, &camera->frustumPlanes[2].plane.normal, &camera->frustumPlanes[2].plane.normal);
    camera->frustumPlanes[2].plane.distance =
        RwV3dDotProduct(&camera->frustumPlanes[2].plane.normal, &camera->frustumCorners[1]);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[2]);

    RwV3dSub(&vTmp2, &camera->frustumCorners[4], &camera->frustumCorners[5]);
    RwV3dCrossProduct(&camera->frustumPlanes[3].plane.normal, &vTmp2, &vTmp);
    _rwV3dNormalizeMacro(recip, &camera->frustumPlanes[3].plane.normal, &camera->frustumPlanes[3].plane.normal);
    camera->frustumPlanes[3].plane.distance =
        RwV3dDotProduct(&camera->frustumPlanes[3].plane.normal, &camera->frustumCorners[1]);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[3]);

    RwV3dSub(&vTmp, &camera->frustumCorners[3], &camera->frustumCorners[7]);
    RwV3dSub(&vTmp2, &camera->frustumCorners[4], &camera->frustumCorners[7]);
    RwV3dCrossProduct(&camera->frustumPlanes[4].plane.normal, &vTmp, &vTmp2);
    _rwV3dNormalizeMacro(recip, &camera->frustumPlanes[4].plane.normal, &camera->frustumPlanes[4].plane.normal);
    camera->frustumPlanes[4].plane.distance =
        RwV3dDotProduct(&camera->frustumPlanes[4].plane.normal, &camera->frustumCorners[3]);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[4]);

    RwV3dSub(&vTmp2, &camera->frustumCorners[6], &camera->frustumCorners[7]);
    RwV3dCrossProduct(&camera->frustumPlanes[5].plane.normal, &vTmp2, &vTmp);
    _rwV3dNormalizeMacro(recip, &camera->frustumPlanes[5].plane.normal, &camera->frustumPlanes[5].plane.normal);
    camera->frustumPlanes[5].plane.distance =
        RwV3dDotProduct(&camera->frustumPlanes[5].plane.normal, &camera->frustumCorners[3]);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[5]);
}

/* Not in the SDK's object, which has it inlined into CameraSync: cl only does that with __forceinline */
static __forceinline RwCamera *CameraBuildPerspViewMatrix(RwCamera *camera)
{
    RwReal scale;
    RwV3d vVector;
    const RwMatrix *cameraLTM = RwFrameGetLTMMacro(RwCameraGetFrame(camera));
    RwMatrix *viewMatrix = &camera->viewMatrix;

    scale = camera->recipViewWindow.x * -0.5f;
    RwV3dScale(&vVector, &cameraLTM->right, scale);
    scale = 0.5f - camera->viewOffset.x * scale;
    RwV3dIncrementScaled(&vVector, &cameraLTM->at, scale);

    viewMatrix->right.x = vVector.x;
    viewMatrix->up.x = vVector.y;
    viewMatrix->at.x = vVector.z;
    viewMatrix->pos.x = 0.5f - (scale + RwV3dDotProduct(&vVector, &cameraLTM->pos));

    scale = camera->recipViewWindow.y * -0.5f;
    RwV3dScale(&vVector, &cameraLTM->up, scale);
    scale = camera->viewOffset.y * scale + 0.5f;
    RwV3dIncrementScaled(&vVector, &cameraLTM->at, scale);

    viewMatrix->right.y = vVector.x;
    viewMatrix->up.y = vVector.y;
    viewMatrix->at.y = vVector.z;
    viewMatrix->pos.y = 0.5f - (scale + RwV3dDotProduct(&vVector, &cameraLTM->pos));

    viewMatrix->right.z = cameraLTM->at.x;
    viewMatrix->up.z = cameraLTM->at.y;
    viewMatrix->at.z = cameraLTM->at.z;
    viewMatrix->pos.z = -RwV3dDotProduct(&cameraLTM->pos, &cameraLTM->at);

    RwMatrixOptimize(viewMatrix, NULL);

    return camera;
}

/* As CameraBuildPerspClipPlanes: 0x410 bytes in the original against cl's 0x562 */
void CameraBuildParallelClipPlanes(RwCamera *camera)
{
    RwReal farPlane, nearPlane;
    RwReal width, height;
    RwMatrix *cameraLTM;
    RwReal offsetx, offsety;
    RwReal offset;
    RwV3d vTmp, vTmp2;
    RwReal recip;
    RwV3d *frustumVerts;

    frustumVerts = camera->frustumCorners;

    cameraLTM = RwFrameGetLTMMacro(RwCameraGetFrame(camera));

    width = camera->viewWindow.x;
    height = camera->viewWindow.y;

    nearPlane = camera->nearPlane;
    farPlane = camera->farPlane;

    offsetx = -camera->viewOffset.x;
    offsety = camera->viewOffset.y;

    frustumVerts[0].z = frustumVerts[1].z = frustumVerts[2].z = frustumVerts[3].z = nearPlane;
    frustumVerts[4].z = frustumVerts[5].z = frustumVerts[6].z = frustumVerts[7].z = farPlane;

    /* the view offset shears the box: none at the camera's plane (z = 1), more the further a plane is from it */
    offset = offsetx * (1.0f - nearPlane);
    frustumVerts[0].x = frustumVerts[3].x = width + offset;
    frustumVerts[1].x = frustumVerts[2].x = offset - width;

    offset = offsetx * (1.0f - farPlane);
    frustumVerts[4].x = frustumVerts[7].x = width + offset;
    frustumVerts[5].x = frustumVerts[6].x = offset - width;

    offset = (1.0f - nearPlane) * offsety;
    frustumVerts[0].y = frustumVerts[1].y = height + offset;
    frustumVerts[2].y = frustumVerts[3].y = offset - height;

    offset = (1.0f - farPlane) * offsety;
    frustumVerts[4].y = frustumVerts[5].y = height + offset;
    frustumVerts[6].y = frustumVerts[7].y = offset - height;

    RwV3dTransformPoints(frustumVerts, frustumVerts, 8, cameraLTM);

    camera->frustumPlanes[0].plane.normal = cameraLTM->at;
    camera->frustumPlanes[0].plane.distance =
        RwV3dDotProduct(&camera->frustumCorners[4], &camera->frustumPlanes[0].plane.normal);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[0]);

    RwV3dNegate(&camera->frustumPlanes[1].plane.normal, &camera->frustumPlanes[0].plane.normal);
    camera->frustumPlanes[1].plane.distance =
        RwV3dDotProduct(&camera->frustumCorners[0], &camera->frustumPlanes[1].plane.normal);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[1]);

    RwV3dSub(&vTmp, &camera->frustumCorners[1], &camera->frustumCorners[5]);
    RwV3dSub(&vTmp2, &camera->frustumCorners[6], &camera->frustumCorners[5]);
    RwV3dCrossProduct(&camera->frustumPlanes[2].plane.normal, &vTmp, &vTmp2);
    _rwV3dNormalizeMacro(recip, &camera->frustumPlanes[2].plane.normal, &camera->frustumPlanes[2].plane.normal);
    camera->frustumPlanes[2].plane.distance =
        RwV3dDotProduct(&camera->frustumPlanes[2].plane.normal, &camera->frustumCorners[1]);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[2]);

    RwV3dSub(&vTmp2, &camera->frustumCorners[4], &camera->frustumCorners[5]);
    RwV3dCrossProduct(&camera->frustumPlanes[3].plane.normal, &vTmp2, &vTmp);
    _rwV3dNormalizeMacro(recip, &camera->frustumPlanes[3].plane.normal, &camera->frustumPlanes[3].plane.normal);
    camera->frustumPlanes[3].plane.distance =
        RwV3dDotProduct(&camera->frustumPlanes[3].plane.normal, &camera->frustumCorners[1]);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[3]);

    RwV3dNegate(&camera->frustumPlanes[4].plane.normal, &camera->frustumPlanes[2].plane.normal);
    camera->frustumPlanes[4].plane.distance =
        RwV3dDotProduct(&camera->frustumPlanes[4].plane.normal, &camera->frustumCorners[3]);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[4]);

    RwV3dNegate(&camera->frustumPlanes[5].plane.normal, &camera->frustumPlanes[3].plane.normal);
    camera->frustumPlanes[5].plane.distance =
        RwV3dDotProduct(&camera->frustumPlanes[5].plane.normal, &camera->frustumCorners[3]);
    rwFrustumPlaneSetClosest(&camera->frustumPlanes[5]);
}

/* The 9044 compiler's x87 code: it loads the member before multiplying it by the scale on the stack (fld [viewOffset.x],
 * fmul st, st(2)), reloads the scale from memory and pops three registers at the end, where cl keeps the product on
 * the stack and multiplies by the member (fmul [esi + 0x78]); 0x150 bytes against cl's 0x12e */
RwCamera *CameraBuildParallelViewMatrix(RwCamera *camera)
{
    RwReal scale;
    RwV3d vVector;
    const RwMatrix *cameraLTM = RwFrameGetLTMMacro(RwCameraGetFrame(camera));
    RwMatrix *viewMatrix = &camera->viewMatrix;

    scale = camera->recipViewWindow.x * -0.5f;
    RwV3dScale(&vVector, &cameraLTM->right, scale);
    scale = -(camera->viewOffset.x * scale);
    RwV3dIncrementScaled(&vVector, &cameraLTM->at, scale);

    viewMatrix->right.x = vVector.x;
    viewMatrix->up.x = vVector.y;
    viewMatrix->at.x = vVector.z;
    viewMatrix->pos.x = 0.5f - (RwV3dDotProduct(&vVector, &cameraLTM->pos) + scale);

    scale = camera->recipViewWindow.y * -0.5f;
    RwV3dScale(&vVector, &cameraLTM->up, scale);
    scale = scale * camera->viewOffset.y;
    RwV3dIncrementScaled(&vVector, &cameraLTM->at, scale);

    viewMatrix->right.y = vVector.x;
    viewMatrix->up.y = vVector.y;
    viewMatrix->at.y = vVector.z;
    viewMatrix->pos.y = 0.5f - (scale + RwV3dDotProduct(&vVector, &cameraLTM->pos));

    viewMatrix->right.z = cameraLTM->at.x;
    viewMatrix->up.z = cameraLTM->at.y;
    viewMatrix->at.z = cameraLTM->at.z;
    viewMatrix->pos.z = -RwV3dDotProduct(&cameraLTM->pos, &cameraLTM->at);

    RwMatrixOptimize(viewMatrix, NULL);

    return camera;
}

/* As CameraBuildParallelViewMatrix, in the inlined CameraBuildPerspViewMatrix: 0x1a0 bytes against cl's 0x175 */
RwObjectHasFrame *CameraSync(RwObjectHasFrame *type)
{
    RwCamera *camera = (RwCamera *)type;

    if (camera->projectionType == rwPERSPECTIVE)
    {
        CameraBuildPerspViewMatrix(camera);
        CameraBuildPerspClipPlanes(camera);
    }
    else
    {
        CameraBuildParallelViewMatrix(camera);
        CameraBuildParallelClipPlanes(camera);
    }

    RwBBoxCalculate(&camera->frustumBoundBox, camera->frustumCorners, 8);

    return type;
}
#endif

static RwCamera *CameraEndUpdate(RwCamera *camera)
{
    RwStandardFunc CameraEndUpdateFunc;

    CameraEndUpdateFunc = RWSRCGLOBAL(stdFunc[rwSTANDARDCAMERAENDUPDATE]);

    if (CameraEndUpdateFunc(NULL, (void *)camera, 0))
    {
        RWSRCGLOBAL(curCamera) = NULL;

        return camera;
    }

    return NULL;
}

static RwCamera *CameraBeginUpdate(RwCamera *camera)
{
    RwStandardFunc CameraBeginUpdateFunc;

    RWSRCGLOBAL(curCamera) = camera;

    _rwFrameSyncDirty();

    CameraBeginUpdateFunc = RWSRCGLOBAL(stdFunc[rwSTANDARDCAMERABEGINUPDATE]);

    if (CameraBeginUpdateFunc(NULL, (void *)camera, 0))
    {
        _rwPipeInitForCamera(camera);

        return camera;
    }

    return NULL;
}

void *_rwCameraClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWCAMERAGLOBAL(cameraFreeList))
    {
        RwFreeListDestroy(RWCAMERAGLOBAL(cameraFreeList));
        RWCAMERAGLOBAL(cameraFreeList) = NULL;
    }

    cameraModule.numInstances--;

    return instance;
}

void RwCameraSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rwCameraFreeListBlockSize = blockSize;
    _rwCameraFreeListPreallocBlocks = numBlocksToPrealloc;
}

void *_rwCameraOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    cameraModule.globalsOffset = offset;

    RWCAMERAGLOBAL(cameraFreeList) =
        RwFreeListCreateAndPreallocateSpace(cameraTKList.sizeOfStruct, _rwCameraFreeListBlockSize, sizeof(RwUInt32),
                                            _rwCameraFreeListPreallocBlocks, &_rwCameraFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_CAMERA);
    if (!RWCAMERAGLOBAL(cameraFreeList))
    {
        return NULL;
    }

    cameraModule.numInstances++;

    return instance;
}

RwCamera *RwCameraEndUpdate(RwCamera *camera)
{
    RwCamera *result;

    result = camera->endUpdate(camera);

    return result;
}

RwCamera *RwCameraBeginUpdate(RwCamera *camera)
{
    return camera->beginUpdate(camera);
}

RwCamera *RwCameraSetViewOffset(RwCamera *camera, const RwV2d *offset)
{
    RwFrame *frame;

    camera->viewOffset = *offset;

    frame = RwCameraGetFrame(camera);
    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    return camera;
}

RwCamera *RwCameraSetNearClipPlane(RwCamera *camera, RwReal nearClip)
{
    RwFrame *frame;

    camera->nearPlane = nearClip;

    CameraUpdateZShiftScale(camera);

    frame = RwCameraGetFrame(camera);
    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    return camera;
}

RwCamera *RwCameraSetFarClipPlane(RwCamera *camera, RwReal farClip)
{
    RwFrame *frame;

    camera->farPlane = farClip;

    CameraUpdateZShiftScale(camera);

    frame = RwCameraGetFrame(camera);
    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    return camera;
}

#ifdef NONMATCHING
/* The original loads camera in eax and takes the planes with lea ecx, [eax + 0x94] after the mov edi, 2; cl loads it
 * in ecx and adds 0x94 to it. The SDK's object (48 build 9044) has the original's bytes */
RwFrustumTestResult RwCameraFrustumTestSphere(const RwCamera *camera, const RwSphere *sphere)
{
    const RwFrustumPlane *frustumPlane;
    RwInt32 numPlanes;
    RwFrustumTestResult result;

    result = rwSPHEREINSIDE;
    frustumPlane = camera->frustumPlanes;
    numPlanes = 6;

    while (numPlanes--)
    {
        RwReal nDot;

        nDot = RwV3dDotProduct(&sphere->center, &frustumPlane->plane.normal);
        nDot -= frustumPlane->plane.distance;

        if (nDot > sphere->radius)
        {
            return rwSPHEREOUTSIDE;
        }

        if (nDot > -sphere->radius)
        {
            result = rwSPHEREBOUNDARY;
        }

        frustumPlane++;
    }

    return result;
}
#endif

RwCamera *RwCameraClear(RwCamera *camera, RwRGBA *color, RwInt32 clearMode)
{
    RwStandardFunc CameraClearFunc;

    CameraClearFunc = RWSRCGLOBAL(stdFunc[rwSTANDARDCAMERACLEAR]);

    if (CameraClearFunc((void *)camera, (void *)color, clearMode))
    {
        return camera;
    }

    return NULL;
}

RwCamera *RwCameraShowRaster(RwCamera *camera, void *dev, RwUInt32 flags)
{
    if (RwRasterShowRaster(RwCameraGetRaster(camera), dev, flags))
    {
        return camera;
    }

    return NULL;
}

RwCamera *RwCameraSetProjection(RwCamera *camera, RwCameraProjection projection)
{
    /* the original tests the range (test, jle, cmp 2, jg), where Android has == rwPERSPECTIVE || == rwPARALLEL */
    if ((projection > rwNACAMERAPROJECTION) && (projection <= rwPARALLEL))
    {
        RwFrame *frame;

        camera->projectionType = projection;

        frame = RwCameraGetFrame(camera);
        if (frame)
        {
            RwFrameUpdateObjects(frame);
        }

        CameraUpdateZShiftScale(camera);

        return camera;
    }

    RWERRORCORE((E_RW_BADPARAM, "Invalid projection type specified"));
    return NULL;
}

RwCamera *RwCameraSetViewWindow(RwCamera *camera, const RwV2d *viewWindow)
{
    RwFrame *frame;

    /* PC has no Android's check for a zero view window here */
    camera->viewWindow = *viewWindow;
    camera->recipViewWindow.x = 1.0f / camera->viewWindow.x;
    camera->recipViewWindow.y = 1.0f / camera->viewWindow.y;

    frame = RwCameraGetFrame(camera);
    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    return camera;
}

RwInt32 RwCameraRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                               RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlugin(&cameraTKList, size, pluginID, constructCB, destructCB, copyCB);

    return plug;
}

RwInt32 RwCameraGetPluginOffset(RwUInt32 pluginID)
{
    RwInt32 offset;

    offset = _rwPluginRegistryGetPluginOffset(&cameraTKList, pluginID);

    return offset;
}

RwBool RwCameraValidatePlugins(const RwCamera *camera)
{
    return TRUE;
}

RwBool RwCameraDestroy(RwCamera *camera)
{
    _rwPluginRegistryDeInitObject(&cameraTKList, camera);

    _rwObjectHasFrameReleaseFrame(camera);

    RwFreeListFree(RWCAMERAGLOBAL(cameraFreeList), camera);

    return TRUE;
}

RwCamera *RwCameraCreate(void)
{
    RwCamera *camera;

    camera = (RwCamera *)RwFreeListAlloc(RWCAMERAGLOBAL(cameraFreeList), rwMEMHINTDUR_EVENT | rwID_CAMERA);
    if (!camera)
    {
        return NULL;
    }

    rwObjectHasFrameInitialize(camera, rwCAMERA, 0, CameraSync);

    camera->beginUpdate = CameraBeginUpdate;
    camera->endUpdate = CameraEndUpdate;

    camera->viewWindow.x = camera->viewWindow.y = 1.0f;
    camera->recipViewWindow.x = camera->recipViewWindow.y = 1.0f;

    camera->viewOffset.x = camera->viewOffset.y = 0.0f;
    camera->nearPlane = 0.05f;
    camera->farPlane = 10.0f;
    camera->fogPlane = 5.0f;

    camera->frameBuffer = NULL;
    camera->zBuffer = NULL;

    camera->projectionType = rwPERSPECTIVE;
    CameraUpdateZShiftScale(camera);

    camera->viewMatrix.flags = 0;

    _rwPluginRegistryInitObject(&cameraTKList, camera);

    return camera;
}

RwCamera *RwCameraClone(RwCamera *camera)
{
    RwCamera *oldCamera = camera;
    RwCamera *newCamera;

    newCamera = RwCameraCreate();
    if (!newCamera)
    {
        return NULL;
    }

    RwCameraSetFrame(newCamera, RwCameraGetFrame(oldCamera));

    newCamera->beginUpdate = oldCamera->beginUpdate;
    newCamera->endUpdate = oldCamera->endUpdate;

    newCamera->viewWindow.x = oldCamera->viewWindow.x;
    newCamera->viewWindow.y = oldCamera->viewWindow.y;

    newCamera->recipViewWindow.x = oldCamera->recipViewWindow.x;
    newCamera->recipViewWindow.y = oldCamera->recipViewWindow.y;

    newCamera->viewOffset.x = oldCamera->viewOffset.x;
    newCamera->viewOffset.y = oldCamera->viewOffset.y;

    newCamera->nearPlane = oldCamera->nearPlane;
    newCamera->farPlane = oldCamera->farPlane;
    newCamera->fogPlane = oldCamera->fogPlane;

    newCamera->frameBuffer = oldCamera->frameBuffer;
    newCamera->zBuffer = oldCamera->zBuffer;

    newCamera->projectionType = oldCamera->projectionType;

    CameraUpdateZShiftScale(newCamera);

    _rwPluginRegistryCopyObject(&cameraTKList, newCamera, oldCamera);

    return newCamera;
}
