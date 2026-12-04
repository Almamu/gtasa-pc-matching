// $GTASA_PORT_RENDER_CHECK for the Metal backend (#4680, #4664): window_sdl2.cpp's PortWindowRenderCheck on macOS, as
// render_check_vulkan.cpp is for Vulkan: the window with its Metal layer as the renderer makes it, the system's
// device, one frame cleared to green and presented, and a cleared texture read back to check the device draws; then
// out, before the data folder is looked for (no game files needed). CI's macOS jobs run it on the runners' GPU.
// Exit status: 0 drawn, 1 failed, 2 no Metal device on this machine (a runner without a GPU: CI skips, saying so).
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

#include <stdio.h>

#include "platform.h"

int PortWindowMetalRenderCheck()
{
    if (!PortWindowInitialise())
        return 1;
    bool ok = false, noDevice = false;
    PortWindowUseMetal(true);
    if (PortWindowCreate("gtasa-pc render check", 640, 480, false))
    {
        @autoreleasepool
        {
            CAMetalLayer *layer = (__bridge CAMetalLayer *)PortWindowMetalLayer();
            id<MTLDevice> device = MTLCreateSystemDefaultDevice();
            if (!device)
            {
                fprintf(stderr, "render check: no Metal device on this machine\n");
                noDevice = true;
            }
            else if (!layer)
                fprintf(stderr, "render check: no Metal layer on the window\n");
            else
            {
                fprintf(stderr, "render check: Metal device %s (%s memory)\n", device.name.UTF8String,
                        device.hasUnifiedMemory ? "unified" : "discrete");
                layer.device = device;
                layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
                int width, height;
                PortWindowShow();
                PortWindowGetDrawableSize(&width, &height);
                if (width > 0 && height > 0)
                    layer.drawableSize = CGSizeMake(width, height);
                id<MTLCommandQueue> queue = [device newCommandQueue];
                // a texture cleared to green and read back: a device that draws
                MTLTextureDescriptor *descriptor =
                    [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                       width:4
                                                                      height:4
                                                                   mipmapped:NO];
                descriptor.usage = MTLTextureUsageRenderTarget;
                descriptor.storageMode = MTLStorageModePrivate;
                id<MTLTexture> texture = [device newTextureWithDescriptor:descriptor];
                id<MTLBuffer> readBack = [device newBufferWithLength:4 * 4 * 4 options:MTLResourceStorageModeShared];
                id<MTLCommandBuffer> cmd = [queue commandBuffer];
                MTLRenderPassDescriptor *pass = [MTLRenderPassDescriptor renderPassDescriptor];
                pass.colorAttachments[0].texture = texture;
                pass.colorAttachments[0].loadAction = MTLLoadActionClear;
                pass.colorAttachments[0].storeAction = MTLStoreActionStore;
                pass.colorAttachments[0].clearColor = MTLClearColorMake(0.0, 1.0, 0.0, 1.0);
                [[cmd renderCommandEncoderWithDescriptor:pass] endEncoding];
                id<MTLBlitCommandEncoder> blit = [cmd blitCommandEncoder];
                [blit copyFromTexture:texture
                                 sourceSlice:0
                                 sourceLevel:0
                                sourceOrigin:MTLOriginMake(0, 0, 0)
                                  sourceSize:MTLSizeMake(4, 4, 1)
                                    toBuffer:readBack
                           destinationOffset:0
                      destinationBytesPerRow:16
                    destinationBytesPerImage:64];
                [blit endEncoding];
                // and the window's frame: its drawable cleared and presented
                id<CAMetalDrawable> drawable = [layer nextDrawable];
                if (drawable)
                {
                    MTLRenderPassDescriptor *frame = [MTLRenderPassDescriptor renderPassDescriptor];
                    frame.colorAttachments[0].texture = drawable.texture;
                    frame.colorAttachments[0].loadAction = MTLLoadActionClear;
                    frame.colorAttachments[0].storeAction = MTLStoreActionStore;
                    frame.colorAttachments[0].clearColor = MTLClearColorMake(0.0, 1.0, 0.0, 1.0);
                    [[cmd renderCommandEncoderWithDescriptor:frame] endEncoding];
                    [cmd presentDrawable:drawable];
                }
                [cmd commit];
                [cmd waitUntilCompleted];
                const unsigned char *pixel = (const unsigned char *)readBack.contents + 5 * 4;
                bool green = pixel[0] < 0x20 && pixel[1] > 0xe0 && pixel[2] < 0x20;
                fprintf(stderr, "render check: drawable %dx%d%s, command buffer %s, cleared texture reads %02x%02x%02x\n",
                        width, height, drawable ? "" : " (none given)",
                        cmd.status == MTLCommandBufferStatusCompleted ? "completed" : "failed", pixel[0], pixel[1],
                        pixel[2]);
                ok = drawable && green && cmd.status == MTLCommandBufferStatusCompleted;
            }
        }
    }
    PortWindowDestroy();
    PortWindowShutdown();
    fprintf(stderr, "render check: %s\n", ok ? "ok" : noDevice ? "skipped (no Metal device)" : "failed");
    return ok ? 0 : noDevice ? 2 : 1;
}
