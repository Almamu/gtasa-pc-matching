// What RWMBR's driver (driver/mbr, rq, rq/es2, gl2toes2) calls outside itself, on Linux: Android's OS layer (OS_*:
// threads, mutexes, semaphores, the screen and its swap), the texture database's string hash, and the start-up
// Android's osw.cpp does before RenderWare opens (the render queue, its GL thread, rqInit).
//
// The back buffer: the game renders at its video mode's size (PC's D3D9 back buffer), into a framebuffer of that size
// which is what RWMBR's "back buffer" target binds (ES2RenderTarget::ResolveBackBuffer takes the framebuffer bound when
// the render queue first selects it). The swap scales it to the window (a full-screen window covers the desktop, with
// no mode change: docs/linux-port.md#video-modes), keeping its aspect with black bars, through glBlitFramebuffer
// (GL ES 3.0, which Mesa and the desktop drivers give an ES 2.0 request). Without it the game draws to the window's
// own framebuffer at the mode's size, bottom left.
#include <rwcore.h>

#include <GLES2/gl2.h>

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../../platform/platform.h"
#include "../../platform/port_semaphore.h"
#include "../OSWrapper/OS_BASE/OS/OSDebug.h"
#include "../OSWrapper/OS_BASE/OS/OSMutex.h"
#include "../OSWrapper/OS_BASE/OS/OSSemaphore.h"
#include "../OSWrapper/OS_BASE/OS/OSSystem.h"
#include "../OSWrapper/OS_BASE/OS/OSThread.h"
#include "../RWMBR/SDK/rq/RenderQueue.h"
#include "renderer_glue.h"

// ---- what Android's other units define and the driver reads ----

// Code/Core/Main.cpp's frames not to swap (Android skips some after a resume); PC never skips one
extern "C" int skipFrame = 0;
// OS_AND/ANDMain.cpp's: the GL thread waits while the activity is paused; a PC window never pauses it
extern "C" int IsAndroidPaused = 0;

// The game's mobile quality setting (Android's Visuals, 0 to 3). PC has none: 0, so the driver takes none of its
// mobile-only effects (docs/linux-port.md#what-not-to-take-from-android, the quality gates)
int GetMobileEffectSetting() { return 0; }
// Android turns distance fog off at Visuals 0; PC always has it
bool AllowDistanceFog() { return true; }
// Code/RwStuff/lights.cpp's on Android: the shader's ambient for camera-based normals (rwRASTERCAMERANORMALS), which
// PC's rasters never have
RwRGBAReal DirectionalLightColourFromDay;
// EGL's, which RQES2State asks for an extension's function: SDL's context gives it
extern "C" void *eglGetProcAddress(const char *name) { return PortWindowGLGetProcAddress(name); }

// src/texdb/batexdb_runtime.cpp's: PC is no low-spec phone (the render queue's size, RQES2Texture's mip limits)
bool IsLowSpecDevice() { return false; }

// src/texdb/batexdb.cpp's string hash, which the shader cache keys on (copied as it is)
unsigned int HashMem(const unsigned char *mem, unsigned int size)
{
    const unsigned char *end = mem + size;

    unsigned int h = 0;
    for (const unsigned char *p = mem; p != end; p++)
    {
        h = h * 33 + *p;
    }

    return h + (h >> 5);
}

unsigned int HashString(const char *name) { return HashMem((const unsigned char *)name, strlen(name)); }

// ---- OS_BASE/OS on pthreads ----

OSMutex OS_MutexCreate(const char *)
{
    pthread_mutex_t *mutex = new pthread_mutex_t;
    pthread_mutex_init(mutex, NULL);
    return mutex;
}

void OS_MutexDelete(OSMutex toDelete)
{
    pthread_mutex_destroy((pthread_mutex_t *)toDelete);
    delete (pthread_mutex_t *)toDelete;
}

void OS_MutexObtain(OSMutex onMutex) { pthread_mutex_lock((pthread_mutex_t *)onMutex); }
void OS_MutexRelease(OSMutex fromMutex) { pthread_mutex_unlock((pthread_mutex_t *)fromMutex); }

OSSemaphore OS_SemaphoreCreate()
{
    return new PortSemaphore(0);
}

void OS_SemaphoreDelete(OSSemaphore toDelete)
{
    delete (PortSemaphore *)toDelete;
}

void OS_SemaphorePost(OSSemaphore onSem) { ((PortSemaphore *)onSem)->Post(); }
void OS_SemaphoreWait(OSSemaphore forSem) { ((PortSemaphore *)forSem)->Wait(); }

