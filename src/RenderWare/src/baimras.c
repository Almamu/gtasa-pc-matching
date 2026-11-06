#include <rwcore.h>

/* FAKEMATCH (#424): a plain function in Android; cl only inlines it into its callers here as __forceinline */
__forceinline RwImage *RwImageSetFromRaster(RwImage *image, RwRaster *raster)
{
    if (RWSRCGLOBAL(stdFunc[rwSTANDARDIMAGEGETRASTER])(image, raster, 0))
    {
        /* not in Android's source, but in this binary */
        if (raster->privateFlags & rwRASTERGAMMACORRECTED)
        {
            image->flags |= rwIMAGEGAMMACORRECTED;
        }

        return image;
    }

    return NULL;
}

/* FAKEMATCH (#424): a plain function in Android; cl only inlines it into its callers here as __forceinline */
__forceinline RwRaster *RwRasterSetFromImage(RwRaster *raster, RwImage *image)
{
    if (RWSRCGLOBAL(stdFunc[rwSTANDARDRASTERSETIMAGE])(raster, image, 0))
    {
        /* not in Android's source, but in this binary */
        if (image->flags & rwIMAGEGAMMACORRECTED)
        {
            raster->privateFlags |= rwRASTERGAMMACORRECTED;
        }

        return raster;
    }

    return NULL;
}

/* FAKEMATCH (#424): a plain function in Android; cl only inlines it into its callers here as __forceinline */
__forceinline RwImage *RwImageFindRasterFormat(RwImage *ipImage, RwInt32 nRasterType, RwInt32 *npWidth,
                                               RwInt32 *npHeight, RwInt32 *npDepth, RwInt32 *npFormat)
{
    RwRaster rRaster;

    if (!RWSRCGLOBAL(stdFunc[rwSTANDARDIMAGEFINDRASTERFORMAT])(&rRaster, ipImage, nRasterType))
    {
        return NULL;
    }

    *npFormat = RwRasterGetFormat(&rRaster) | rRaster.cType;
    *npWidth = RwRasterGetWidth(&rRaster);
    *npHeight = RwRasterGetHeight(&rRaster);
    *npDepth = rRaster.depth;

    return ipImage;
}

RwRGBA *RwRGBAGetRasterPixel(RwRGBA *rgbOut, RwRaster *raster, RwInt32 x, RwInt32 y)
{
    RwRaster *subRaster;

    subRaster = RwRasterCreate(0, 0, 0, rwRASTERTYPENORMAL);
    if (subRaster)
    {
        RwRect rRect;

        rRect.x = x;
        rRect.y = y;
        rRect.w = 1;
        rRect.h = 1;

        if (RwRasterSubRaster(subRaster, raster, &rRect))
        {
            RwImage *ipImage;

            ipImage = RwImageCreate(1, 1, 32);
            if (ipImage)
            {
                ipImage->cpPixels = (RwUInt8 *)rgbOut;
                RwImageSetFromRaster(ipImage, subRaster);
                RwImageDestroy(ipImage);
                RwRasterDestroy(subRaster);

                return rgbOut;
            }
        }

        RwRasterDestroy(subRaster);
        return NULL;
    }

    return NULL;
}

#ifdef NONMATCHING
/* The SDK's compiler (48 build 9044) allocates registers differently: it pushes esi and edi on entry and ebx and ebp
 * only around width and height, popping them before the test of raster, and keeps one of the locals in filename's
 * argument slot, for a 0x38-byte frame. cl pushes edi on entry and ebx, ebp and esi after the first return, with a
 * 0x3c-byte frame. Nesting the function in an if (ipImage) pushes esi and edi on entry but moves the first return to
 * the end. */
RwRaster *RwRasterRead(const RwChar *filename)
{
    RwImage *ipImage;
    RwInt32 width, height, depth, format;
    RwRaster *raster;

    ipImage = RwImageRead(filename);
    if (!ipImage)
    {
        return NULL;
    }

    RwImageFindRasterFormat(ipImage, rwRASTERTYPENORMAL, &width, &height, &depth, &format);

    if ((width != ipImage->width) || (height != ipImage->height))
    {
        RwImage *imageResampled;

        imageResampled = RwImageCreateResample(ipImage, width, height);
        RwImageDestroy(ipImage);
        ipImage = imageResampled;
    }

    raster = RwRasterCreate(width, height, depth, format);
    if (!raster)
    {
        RwImageDestroy(ipImage);
        return NULL;
    }

    RwRasterSetFromImage(raster, ipImage);
    RwImageDestroy(ipImage);

    return raster;
}
#endif

#ifdef NONMATCHING
/* The SDK's compiler pushes esi and edi on entry; cl pushes edi only after the first return. Nesting the rest in an
 * if (ipImage) gets both pushed on entry, but moves the first return to the end. */
RwRaster *RwRasterReadMaskedRaster(const RwChar *filename, const RwChar *maskname)
{
    RwRaster *raster;
    RwImage *ipImage;
    RwInt32 width, height, depth;

    ipImage = RwImageReadMaskedImage(filename, maskname);
    if (!ipImage)
    {
        return NULL;
    }

    width = ipImage->width;
    height = ipImage->height;
    depth = 0;

    raster = RwRasterCreate(width, height, depth, rwRASTERTYPENORMAL);
    if (!raster)
    {
        RwImageDestroy(ipImage);
        return NULL;
    }

    RwRasterSetFromImage(raster, ipImage);
    RwImageDestroy(ipImage);

    return raster;
}
#endif
