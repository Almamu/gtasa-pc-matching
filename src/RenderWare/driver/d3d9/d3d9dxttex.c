/* Direct3D 9 first, so that rwcore.h gives the driver's state-caching macros */
#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include "d3d9raster.h"

#include <string.h>

#include "../../src/plcore/baerr.h"

/* The D3D9 driver's DXT textures (the SDK's driver/d3d9/d3d9dxttex.obj in rwcore.lib, stamped 48 build 9044, which has
   the game's bytes but for RwD3D9RasterStreamReadDDS, which Rockstar changed). Partial: the DXT decompressors and
   RwD3D9RasterStreamReadDDS are still in asm. Names are the SDK object's symbols */

/* osintf.c and baimage.c */
RwBool _rwpathisabsolute(const RwChar *path);
RwChar *RwImageGetPath(void);

/* Still in asm (sub_81f360) */
RwRaster *RwD3D9RasterStreamReadDDS(RwStream *stream);

#ifdef NONMATCHING
/* The frame: cl gives fullPathName 8-byte alignment for the inlined memcpy into it (the variable-length rep movsd), with
   an ebp frame and and esp, -8, where the original has a plain sub esp, 108h. Without the memcpy (rwstrncpy or memmove
   instead) the frame is the original's, so the rest can't be compared until that's solved */
RwTexture *RwD3D9DDSTextureRead(const RwChar *name, const RwChar *maskname)
{
    RwChar fullPathName[256];
    const RwChar *path = RwImageGetPath();
    RwStream *stream;
    RwRaster *raster;
    RwTexture *texture;

    if (_rwpathisabsolute(name) != TRUE && path != NULL && path[0] != '\0')
    {
        /* Each element of the image path in turn */
        while (path != NULL && path[0] != '\0')
        {
            const RwChar *nextPath;
            RwInt32 pathLength;

            /* searched twice, as in baimage.c's path loop */
            nextPath = rwstrchr(path, ';');
            nextPath = rwstrchr(path, ';');
            if (nextPath != NULL)
            {
                pathLength = nextPath - path;
                nextPath++;
            }
            else
            {
                pathLength = rwstrlen(path);
            }

            memcpy(fullPathName, path, pathLength);
            rwstrcpy(&fullPathName[pathLength], name);
            rwstrcat(fullPathName, RWSTRING(".dds"));

            if (RWSRCGLOBAL(fileFuncs).rwfexist(fullPathName))
            {
                stream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, fullPathName);
                if (stream == NULL)
                {
                    return NULL;
                }

                raster = RwD3D9RasterStreamReadDDS(stream);

                RwStreamClose(stream, NULL);

                if (raster == NULL)
                {
                    return NULL;
                }

                texture = RwTextureCreate(raster);
                if (texture == NULL)
                {
                    return NULL;
                }

                if (RwRasterGetFormat(raster) & rwRASTERFORMATMIPMAP)
                {
                    RwTextureSetFilterMode(texture, rwFILTERLINEARMIPLINEAR);
                }
                else
                {
                    RwTextureSetFilterMode(texture, rwFILTERLINEAR);
                }

                RwTextureSetName(texture, name);

                return texture;
            }

            path = nextPath;
        }
    }
    else
    {
        /* An absolute path: the texture's name is the file's, past the last backslash */
        const RwChar *baseName = name + rwstrlen(name);

        while (--baseName >= name && *baseName != '\\')
        {
        }

        rwstrcpy(fullPathName, name);
        rwstrcat(fullPathName, RWSTRING(".dds"));

        if (RWSRCGLOBAL(fileFuncs).rwfexist(fullPathName))
        {
            stream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, fullPathName);
            if (stream == NULL)
            {
                return NULL;
            }

            raster = RwD3D9RasterStreamReadDDS(stream);

            RwStreamClose(stream, NULL);

            if (raster == NULL)
            {
                return NULL;
            }

            texture = RwTextureCreate(raster);
            if (texture == NULL)
            {
                return NULL;
            }

            if (RwRasterGetFormat(raster) & rwRASTERFORMATMIPMAP)
            {
                RwTextureSetFilterMode(texture, rwFILTERLINEARMIPLINEAR);
            }
            else
            {
                RwTextureSetFilterMode(texture, rwFILTERLINEAR);
            }

            RwTextureSetName(texture, baseName + 1);

            return texture;
        }
    }

    RWERRORCORE((E_RW_READTEXMASK, name, RWSTRING("(null)")));

    return NULL;
}
#endif

RwBool RwD3D9RasterIsCompressed(const RwRaster *raster)
{
    const _rwD3D9RasterExt *rasExt = RASTEREXTFROMRASTER(raster);

    return (rasExt->compressed != 0);
}