// PC: the render queue's thread sleeps until the main thread has work for it (#4654). Android's polls its queue with a
// 30 us sleep (rq/RenderQueue.cpp's GraphicsThread): a wake-up each 30-80 us whether or not there is work, and up to
// that long before a flush or finish is seen. The flag is read without the mutex by the main thread, on each queued
// command, so a wake costs a lock and a signal only while the thread sleeps; the thread sets it before it last looks
// for work, under the mutex, so a command queued after that look finds it set and signals once the thread waits
namespace {

pthread_mutex_t queueWakeMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t queueWakeCondition = PTHREAD_COND_INITIALIZER;
int queueSleeping;

}  // namespace

void PortRenderQueueSleep(bool (*hasWork)())
{
    pthread_mutex_lock(&queueWakeMutex);
    __atomic_store_n(&queueSleeping, 1, __ATOMIC_SEQ_CST);
    while (!hasWork())
        pthread_cond_wait(&queueWakeCondition, &queueWakeMutex);
    __atomic_store_n(&queueSleeping, 0, __ATOMIC_SEQ_CST);
    pthread_mutex_unlock(&queueWakeMutex);
}

void PortRenderQueueWake()
{
    if (!__atomic_load_n(&queueSleeping, __ATOMIC_SEQ_CST))
        return;
    pthread_mutex_lock(&queueWakeMutex);
    pthread_cond_signal(&queueWakeCondition);
    pthread_mutex_unlock(&queueWakeMutex);
}

namespace {

struct ThreadStart
{
    OSThreadFunction function;
    void *data;
    char name[16];  // macOS names only the calling thread (docs/macos-port.md#platform-layer)
};

void *ThreadMain(void *startIn)
{
    ThreadStart start = *(ThreadStart *)startIn;
    delete (ThreadStart *)startIn;
#if defined(__APPLE__)
    if (start.name[0])
        pthread_setname_np(start.name);
#endif
    return (void *)(size_t)start.function(start.data);
}

__thread void *threadValue;

}  // namespace

OSThreadHandle OS_ThreadLaunch(OSThreadFunction function, void *functionData, unsigned int, const char *threadName,
                               int, OSThreadPriority)
{
    ThreadStart *start = new ThreadStart;
    start->function = function;
    start->data = functionData;
    start->name[0] = '\0';
    if (threadName)
        snprintf(start->name, sizeof(start->name), "%s", threadName);
    pthread_t *thread = new pthread_t;
    if (pthread_create(thread, NULL, ThreadMain, start) != 0) {
        delete start;
        delete thread;
        return NULL;
    }
#if !defined(__APPLE__)
    if (threadName)
        pthread_setname_np(*thread, threadName);
#endif
    return thread;
}

void OS_ThreadClose(OSThreadHandle thread) { delete (pthread_t *)thread; }
void OS_ThreadWait(OSThreadHandle untilFinished) { pthread_join(*(pthread_t *)untilFinished, NULL); }
void OS_ThreadSetValue(void *value) { threadValue = value; }
void OS_ThreadSleep(int uS) { usleep(uS); }

// The GL context follows the render queue: the main thread lets go of it, the queue's thread takes it
void OS_ThreadMakeCurrent()
{
    PortWindowGLMakeCurrent(true);
    PortRendererBindBackBuffer();
}

void OS_ThreadUnmakeCurrent() { PortWindowGLMakeCurrent(false); }

// ---- OS_BASE/OS/OSSystem: a desktop, at the game's mode ----

OSDeviceChip OS_SystemChip() { return OSDC_UnknownAndroid; }

