// The renderer until phase 2: a RenderWare device that draws nothing, and the D3D9 pieces the generic code calls.
//
// This stands where Android's RWMBR GL driver (driver/mbr, rq, rq/es2, gl2toes2) will (docs/linux-port.md#renderer):
// _rwDeviceGetHandle's device, the D3D9 driver's entry points other units of RenderWare and the game call, and the
// game's own D3D9 units (Pipes/MBR, TexturePool, StencilShadows). Everything here answers as a device would that
// accepts every request and shows nothing:
//  - video modes are the window layer's (PortWindowGetVideoModes; setting one is PortWindowSetVideoMode), and
//    RwCameraShowRaster ends a frame there;
//  - rasters get memory of their own, so locking one works, and native textures are read past, each giving a texture
//    of its name on a 1x1 raster;
//  - pipelines and nodes are empty, immediate mode renders nothing.
// The game's pipelines' plugin data (the night vertex colours, the env map's) aren't registered: their stream chunks
// are skipped as unknown plugins' are, and GetExtraVertColourPtr has nothing to give.
#include <rwcore.h>
#include <rpworld.h>
#include <rpmatfx.h>
#include <rpskin.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <map>

#include "../platform/platform.h"

extern "C" {
#include "plugin/skin2/skin.h"
RwDevice *_rwDeviceGetHandle(void);
}

#include "Maths/Vector.h"
#include "Pipes/MBR/CustomBuildingDNPipeline.h"
#include "Pipes/MBR/CustomBuildingPipeline.h"
#include "Pipes/MBR/CustomCarEnvMapPipeline.h"
#include "Renderer/StencilShadows.h"
#include "Renderer/clouds.h"
#include "RwStuff/TexturePool.h"
#include "Core/Pad.h"

namespace {

const int MAX_MODES = 64;
PortVideoMode modes[MAX_MODES];
int numModes = -1;
int currentMode;

std::map<RwRaster *, RwUInt8 *> rasterMemory;

void ListModes()
{
    if (numModes < 0)
        numModes = PortWindowGetVideoModes(modes, MAX_MODES);
}

RwBool NullTrue(void *, void *, RwInt32) { return TRUE; }

RwBool RasterCreate(void *, void *rasterIn, RwInt32 flags)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    raster->cType = (RwUInt8)(flags & rwRASTERTYPEMASK);
    raster->cFormat = (RwUInt8)((flags & rwRASTERFORMATMASK) >> 8);
    raster->cFlags = (RwUInt8)(flags & ~(rwRASTERTYPEMASK | rwRASTERFORMATMASK));
    if (raster->depth == 0)
        raster->depth = 32;
    if (raster->cType == rwRASTERTYPECAMERA || raster->cType == rwRASTERTYPEZBUFFER) {
        if (raster->width == 0 || raster->height == 0) {
            raster->width = RwEngineGetCurrentVideoMode() >= 0 && numModes > 0 ? modes[currentMode].width : 640;
            raster->height = numModes > 0 ? modes[currentMode].height : 480;
        }
        raster->stride = 0;
        return TRUE;
    }
    raster->stride = raster->width * (raster->depth / 8);
    if (!(flags & rwRASTERDONTALLOCATE) && raster->width > 0 && raster->height > 0)
        rasterMemory[raster] = (RwUInt8 *)calloc((size_t)raster->stride * raster->height, 1);
    return TRUE;
}

RwBool RasterDestroy(void *, void *rasterIn, RwInt32)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    std::map<RwRaster *, RwUInt8 *>::iterator found = rasterMemory.find(raster);
    if (found != rasterMemory.end()) {
        free(found->second);
        rasterMemory.erase(found);
    }
    return TRUE;
}

RwBool RasterLock(void *pixelsOut, void *rasterIn, RwInt32)
{
    RwRaster *raster = (RwRaster *)rasterIn;
    RwUInt8 *&memory = rasterMemory[raster];
    if (!memory) {
        size_t stride = raster->stride ? raster->stride : 4;
        memory = (RwUInt8 *)calloc(stride * (raster->height ? raster->height : 1), 1);
    }
    raster->cpPixels = memory;
    *(RwUInt8 **)pixelsOut = memory;
    return TRUE;
}

RwBool RasterUnlock(void *, void *rasterIn, RwInt32)
{
    ((RwRaster *)rasterIn)->cpPixels = NULL;
    return TRUE;
}

RwBool RasterShow(void *, void *, RwInt32 flags)
{
    PortWindowSwap((flags & rwRASTERFLIPWAITVSYNC) != 0);
    return TRUE;
}

