// Between RWMBR's driver (renderer/RWMBR), its OS glue (rwmbr_os.cpp) and the port's device code
// (stubs/render_null.cpp, which keeps the video modes and the D3D9 entry points for both renderers)
#pragma once

#include <rwcore.h>

// rwmbr_os.cpp: the GL context, the render queue and its thread (from _rwOpenGLOpen)
bool PortRendererOpen();
// from _rwOpenGLClose: the render queue's thread drains and stops, and the queue runs on the caller's thread from then
// on, the GL context current there (the window layer deletes the context next)
void PortRendererClose();
// the game's back buffer: its video mode's size, scaled to the window at the swap
void PortRendererSetBackBufferSize(int width, int height);
// on the GL thread: binds the back buffer's framebuffer (made on the first call)
void PortRendererBindBackBuffer();

// render_null.cpp: the requests PC's device answers that RWMBR's single-mode one doesn't (the window layer's video
// modes, the subsystem). True if it took the request, with its answer in *result
bool PortDeviceSystem(RwInt32 request, void *out, void *inOut, RwInt32 in, RwBool *result);
