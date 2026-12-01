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
// "screenshot <file>" (window_sdl2.cpp). The framebuffer bound for reading, width x height: the back buffer as the
// game drew it, or with $GTASA_PORT_SCREENSHOT_WINDOW the window as it's shown, scaled and through the gamma ramp
void Screenshot(int frame, int width, int height, const char *what)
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
    unsigned char *pixels = (unsigned char *)malloc((size_t)width * height * 4);
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    FILE *file = fopen(name, "wb");
    if (file) {
        fprintf(file, "P6\n%d %d\n255\n", width, height);
        for (int y = height - 1; y >= 0; y--)
            for (int x = 0; x < width; x++)
                fwrite(pixels + ((size_t)y * width + x) * 4, 1, 3, file);
        fclose(file);
        fprintf(stderr, "renderer: frame %d's %s written to %s\n", frame, what, name);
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
// ---- PC's gamma ramp (docs/linux-port.md#gamma) ----
//
// PC's brightness is the D3D9 device's gamma ramp (CGamma::setGamma: each entry pow((i + 1) / 256, 1.2 - 0.7 *
// brightness), the slider's middle giving 0.85), which the adapter applies to what it scans out. Here it is applied
// as the back buffer goes to the window: the back buffer is copied into a texture, and drawn to the window through
// the ramp's table. The table is set on the main thread (render_null.cpp's device) and read here, on the GL thread.
// The GL state the render queue keeps is put back as it was after the draw.

namespace {

pthread_mutex_t gammaMutex = PTHREAD_MUTEX_INITIALIZER;
unsigned char gammaTable[256 * 3];  // red, green and blue of each entry, 8 bits as they're scanned out
unsigned gammaVersion;
bool gammaIdentity = true;

GLuint rampProgram, rampBuffer, rampTable, rampScene, rampFramebuffer;
int rampSceneWidth, rampSceneHeight;
unsigned rampVersion;
bool rampOn;

const char rampVertexShader[] = "attribute vec2 a_position;\n"
                                "varying vec2 v_uv;\n"
                                "void main()\n"
                                "{\n"
                                "    v_uv = a_position * 0.5 + 0.5;\n"
                                "    gl_Position = vec4(a_position, 0.0, 1.0);\n"
                                "}\n";
// the table's entry for each channel's 8-bit value, at its texel's centre
const char rampFragmentShader[] = "#ifdef GL_FRAGMENT_PRECISION_HIGH\n"
                                  "precision highp float;\n"
                                  "#else\n"
                                  "precision mediump float;\n"
                                  "#endif\n"
                                  "uniform sampler2D u_scene;\n"
                                  "uniform sampler2D u_table;\n"
                                  "varying vec2 v_uv;\n"
                                  "void main()\n"
                                  "{\n"
                                  "    vec3 c = texture2D(u_scene, v_uv).rgb * (255.0 / 256.0) + 0.5 / 256.0;\n"
                                  "    gl_FragColor = vec4(texture2D(u_table, vec2(c.r, 0.5)).r,\n"
                                  "                        texture2D(u_table, vec2(c.g, 0.5)).g,\n"
                                  "                        texture2D(u_table, vec2(c.b, 0.5)).b, 1.0);\n"
                                  "}\n";

GLuint CompileRampShader(GLenum type, const char *source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    GLint compiled = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (!compiled) {
        char log[1024] = "";
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
        fprintf(stderr, "renderer: gamma ramp shader: %s\n", log);
    }
    return shader;
}

// on the GL thread, the first time a ramp other than the identity is set: its program, quad and textures
bool MakeRampResources()
{
    if (rampProgram)
        return true;
    GLuint vertex = CompileRampShader(GL_VERTEX_SHADER, rampVertexShader);
    GLuint fragment = CompileRampShader(GL_FRAGMENT_SHADER, rampFragmentShader);
    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glBindAttribLocation(program, 0, "a_position");
    glLinkProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    GLint linked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        fprintf(stderr, "renderer: the gamma ramp's program doesn't link: no gamma ramp\n");
        glDeleteProgram(program);
        return false;
    }
    GLint savedProgram;
    glGetIntegerv(GL_CURRENT_PROGRAM, &savedProgram);
    glUseProgram(program);
    glUniform1i(glGetUniformLocation(program, "u_scene"), 0);
    glUniform1i(glGetUniformLocation(program, "u_table"), 1);
    glUseProgram(savedProgram);
    rampProgram = program;

    static const GLfloat quad[] = {-1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f};
    GLint savedBuffer;
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &savedBuffer);
    glGenBuffers(1, &rampBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, rampBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, savedBuffer);

    glGenTextures(1, &rampTable);
    glGenTextures(1, &rampScene);
    glGenFramebuffers(1, &rampFramebuffer);
    return true;
}