RwBool RGBToPixel(void *pixelOut, void *colourIn, RwInt32)
{
    const RwRGBA *colour = (const RwRGBA *)colourIn;
    *(RwUInt32 *)pixelOut = ((RwUInt32)colour->alpha << 24) | ((RwUInt32)colour->red << 16) |
                            ((RwUInt32)colour->green << 8) | colour->blue;
    return TRUE;
}

RwBool PixelToRGB(void *colourOut, void *pixelIn, RwInt32)
{
    RwUInt32 pixel = *(const RwUInt32 *)pixelIn;
    RwRGBA *colour = (RwRGBA *)colourOut;
    colour->alpha = (RwUInt8)(pixel >> 24);
    colour->red = (RwUInt8)(pixel >> 16);
    colour->green = (RwUInt8)(pixel >> 8);
    colour->blue = (RwUInt8)pixel;
    return TRUE;
}

RwBool ImageFindRasterFormat(void *rasterOut, void *imageIn, RwInt32 flags)
{
    RwRaster *raster = (RwRaster *)rasterOut;
    RwImage *image = (RwImage *)imageIn;
    raster->width = RwImageGetWidth(image);
    raster->height = RwImageGetHeight(image);
    raster->depth = 32;
    raster->cType = (RwUInt8)(flags & rwRASTERTYPEMASK);
    raster->cFormat = (RwUInt8)(rwRASTERFORMAT8888 >> 8);
    return TRUE;
}

RwBool TextureSetRaster(void *textureIn, void *rasterIn, RwInt32)
{
    ((RwTexture *)textureIn)->raster = (RwRaster *)rasterIn;
    return TRUE;
}

RwBool GetMipLevels(void *countOut, void *, RwInt32)
{
    *(RwInt32 *)countOut = 1;
    return TRUE;
}

RwBool SubRaster(void *subIn, void *parentIn, RwInt32)
{
    RwRaster *sub = (RwRaster *)subIn;
    sub->parent = ((RwRaster *)parentIn)->parent;
    return TRUE;
}

