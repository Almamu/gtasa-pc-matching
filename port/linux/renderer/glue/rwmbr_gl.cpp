// The GL ES 2 backend's part of the renderer's glue (rwmbr_os.cpp has what both backends share): the GL context, the
// back buffer, the gamma ramp's pass and the swap.
//
// The back buffer: the game renders at its video mode's size (PC's D3D9 back buffer), into a framebuffer of that size
// which is what RWMBR's "back buffer" target binds (ES2RenderTarget::ResolveBackBuffer takes the framebuffer bound when
// the render queue first selects it). The swap scales it to the window (a full-screen window covers the desktop, with
// no mode change: docs/linux-port.md#video-modes), keeping its aspect with black bars, through glBlitFramebuffer
// (GL ES 3.0, which Mesa and the desktop drivers give an ES 2.0 request). Without it the game draws to the window's
// own framebuffer at the mode's size, bottom left.
#include <GLES2/gl2.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../platform/platform.h"
#include "../OSWrapper/OS_BASE/OS/OSSystem.h"
#include "renderer_glue.h"

// EGL's, which RQES2State asks for an extension's function: SDL's context gives it
#if defined(_WIN32)
// the clang-built Windows exe's (#4688): EGL's calling convention there (EGLAPIENTRY), as RQES2State.cpp calls it
extern "C" void *__stdcall eglGetProcAddress(const char *name) { return PortWindowGLGetProcAddress(name); }
#else
extern "C" void *eglGetProcAddress(const char *name) { return PortWindowGLGetProcAddress(name); }
#endif

namespace {

int backWidth = 640, backHeight = 480;
GLuint backFramebuffer, backColour, backDepth;
// GL's calling convention: stdcall on Windows (the clang-built Windows exe, #4688)
typedef void(GL_APIENTRY *BlitFramebufferFunc)(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum);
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
    backWidth = OS_ScreenGetWidth();
    backHeight = OS_ScreenGetHeight();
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

// the framebuffer bound for reading, width x height, if this frame's wanted (PortRendererScreenshotName)
void Screenshot(int frame, int width, int height, const char *what)
{
    char name[1024];
    if (!PortRendererScreenshotName(frame, name, sizeof(name)))
        return;
    unsigned char *pixels = (unsigned char *)malloc((size_t)width * height * 4);
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    PortRendererWriteScreenshot(name, frame, what, width, height, pixels);
    free(pixels);
}

}  // namespace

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
// defined in rq/RenderQueue.cpp: $GTASA_PORT_RATE's time in the swap
extern unsigned long long rqRateSwap;
unsigned long long RQ_Nanoseconds();

namespace {

void Swap()
{
    unsigned long long start = RQ_Nanoseconds();
    PortWindowSwap(PortRendererSwapVsync());
    rqRateSwap += RQ_Nanoseconds() - start;
}

}  // namespace

// ---- PC's gamma ramp (rwmbr_os.cpp's table) ----
//
// The back buffer is copied into a texture, and drawn to the window through the ramp's table. The GL state the render
// queue keeps is put back as it was after the draw.

namespace {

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

void UpdateRampTable()
{
    unsigned char table[256 * 3];
    bool identity;
    unsigned version = PortRendererGetGammaRamp(table, &identity);
    bool changed = version != rampVersion;
    rampVersion = version;
    rampOn = !identity;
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
        if (backWidth != (int)OS_ScreenGetWidth() || backHeight != (int)OS_ScreenGetHeight())
            SizeBackBuffer();
        glBindFramebuffer(GL_FRAMEBUFFER, backFramebuffer);
        glViewport(0, 0, backWidth, backHeight);
        if (scissor)
            glEnable(GL_SCISSOR_TEST);
    } else
        Swap();
}

bool PortRendererCreateContext()
{
    if (PortWindowCreateGLContext())
        return true;
#if !defined(_WIN32)
    // why, for the message (#4745)
    PortRendererFailed("no GL ES 2.0 context: %s", PortWindowLastError()[0] ? PortWindowLastError() : "no window");
#endif
    return false;
}

void PortRendererMakeCurrent(bool current)
{
    PortWindowGLMakeCurrent(current);
    if (current)
        PortRendererBindBackBuffer();
}
