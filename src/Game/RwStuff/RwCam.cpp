#ifndef PLATFORM_LINUX // nothing here reads it; the Linux port has no DirectX SDK (docs/linux-port.md)
#include <d3d9.h>
#endif
#include <rwcore.h>

#include "../skeleton/skeleton.h"
#include "../Renderer/Draw.h"

void CameraSize(RwCamera *camera, RwRect *rect, RwReal viewWindow, RwReal aspectRatio)
{
    if (camera)
    {
        RwRect origSize;
        RwV2d vw;
        RwVideoMode videoMode;
        RwRect r;

        RwEngineGetVideoModeInfo(&videoMode, RwEngineGetCurrentVideoMode());

        origSize.w = RwRasterGetWidth(RwCameraGetRaster(camera));
        origSize.h = RwRasterGetHeight(RwCameraGetRaster(camera));

        if (!rect)
        {
            if (videoMode.flags & rwVIDEOMODEEXCLUSIVE)
            {
                r.w = videoMode.width;
                r.h = videoMode.height;
            }
            else
            {
                r.w = origSize.w;
                r.h = origSize.h;
            }

            r.x = r.y = 0;
            rect = &r;
        }

        if (origSize.w != rect->w || origSize.h != rect->h)
        {
            RwRaster *raster;
            RwRaster *zRaster;

            raster = RwCameraGetRaster(camera);
            zRaster = RwCameraGetZRaster(camera);

            raster->width = zRaster->width = rect->w;
            raster->height = zRaster->height = rect->h;
        }

        if (CDraw::IsWideScreen())
        {
            // the widescreen setting (#5554): the vertical extent is 4:3's (viewWindow is the half width of a 4:3
            // view, aspectRatio CDraw's 4:3), the horizontal one the screen's, so the pixels stay square (Hor+). PC
            // stretched a full-screen mode's 4:3 view over the screen, and a window's lost height instead (Vert-)
            vw.y = viewWindow / aspectRatio;
            vw.x = vw.y * rect->w / rect->h;
        }
        else if (videoMode.flags & rwVIDEOMODEEXCLUSIVE)
        {
            vw.x = viewWindow;
            vw.y = viewWindow / aspectRatio;
        }
        else if (rect->w > rect->h)
        {
            vw.x = viewWindow;
            vw.y = viewWindow * rect->h / rect->w;
        }
        else
        {
            vw.x = viewWindow * rect->w / rect->h;
            vw.y = viewWindow;
        }

        RwCameraSetViewWindow(camera, &vw);

        RsGlobal.screenWidth = rect->w;
        RsGlobal.screenHeight = rect->h;
    }
}

void CameraDestroy(RwCamera *camera)
{
    RwRaster *raster, *tmpRaster;
    RwFrame *frame;

    if (camera)
    {
        frame = RwCameraGetFrame(camera);
        if (frame)
        {
            RwCameraSetFrame(camera, NULL);
            RwFrameDestroy(frame);
        }

        raster = RwCameraGetRaster(camera);
        if (raster)
        {
            tmpRaster = raster->parent;

            RwRasterDestroy(raster);

            if (tmpRaster && tmpRaster != raster)
            {
                RwRasterDestroy(tmpRaster);
            }
        }

        raster = RwCameraGetZRaster(camera);
        if (raster)
        {
            tmpRaster = raster->parent;

            RwRasterDestroy(raster);

            if (tmpRaster && tmpRaster != raster)
            {
                RwRasterDestroy(tmpRaster);
            }
        }

        RwCameraDestroy(camera);
    }
}