// PC's native textures (d3d9texdic.c's format): the struct chunk starts with the platform id, the filter and
// addressing, then the name and the mask's name; the rest (format, size, levels, pixels) is skipped
RwBool NativeTextureRead(void *streamIn, void *textureOut, RwInt32)
{
    RwStream *stream = (RwStream *)streamIn;
    RwUInt32 length, version;
    struct {
        RwUInt32 id;
        RwUInt32 filterAndAddress;
        RwChar name[32];
        RwChar mask[32];
    } header;
    if (!RwStreamFindChunk(stream, rwID_STRUCT, &length, &version) || length < sizeof(header))
        return FALSE;
    if (RwStreamRead(stream, &header, sizeof(header)) != sizeof(header))
        return FALSE;
    if (!RwStreamSkip(stream, length - sizeof(header)))
        return FALSE;
    RwRaster *raster = RwRasterCreate(1, 1, 32, rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
    if (!raster)
        return FALSE;
    RwTexture *texture = RwTextureCreate(raster);
    if (!texture) {
        RwRasterDestroy(raster);
        return FALSE;
    }
    header.name[31] = header.mask[31] = '\0';
    RwTextureSetName(texture, header.name);
    RwTextureSetMaskName(texture, header.mask);
    RwTextureSetFilterMode(texture, (RwTextureFilterMode)(header.filterAndAddress & 0xff));
    RwTextureSetAddressingU(texture, (RwTextureAddressMode)((header.filterAndAddress >> 8) & 0xf));
    RwTextureSetAddressingV(texture, (RwTextureAddressMode)((header.filterAndAddress >> 12) & 0xf));
    *(RwTexture **)textureOut = texture;
    return TRUE;
}

RwBool NativeTextureGetSize(void *sizeOut, void *, RwInt32)
{
    *(RwUInt32 *)sizeOut = 0;
    return TRUE;
}

RwBool Standards(void *out, RwInt32 count)
{
    RwStandardFunc *functions = (RwStandardFunc *)out;
    for (RwInt32 i = 0; i < count; i++)
        functions[i] = NullTrue;
    struct {
        int id;
        RwStandardFunc function;
    } table[] = {
        {rwSTANDARDRASTERCREATE, RasterCreate},
        {rwSTANDARDRASTERDESTROY, RasterDestroy},
        {rwSTANDARDRASTERLOCK, RasterLock},
        {rwSTANDARDRASTERUNLOCK, RasterUnlock},
        {rwSTANDARDRASTERSHOWRASTER, RasterShow},
        {rwSTANDARDRGBTOPIXEL, RGBToPixel},
        {rwSTANDARDPIXELTORGB, PixelToRGB},
        {rwSTANDARDIMAGEFINDRASTERFORMAT, ImageFindRasterFormat},
        {rwSTANDARDTEXTURESETRASTER, TextureSetRaster},
        {rwSTANDARDRASTERGETMIPLEVELS, GetMipLevels},
        {rwSTANDARDRASTERSUBRASTER, SubRaster},
        {rwSTANDARDNATIVETEXTUREREAD, NativeTextureRead},
        {rwSTANDARDNATIVETEXTUREGETSIZE, NativeTextureGetSize},
    };
    for (unsigned i = 0; i < sizeof(table) / sizeof(table[0]); i++)
        if (table[i].id < count)
            functions[table[i].id] = table[i].function;
    return TRUE;
}

RwBool System(RwInt32 request, void *out, void *inOut, RwInt32 in)
{
    switch (request) {
    case rwDEVICESYSTEMREGISTER:
        *(RwDevice *)out = *_rwDeviceGetHandle();
        return TRUE;
    case rwDEVICESYSTEMGETNUMMODES:
        ListModes();
        *(RwInt32 *)out = numModes;
        return TRUE;
    case rwDEVICESYSTEMGETMODEINFO: {
        ListModes();
        if (in < 0 || in >= numModes)
            return FALSE;
        RwVideoMode *mode = (RwVideoMode *)out;
        mode->width = modes[in].width;
        mode->height = modes[in].height;
        mode->depth = modes[in].depth;
        mode->flags = modes[in].fullScreen ? rwVIDEOMODEEXCLUSIVE : (RwVideoModeFlag)0;
        mode->refRate = modes[in].refreshRate;
        mode->format = rwRASTERFORMAT8888;
        return TRUE;
    }
    case rwDEVICESYSTEMUSEMODE:
        ListModes();
        if (in < 0 || in >= numModes)
            return FALSE;
        currentMode = in;
        PortWindowSetVideoMode(modes[currentMode]);
        return TRUE;
    case rwDEVICESYSTEMGETMODE:
        *(RwInt32 *)out = currentMode;
        return TRUE;
    case rwDEVICESYSTEMSTANDARDS:
        return Standards(out, in);
    case rwDEVICESYSTEMGETNUMSUBSYSTEMS:
        *(RwInt32 *)out = 1;
        return TRUE;
    case rwDEVICESYSTEMGETSUBSYSTEMINFO:
        strcpy(((RwSubSystemInfo *)out)->name, PortWindowIsHeadless() ? "Headless" : "SDL2");
        return TRUE;
    case rwDEVICESYSTEMGETCURRENTSUBSYSTEM:
        *(RwInt32 *)out = 0;
        return TRUE;
    case rwDEVICESYSTEMGETTEXMEMSIZE:
        *(RwInt32 *)out = 256 << 20;
        return TRUE;
    case rwDEVICESYSTEMGETMAXTEXTURESIZE:
        *(RwInt32 *)out = 4096;
        return TRUE;
    case rwDEVICESYSTEMGETID:
        *(RwUInt16 *)out = rwDEVICE_NULL;
        return TRUE;
    case rwDEVICESYSTEMOPEN:
    case rwDEVICESYSTEMCLOSE:
    case rwDEVICESYSTEMSTART:
    case rwDEVICESYSTEMSTOP:
    case rwDEVICESYSTEMSETSUBSYSTEM:
    case rwDEVICESYSTEMFINALIZESTART:
    case rwDEVICESYSTEMINITIATESTOP:
    case rwDEVICESYSTEMFOCUS:
        return TRUE;
    default:
        return FALSE;
    }
}

RwBool SetRenderState(RwRenderState, void *) { return TRUE; }
RwBool GetRenderState(RwRenderState, void *value)
{
    *(RwUInt32 *)value = 0;
    return TRUE;
}
RwBool Im2DLine(RwIm2DVertex *, RwInt32, RwInt32, RwInt32) { return TRUE; }
RwBool Im2DTriangle(RwIm2DVertex *, RwInt32, RwInt32, RwInt32, RwInt32) { return TRUE; }
RwBool Im2DPrimitive(RwPrimitiveType, RwIm2DVertex *, RwInt32) { return TRUE; }
RwBool Im2DIndexedPrimitive(RwPrimitiveType, RwIm2DVertex *, RwInt32, RwImVertexIndex *, RwInt32) { return TRUE; }

// a pipeline node that passes nothing on (what the D3D9 nodes would instance and submit)
RwBool NodeBody(RxPipelineNodeInstance *, const RxPipelineNodeParam *) { return TRUE; }
RxNodeDefinition MakeNode(const char *name)
{
    RxNodeDefinition node;
    memset(&node, 0, sizeof(node));
    node.name = (RwChar *)name;
    node.nodeMethods.nodeBody = NodeBody;
    node.editable = rxNODEDEFCONST;
    return node;
}

}  // namespace

