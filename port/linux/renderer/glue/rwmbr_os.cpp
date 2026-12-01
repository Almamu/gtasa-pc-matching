// What RWMBR's driver (driver/mbr, rq, rq/es2, gl2toes2) calls outside itself, on Linux: Android's OS layer (OS_*:
// threads, mutexes, semaphores, the screen and its swap), the texture database's string hash, and the start-up
// Android's osw.cpp does before RenderWare opens (the render queue, its GL thread, rqInit).
//
// The GL ES 2 backend's own parts (its context, the back buffer's framebuffer, the swap and the gamma ramp's
// draw) are in rwmbr_gl.cpp, part of that backend (rq/RQBackend.h, #4685).
#include <rwcore.h>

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

// The backend's context follows the render queue: the main thread lets go of it, the queue's thread takes it
void OS_ThreadMakeCurrent() { PortRendererMakeCurrent(true); }

void OS_ThreadUnmakeCurrent() { PortRendererMakeCurrent(false); }

// ---- OS_BASE/OS/OSSystem: a desktop, at the game's mode ----

OSDeviceChip OS_SystemChip() { return OSDC_UnknownAndroid; }

namespace {

volatile int wantedWidth = 640, wantedHeight = 480;
// the flip's rwRASTERFLIPWAITVSYNC (#4654), set by the main thread between the render queue's finish and its
// rqSwapBuffers: the next finish waits for that swap, so it's never set again while a swap reads it
bool swapVsync;

pthread_mutex_t gammaMutex = PTHREAD_MUTEX_INITIALIZER;
unsigned char gammaTable[256 * 3];  // red, green and blue of each entry, 8 bits as they're scanned out
unsigned gammaVersion;
bool gammaIdentity = true;

}  // namespace

void PortRendererSetBackBufferSize(int width, int height)
{
    wantedWidth = width;
    wantedHeight = height;
}

unsigned int OS_ScreenGetWidth() { return wantedWidth; }
unsigned int OS_ScreenGetHeight() { return wantedHeight; }

void PortRendererSetSwapVsync(bool vsync) { swapVsync = vsync; }
bool PortRendererSwapVsync() { return swapVsync; }

// ---- PC's gamma ramp (docs/linux-port.md#gamma) ----
//
// The table CGamma::setGamma gives the D3D9 device (render_null.cpp's), set on the main thread; the backend applies it
// as the back buffer goes to the window, on the render queue's thread (rwmbr_gl.cpp's BlitThroughRamp for GL ES 2)

void PortRendererSetGammaRamp(const unsigned short *red, const unsigned short *green, const unsigned short *blue)
{
    unsigned char table[256 * 3];
    bool identity = true;
    for (int i = 0; i < 256; i++) {
        table[i * 3 + 0] = (unsigned char)((red[i] * 255u + 32767u) / 65535u);
        table[i * 3 + 1] = (unsigned char)((green[i] * 255u + 32767u) / 65535u);
        table[i * 3 + 2] = (unsigned char)((blue[i] * 255u + 32767u) / 65535u);
        if (table[i * 3] != i || table[i * 3 + 1] != i || table[i * 3 + 2] != i)
            identity = false;
    }
    pthread_mutex_lock(&gammaMutex);
    memcpy(gammaTable, table, sizeof(table));
    gammaIdentity = identity;
    gammaVersion++;
    pthread_mutex_unlock(&gammaMutex);
    if (getenv("GTASA_PORT_TRACE"))
        fprintf(stderr, "renderer: gamma ramp %s (entry 64: %d)\n", identity ? "the identity" : "set", table[64 * 3]);
}

unsigned PortRendererGetGammaRamp(unsigned char *table, bool *identity)
{
    pthread_mutex_lock(&gammaMutex);
    unsigned version = gammaVersion;
    *identity = gammaIdentity;
    memcpy(table, gammaTable, sizeof(gammaTable));
    pthread_mutex_unlock(&gammaMutex);
    return version;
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
    if (!PortRendererCreateContext())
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
