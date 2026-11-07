#include <rwcore.h>
#include <rpcriter.h>
#include <rpanisot.h>

/* The SDK's plugin/anisot/rpanisot.c (rpanisot.lib's rpanisot.obj has the game's bytes for all of it). Android has no
   anisotropy plugin, so the bodies come from the asm and the static names from the SDK object's symbols. */

/* What this file uses of D3D9's caps, as the DirectX 9 SDK's d3d9caps.h declares them (it isn't on the include path) */
typedef struct _D3DCAPS9
{
    RwUInt8 pad[0x6c];
    RwUInt32 MaxAnisotropy;
} D3DCAPS9;

/* The D3D9 driver's (not in the SDK's headers) */
extern void _rwD3D9SetTextureAnisotropyOffset(RwInt32 anisotOffset);

/* the texture's maximum anisotropy, at the offset the plugin was registered with */
#define ANISOTEXTFROMTEXTURE(texture) (*((RwUInt8 *)(texture) + anisotTextureOffset))
#define ANISOTEXTFROMCONSTTEXTURE(texture) (*((const RwUInt8 *)(texture) + anisotTextureOffset))

static const RwInt8 anisotDefault = 1;

static RwModuleInfo anisotModule;
static RwInt32 anisotTextureOffset;
static RwInt32 anisotTextureStreamOffset;

RwInt8 RpAnisotGetMaxSupportedMaxAnisotropy(void)
{
    return (RwInt8)((const D3DCAPS9 *)RwD3D9GetCaps())->MaxAnisotropy;
}

RwTexture *RpAnisotTextureSetMaxAnisotropy(RwTexture *tex, RwInt8 val)
{
    if (tex)
    {
        ANISOTEXTFROMTEXTURE(tex) = val;
        return tex;
    }

    return NULL;
}

RwInt8 RpAnisotTextureGetMaxAnisotropy(RwTexture *tex)
{
    if (tex)
    {
        return ANISOTEXTFROMTEXTURE(tex);
    }

    return 0;
}

/* FAKEMATCH (#649): static in the SDK's object (storage class 3), as Android writes its plugins' callbacks. Only
   RpAnisotPluginAttach, a draft, takes their addresses, so the matching build would drop them as statics: they're
   external there, and static only in the draft build. */
#ifdef NONMATCHING
static
#endif
void *anisotOpen(void *instance, RwInt32 offset, RwInt32 size);
#ifdef NONMATCHING
static
#endif
void *anisotClose(void *instance, RwInt32 offset, RwInt32 size);
#ifdef NONMATCHING
static
#endif
void *anisotConstruct(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject);
#ifdef NONMATCHING
static
#endif
void *anisotDestruct(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject);
#ifdef NONMATCHING
static
#endif
void *anisotCopy(void *dstObject, const void *srcObject, RwInt32 offsetInObject, RwInt32 sizeInObject);
#ifdef NONMATCHING
static
#endif
RwStream *anisotRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                     RwInt32 sizeInObject);
#ifdef NONMATCHING
static
#endif
RwStream *anisotWrite(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                      RwInt32 sizeInObject);
#ifdef NONMATCHING
static
#endif
RwInt32 anisotGetSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject);

#ifdef NONMATCHING
/* The SDK's rpanisot.obj has the game's bytes. cl 13 merges the three `return FALSE` tails into one block at the end,
   reached with `jl`, where the SDK's compiler (48 build 9044) gives each failure its own `xor eax, eax / ret` in line
   after a `jge` (docs/symptoms/2026-11-06-1805-renderwares-compiler-doesnt-merge-identical-tails.md). Nested ifs with a
   return in each arm merge the same way. */
RwBool RpAnisotPluginAttach(void)
{
    if (RwEngineRegisterPlugin(0, rwID_ANISOTPLUGIN, anisotOpen, anisotClose) < 0)
    {
        return FALSE;
    }

    anisotTextureOffset = RwTextureRegisterPlugin(sizeof(RwInt8), rwID_ANISOTPLUGIN, anisotConstruct, anisotDestruct,
                                                  anisotCopy);
    if (anisotTextureOffset < 0)
    {
        return FALSE;
    }

    anisotTextureStreamOffset = RwTextureRegisterPluginStream(rwID_ANISOTPLUGIN, anisotRead, anisotWrite, anisotGetSize);
    if (anisotTextureStreamOffset < 0)
    {
        return FALSE;
    }

    _rwD3D9SetTextureAnisotropyOffset(anisotTextureOffset);

    return TRUE;
}
#endif

#ifdef NONMATCHING
static
#endif
void *anisotOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    anisotModule.numInstances++;
    return instance;
}

#ifdef NONMATCHING
static
#endif
void *anisotClose(void *instance, RwInt32 offset, RwInt32 size)
{
    anisotModule.numInstances--;
    return instance;
}

#ifdef NONMATCHING
static
#endif
void *anisotConstruct(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    ANISOTEXTFROMTEXTURE(object) = anisotDefault;
    return object;
}

#ifdef NONMATCHING
static
#endif
void *anisotDestruct(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    return object;
}

#ifdef NONMATCHING
static
#endif
void *anisotCopy(void *dstObject, const void *srcObject, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    ANISOTEXTFROMTEXTURE(dstObject) = ANISOTEXTFROMCONSTTEXTURE(srcObject);
    return dstObject;
}

#ifdef NONMATCHING
static
#endif
RwStream *anisotRead(RwStream *stream, RwInt32 binaryLength, void *object, RwInt32 offsetInObject,
                     RwInt32 sizeInObject)
{
    RwInt32 val;

    if (binaryLength == sizeof(RwInt32) && object)
    {
        if (RwStreamReadInt32(stream, &val, sizeof(RwInt32)))
        {
            ANISOTEXTFROMTEXTURE(object) = (RwUInt8)val;
            return stream;
        }
    }

    return NULL;
}

#ifdef NONMATCHING
static
#endif
RwStream *anisotWrite(RwStream *stream, RwInt32 binaryLength, const void *object, RwInt32 offsetInObject,
                      RwInt32 sizeInObject)
{
    const RwTexture *tex = (const RwTexture *)object;
    RwInt32 val;

    if (tex && tex->raster)
    {
        val = ANISOTEXTFROMCONSTTEXTURE(tex);
        return RwStreamWriteInt32(stream, &val, sizeof(RwInt32)) ? stream : NULL;
    }

    return NULL;
}

#ifdef NONMATCHING
static
#endif
RwInt32 anisotGetSize(const void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    const RwTexture *tex = (const RwTexture *)object;

    /* only a texture with a raster and a value other than the default is written */
    if (tex && tex->raster && ANISOTEXTFROMCONSTTEXTURE(tex) != anisotDefault)
    {
        return sizeof(RwInt32);
    }

    return 0;
}