// ---- RenderWare's device and its D3D9 driver's entry points ----

extern "C" {

RwDevice *_rwDeviceGetHandle(void)
{
    static RwDevice device = {
        1.0f, System, 0.0f, 1.0f, SetRenderState, GetRenderState, Im2DLine, Im2DTriangle, Im2DPrimitive,
        Im2DIndexedPrimitive, NULL, NULL, NULL, NULL,
    };
    return &device;
}

RwBool RwD3D9DeviceSupportsDXTTexture(void) { return TRUE; }
void *RwD3D9GetCurrentD3DDevice(void) { return NULL; }
RwBool RwD3D9ChangeVideoMode(RwInt32 modeIndex)
{
    ListModes();
    if (modeIndex < 0 || modeIndex >= numModes)
        return FALSE;
    currentMode = modeIndex;
    PortWindowSetVideoMode(modes[currentMode]);
    return TRUE;
}
RwBool RwD3D9ChangeMultiSamplingLevels(RwUInt32) { return TRUE; }
void RwD3D9EngineSetMultiSamplingLevels(RwUInt32) {}
void RwD3D9EngineSetRefreshRate(RwUInt32) {}
RwUInt32 RwD3D9EngineGetMaxMultiSamplingLevels(void) { return 1; }

RwBool _rpD3D9LightPluginAttach(void) { return TRUE; }
RwBool _rwD3D9LightsOpen(void) { return TRUE; }
void _rwD3D9LightsClose(void) {}
RwBool _rwD3D9Im3DRenderOpen(void) { return TRUE; }
void _rwD3D9Im3DRenderClose(void) {}
static rwD3D9DeviceRestoreCallBack restoreCallback;
rwD3D9DeviceRestoreCallBack _rwD3D9DeviceGetRestoreCallback(void) { return restoreCallback; }
void _rwD3D9DeviceSetRestoreCallback(rwD3D9DeviceRestoreCallBack callback) { restoreCallback = callback; }
void _rpD3D9VertexShaderCacheOpen(void) {}
void _rpD3D9VertexShaderCachePurge(void) {}

RxNodeDefinition *RxNodeDefinitionGetD3D9ImmInstance(void)
{
    static RxNodeDefinition node = MakeNode("nodeD3D9ImmInstance.csl");
    return &node;
}
RxNodeDefinition *RxNodeDefinitionGetD3D9SubmitNoLight(void)
{
    static RxNodeDefinition node = MakeNode("nodeD3D9SubmitNoLight.csl");
    return &node;
}
RxNodeDefinition *RxNodeDefinitionGetD3D9WorldSectorAllInOne(void)
{
    static RxNodeDefinition node = MakeNode("nodeD3D9WorldSectorAllInOne.csl");
    return &node;
}
RxNodeDefinition *RxNodeDefinitionGetD3D9AtomicAllInOne(void)
{
    static RxNodeDefinition node = MakeNode("nodeD3D9AtomicAllInOne.csl");
    return &node;
}

// world/pipe/p2/mbr/native.c: pre-instanced geometry, which PC's files don't have
RpGeometry *_rpGeometryNativeRead(RwStream *, RpGeometry *geometry) { return geometry; }
RwInt32 _rpGeometryNativeSize(const RpGeometry *) { return 0; }
RwStream *_rpGeometryNativeWrite(RwStream *stream, const RpGeometry *) { return stream; }
RpWorldSector *_rpWorldSectorNativeRead(RwStream *, RpWorldSector *sector) { return sector; }
RwInt32 _rpWorldSectorNativeSize(const RpWorldSector *) { return 0; }
RwStream *_rpWorldSectorNativeWrite(RwStream *stream, const RpWorldSector *) { return stream; }

// matfx's D3D9 pipelines
RpAtomic *_rpMatFXPipelineAtomicSetup(RpAtomic *atomic) { return atomic; }
RpWorldSector *_rpMatFXPipelineWorldSectorSetup(RpWorldSector *worldSector) { return worldSector; }
RwBool _rpMatFXPipelinesCreate(void) { return TRUE; }
RwBool _rpMatFXPipelinesDestroy(void) { return TRUE; }
RwTexture *_rpMatFXSetupBumpMapTexture(const RwTexture *baseTexture, const RwTexture *)
{
    return (RwTexture *)baseTexture;
}
RwBool _rpMatFXSetupDualRenderState(struct MatFXDualData *, RwRenderState) { return TRUE; }

// skin2's D3D9 platform code (skind3d9.c, skind3d9pipesshared.c)
SkinGlobals _rpSkinGlobals;
RpGeometry *_rpSkinInitialize(RpGeometry *geometry) { return geometry; }
RpGeometry *_rpSkinDeinitialize(RpGeometry *geometry) { return geometry; }
RwStream *_rpSkinGeometryNativeRead(RwStream *stream, RpGeometry *) { return stream; }
RwInt32 _rpSkinGeometryNativeSize(const RpGeometry *) { return 0; }
RwStream *_rpSkinGeometryNativeWrite(RwStream *stream, const RpGeometry *) { return stream; }
RwBool _rpSkinPipelinesDestroy(void) { return TRUE; }
RxPipeline *_rpSkinD3D9CreatePlainPipe(void) { return NULL; }

// the device's raster plugin (d3d9device.c attaches the D3D9 raster extension here): the null device has none
RwBool _rwDeviceRegisterPlugin(void) { return TRUE; }

// the anisotropy plugin reads D3D9's caps
RwBool RpAnisotPluginAttach(void) { return TRUE; }
RwInt8 RpAnisotGetMaxSupportedMaxAnisotropy(void) { return 1; }
RwInt8 RpAnisotTextureGetMaxAnisotropy(RwTexture *) { return 1; }
RwTexture *RpAnisotTextureSetMaxAnisotropy(RwTexture *tex, RwInt8) { return tex; }

}  // extern "C"