namespace {

int backWidth = 640, backHeight = 480;
volatile int wantedWidth = 640, wantedHeight = 480;
GLuint backFramebuffer, backColour, backDepth;
typedef void (*BlitFramebufferFunc)(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum);
BlitFramebufferFunc blitFramebuffer;
bool checkedBlit;

#ifndef GL_READ_FRAMEBUFFER
#define GL_READ_FRAMEBUFFER 0x8CA8
#define GL_DRAW_FRAMEBUFFER 0x8CA9
#endif
#ifndef GL_DEPTH24_STENCIL8_OES
#define GL_DEPTH24_STENCIL8_OES 0x88F0
#endif
#ifndef GL_RGBA8_OES
#define GL_RGBA8_OES 0x8058
#endif

// on the GL thread: the back buffer's storage at the wanted size, on the same framebuffer name (the render queue
// keeps it)
void SizeBackBuffer()
{
    backWidth = wantedWidth;
    backHeight = wantedHeight;
    glBindRenderbuffer(GL_RENDERBUFFER, backColour);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8_OES, backWidth, backHeight);
    glBindRenderbuffer(GL_RENDERBUFFER, backDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8_OES, backWidth, backHeight);
    glBindFramebuffer(GL_FRAMEBUFFER, backFramebuffer);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, backColour);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, backDepth);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_RENDERBUFFER, backDepth);
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "renderer: back buffer %dx%d incomplete (0x%x), drawing to the window\n", backWidth,
                backHeight, status);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDeleteFramebuffers(1, &backFramebuffer);
        backFramebuffer = 0;
    }
    if (getenv("GTASA_PORT_TRACE"))
        fprintf(stderr, "renderer: back buffer %dx%d\n", backWidth, backHeight);
}

// $GTASA_PORT_SCREENSHOT: the back buffer of those frames (counted in swaps) as binary PPMs, "<frame>:<file.ppm>",
// or "<frame>,<frame>...:<file>" with a %d in the file's name for the frame; and the next frame after a test pad file's
// "screenshot <file>" (window_sdl2.cpp)
void Screenshot(int frame)
{
    static const int MAX_SHOTS = 32;
    static int wanted[MAX_SHOTS];
    static int numWanted = -1;
    static const char *path;
    if (numWanted < 0) {
        const char *setting = getenv("GTASA_PORT_SCREENSHOT");
        numWanted = 0;
        if (setting) {
            const char *colon = strchr(setting, ':');
            for (const char *at = setting; numWanted < MAX_SHOTS && *at && at != colon;) {
                wanted[numWanted++] = atoi(at);
                at = strchr(at, ',');
                if (!at || (colon && at > colon))
                    break;
                at++;
            }
            path = colon ? colon + 1 : "gtasa-screenshot.ppm";
        }
    }
    int shot = 0;
    while (shot < numWanted && wanted[shot] != frame)
        shot++;
    char name[1024];
    if (shot < numWanted)
        snprintf(name, sizeof(name), path, frame);
    else if (!PortTakeScreenshotRequest(name, sizeof(name)))  // a test pad file's "screenshot <file>"
        return;
    unsigned char *pixels = (unsigned char *)malloc((size_t)backWidth * backHeight * 4);
    glReadPixels(0, 0, backWidth, backHeight, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    FILE *file = fopen(name, "wb");
    if (file) {
        fprintf(file, "P6\n%d %d\n255\n", backWidth, backHeight);
        for (int y = backHeight - 1; y >= 0; y--)
            for (int x = 0; x < backWidth; x++)
                fwrite(pixels + ((size_t)y * backWidth + x) * 4, 1, 3, file);
        fclose(file);
        fprintf(stderr, "renderer: frame %d's back buffer written to %s\n", frame, name);
    }
    free(pixels);
}

}  // namespace

void PortRendererSetBackBufferSize(int width, int height)
{
    wantedWidth = width;
    wantedHeight = height;
}

void PortRendererBindBackBuffer()
{
    if (!checkedBlit) {
        checkedBlit = true;
        const char *version = (const char *)glGetString(GL_VERSION);
        if (version && strncmp(version, "OpenGL ES 2", 11) != 0)
            blitFramebuffer = (BlitFramebufferFunc)PortWindowGLGetProcAddress("glBlitFramebuffer");
        if (getenv("GTASA_PORT_TRACE"))
            fprintf(stderr, "renderer: %s, %s, %s\n", version ? version : "?", glGetString(GL_RENDERER),
                    blitFramebuffer ? "back buffer scaled to the window" : "no glBlitFramebuffer: unscaled");
        if (blitFramebuffer) {
            glGenFramebuffers(1, &backFramebuffer);
            glGenRenderbuffers(1, &backColour);
            glGenRenderbuffers(1, &backDepth);
            SizeBackBuffer();
        }
    }
    glBindFramebuffer(GL_FRAMEBUFFER, backFramebuffer);
}

bool PortRendererCanBlit() { return blitFramebuffer != NULL; }

void PortRendererBlitFromBackBuffer(int srcX0, int srcY0, int srcX1, int srcY1, int dstX0, int dstY0, int dstX1,
                                    int dstY1)
{
    GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
    if (scissor)
        glDisable(GL_SCISSOR_TEST);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, backFramebuffer);
    blitFramebuffer(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    if (scissor)
        glEnable(GL_SCISSOR_TEST);
}