// on the GL thread, with GL_TEXTURE_2D's binding saved by the caller: the newest table into its texture
void UpdateRampTable()
{
    unsigned char table[256 * 3];
    pthread_mutex_lock(&gammaMutex);
    bool changed = gammaVersion != rampVersion;
    rampVersion = gammaVersion;
    rampOn = !gammaIdentity;
    memcpy(table, gammaTable, sizeof(table));
    pthread_mutex_unlock(&gammaMutex);
    if (!changed || !rampOn)
        return;
    if (!MakeRampResources()) {
        rampOn = false;
        return;
    }
    glBindTexture(GL_TEXTURE_2D, rampTable);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 256, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, table);  // 768-byte rows: any alignment
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

// on the GL thread, in place of the swap's blit: the back buffer into the window's rectangle through the ramp, or
// false if the ramp is the identity (the caller blits)
bool BlitThroughRamp(int x, int y, int width, int height, GLenum filter)
{
    GLint savedActive, savedTextures[2], savedProgram, savedBuffer;
    glGetIntegerv(GL_ACTIVE_TEXTURE, &savedActive);
    glActiveTexture(GL_TEXTURE1);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &savedTextures[1]);
    glActiveTexture(GL_TEXTURE0);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &savedTextures[0]);
    UpdateRampTable();
    if (!rampOn) {
        glBindTexture(GL_TEXTURE_2D, savedTextures[0]);
        glActiveTexture(savedActive);
        return false;
    }
    glGetIntegerv(GL_CURRENT_PROGRAM, &savedProgram);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &savedBuffer);

    // the back buffer into a texture of its size
    glBindTexture(GL_TEXTURE_2D, rampScene);
    if (rampSceneWidth != backWidth || rampSceneHeight != backHeight) {
        rampSceneWidth = backWidth;
        rampSceneHeight = backHeight;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, backWidth, backHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glBindFramebuffer(GL_FRAMEBUFFER, rampFramebuffer);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, rampScene, 0);
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, backFramebuffer);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, rampFramebuffer);
    blitFramebuffer(0, 0, backWidth, backHeight, 0, 0, backWidth, backHeight, GL_COLOR_BUFFER_BIT, GL_NEAREST);

    // drawn into the window's rectangle, with nothing of the render queue's state in the way
    GLboolean blend = glIsEnabled(GL_BLEND), depth = glIsEnabled(GL_DEPTH_TEST), cull = glIsEnabled(GL_CULL_FACE),
              stencil = glIsEnabled(GL_STENCIL_TEST), colourMask[4];
    glGetBooleanv(GL_COLOR_WRITEMASK, colourMask);
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    GLint numAttributes = 0;
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &numAttributes);
    if (numAttributes > 32)
        numAttributes = 32;
    GLint enabled[32];
    for (int i = 0; i < numAttributes; i++) {
        glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &enabled[i]);
        if (i && enabled[i])
            glDisableVertexAttribArray(i);
    }
    GLint size0, type0, normalized0, stride0, buffer0;
    void *pointer0;
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_SIZE, &size0);
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_TYPE, &type0);
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED, &normalized0);
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_STRIDE, &stride0);
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &buffer0);
    glGetVertexAttribPointerv(0, GL_VERTEX_ATTRIB_ARRAY_POINTER, &pointer0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(x, y, width, height);
    glUseProgram(rampProgram);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, rampTable);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, rampScene);
    glBindBuffer(GL_ARRAY_BUFFER, rampBuffer);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(0);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    // the render queue's state as it was
    glBindBuffer(GL_ARRAY_BUFFER, buffer0);
    glVertexAttribPointer(0, size0, type0, normalized0, stride0, pointer0);
    for (int i = 0; i < numAttributes; i++)
        if (enabled[i])
            glEnableVertexAttribArray(i);
        else if (!i)
            glDisableVertexAttribArray(i);
    glBindBuffer(GL_ARRAY_BUFFER, savedBuffer);
    glUseProgram(savedProgram);
    glBindTexture(GL_TEXTURE_2D, savedTextures[0]);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, savedTextures[1]);
    glActiveTexture(savedActive);
    if (blend)
        glEnable(GL_BLEND);
    if (depth)
        glEnable(GL_DEPTH_TEST);
    if (cull)
        glEnable(GL_CULL_FACE);
    if (stencil)
        glEnable(GL_STENCIL_TEST);
    glColorMask(colourMask[0], colourMask[1], colourMask[2], colourMask[3]);
    return true;
}

}  // namespace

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

void OS_ScreenSwapBuffers()
{
    static int frame;
    static const bool windowShots = getenv("GTASA_PORT_SCREENSHOT_WINDOW") != NULL;
    if (!windowShots || !backFramebuffer)
        Screenshot(frame, backWidth, backHeight, "back buffer");
    frame++;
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
        GLenum filter = width == backWidth && height == backHeight ? GL_NEAREST : GL_LINEAR;
        if (!BlitThroughRamp(x, y, width, height, filter)) {
            glBindFramebuffer(GL_READ_FRAMEBUFFER, backFramebuffer);
            blitFramebuffer(0, 0, backWidth, backHeight, x, y, x + width, y + height, GL_COLOR_BUFFER_BIT, filter);
        }
        if (windowShots) {
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
            Screenshot(frame - 1, windowWidth, windowHeight, "window");
        }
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