// ---- the game's D3D9 units ----

RxPipeline *CCustomBuildingPipeline::ObjPipeline;
RwBool CCustomBuildingPipeline::CreatePipe() { return TRUE; }
void CCustomBuildingPipeline::DestroyPipe() {}
RpAtomic *CCustomBuildingPipeline::CustomPipeAtomicSetup(RpAtomic *pAtomic) { return pAtomic; }

RxPipeline *CCustomBuildingDNPipeline::ObjPipeline;
float CCustomBuildingDNPipeline::m_fDNBalanceParam;
RwBool CCustomBuildingDNPipeline::CreatePipe() { return TRUE; }
void CCustomBuildingDNPipeline::DestroyPipe() {}
RpAtomic *CCustomBuildingDNPipeline::CustomPipeAtomicSetup(RpAtomic *pAtomic) { return pAtomic; }
RwBool CCustomBuildingDNPipeline::ExtraVertColourPluginAttach() { return TRUE; }
uint8 *CCustomBuildingDNPipeline::GetExtraVertColourPtr(RpGeometry *) { return NULL; }
void UpdateDNWorkingIndex(uint32) {}
void nvc(RpAtomic *, RwBool) {}
void nvcClump(RpClump *, RwBool) {}

RxPipeline *CCustomCarEnvMapPipeline::ObjPipeline;
float CCustomCarEnvMapPipeline::m_EnvMapLightingMult = 1.0f;
RwBool CCustomCarEnvMapPipeline::RegisterPlugin() { return TRUE; }
RwBool CCustomCarEnvMapPipeline::CreatePipe() { return TRUE; }
void CCustomCarEnvMapPipeline::DestroyPipe() {}
RpAtomic *CCustomCarEnvMapPipeline::CustomPipeAtomicSetup(RpAtomic *pAtomic) { return pAtomic; }

// CustomCarEnvMapPipeline.cpp is where PC's file has it (docs/linux-port.md): the horizon is drawn with the renderer
void CClouds::RenderHorizon() {}

void D3DPoolsInitialise() {}
void D3DPoolsShutdown() {}
void D3DPoolsClear() {}
void D3DPoolsSetEnabled(RwInt32) {}
void D3DPoolsReleaseTextures(RwInt32) {}
void D3DPoolsReleaseIndexBuffers(RwInt32) {}

bool AreStencilShadowsEnabled() { return false; }
bool InitUnknownRenderingSubsystem() { return true; }
bool SetStencilShadowLightDirection(const CVector &) { return true; }
void ShutdownStencilShadows() {}
bool RenderStencilShadows() { return true; }
bool CStencilShadows__Process(const CVector &) { return true; }