unsigned int OS_ScreenGetWidth() { return wantedWidth; }
unsigned int OS_ScreenGetHeight() { return wantedHeight; }

// defined in rq/RenderQueue.cpp: $GTASA_PORT_RATE's time in the swap
extern unsigned long long rqRateSwap;
unsigned long long RQ_Nanoseconds();

namespace {

// the flip's rwRASTERFLIPWAITVSYNC (#4654), set by the main thread between the render queue's finish and its
// rqSwapBuffers: the next finish waits for that swap, so it's never set again while a swap reads it
bool swapVsync;

void Swap()
{
    unsigned long long start = RQ_Nanoseconds();
    PortWindowSwap(swapVsync);
    rqRateSwap += RQ_Nanoseconds() - start;
}

}  // namespace

void PortRendererSetSwapVsync(bool vsync) { swapVsync = vsync; }

// on the GL thread (rqSwapBuffers)
void OS_ScreenSwapBuffers()
{
    static int frame;
    Screenshot(frame++);
    if (backFramebuffer) {
        int windowWidth, windowHeight;
        PortWindowGetDrawableSize(&windowWidth, &windowHeight);
        GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
        if (scissor)
            glDisable(GL_SCISSOR_TEST);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, windowWidth, windowHeight);
        GLfloat clear[4];
        glGetFloatv(GL_COLOR_CLEAR_VALUE, clear);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(clear[0], clear[1], clear[2], clear[3]);
        // the largest rectangle of the back buffer's aspect, centred
        int width = windowWidth, height = windowHeight;
        if ((long long)windowWidth * backHeight > (long long)windowHeight * backWidth)
            width = (int)((long long)windowHeight * backWidth / backHeight);
        else
            height = (int)((long long)windowWidth * backHeight / backWidth);
        int x = (windowWidth - width) / 2, y = (windowHeight - height) / 2;
        glBindFramebuffer(GL_READ_FRAMEBUFFER, backFramebuffer);
        blitFramebuffer(0, 0, backWidth, backHeight, x, y, x + width, y + height, GL_COLOR_BUFFER_BIT,
                        width == backWidth && height == backHeight ? GL_NEAREST : GL_LINEAR);
        Swap();
        if (backWidth != wantedWidth || backHeight != wantedHeight)
            SizeBackBuffer();
        glBindFramebuffer(GL_FRAMEBUFFER, backFramebuffer);
        glViewport(0, 0, backWidth, backHeight);
        if (scissor)
            glEnable(GL_SCISSOR_TEST);
    } else
        Swap();
}

// ---- OS_BASE/OS/OSDebug ----

void OS_DebugBreak() {}
void OS_DebugOut(const char *str) { fputs(str, stderr); }

// ---- start-up ----

// Android's OS_ApplicationStartup does this before rsRWINITIALIZE; PC's RenderWare opens its device in RwEngineOpen,
// which comes here (_rwOpenGLOpen)
bool PortRendererOpen()
{
    // opened again after a close: the queue already runs on this thread (PortRendererClose)
    if (renderQueue)
        return true;
    if (!PortWindowCreateGLContext())
        return false;
    OS_ThreadMakeCurrent();
    RenderQueue::Initialize();
    renderQueue->QueueCommand(rqInit);
    renderQueue->ApplyQueued();
    renderQueue->Flush();
    return true;
}

// defined in rq/RenderQueue.cpp
extern bool KillGraphicsThread;
extern OSThreadHandle GraphicsThreadHandle;

// RwEngineClose (_rwOpenGLClose): the render queue's thread runs what's queued and stops, and what RenderWare queues
// from then on runs on this thread, which takes the GL context. Android's never stops while RenderWare closes (its OS
// layer flushes and kills the queue after rsTERMINATE, and owns the EGL context beyond that); PC's window layer
// deletes the context right after rsRWTERMINATE, while the thread could still be deleting the buffers the game's
// shutdown queued, in a context that no longer existed (#4601)
void PortRendererClose()
{
    if (!renderQueue || !renderQueue->multiThread)
        return;
    renderQueue->Flush();
    __atomic_store_n(&KillGraphicsThread, true, __ATOMIC_SEQ_CST);
    PortRenderQueueWake();
    OS_ThreadWait(GraphicsThreadHandle);
    OS_ThreadClose(GraphicsThreadHandle);
    GraphicsThreadHandle = NULL;
    renderQueue->multiThread = false;
    OS_ThreadMakeCurrent();
}
