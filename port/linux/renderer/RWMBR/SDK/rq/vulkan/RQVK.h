// PC: the render queue's Vulkan backend (#4687), beside rq/es2's GL ES 2 one: the same commands (RQCommands.inl),
// executed on the render queue's thread with Vulkan 1.3 (dynamic rendering, extended dynamic state) and
// VK_KHR_push_descriptor. Not Android's: the port's own, built in place of rq/es2 with GTASA_PORT_RENDERER=vulkan
// (docs/linux-port.md#vulkan).
//
// Its images keep GL's row order: nothing is flipped as it's drawn (a vertex shader's clip space is GL's, its depth
// mapped to Vulkan's 0..1), so a render target's first row is the bottom one as in a GL framebuffer, a viewport or
// scissor rectangle has GL's numbers, and GL's counter-clockwise front faces are Vulkan's clockwise ones. Only the
// swap's pass to the window turns the back buffer the right way up.
#pragma once

#include <vulkan/vulkan.h>

#include <functional>
#include <string>
#include <vector>

#include "../RenderQueue.h"
#include "../RQBuffer.h"
#include "../RQRenderTarget.h"
#include "../RQShader.h"
#include "../RQTexture.h"

// defined in ../RenderQueue.cpp, set by rqInit
extern int RQMaxBones;

// an image and its view, with what the backend tracks of it
struct VKImage
{
    VkImage image = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
    VkFormat format = VK_FORMAT_UNDEFINED;
    VkImageAspectFlags aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    VkImageLayout layout = VK_IMAGE_LAYOUT_UNDEFINED;
    unsigned width = 0, height = 0, mips = 1;
    bool drawnTo = false;  // written as an attachment since the last barrier: sampling it needs one
};

// a buffer in host-visible memory, mapped
struct VKBuffer
{
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    void *mapped = NULL;
    VkDeviceSize size = 0;
};

// a slice of the frame's ring buffer: where data for this frame's commands goes (vertices, indices, uniforms, uploads)
struct VKSlice
{
    VkBuffer buffer;
    VkDeviceSize offset;
    void *mapped;
};

class VKTexture;
class VKRenderTarget;
class VKShader;

namespace vk {

extern VkInstance instance;
extern VkPhysicalDevice physicalDevice;
extern VkDevice device;
extern VkQueue queue;
extern VkPhysicalDeviceProperties properties;
extern VkPhysicalDeviceFeatures features;
extern VkFormat depthFormat;
extern VkDescriptorSetLayout setLayout;
extern VkPipelineLayout pipelineLayout;
extern PFN_vkCmdPushDescriptorSetKHR cmdPushDescriptorSet;

// the frame's command buffer, begun when the first command needs it
VkCommandBuffer Cmd();
// ends the dynamic rendering if it's on (transfers and barriers come outside it)
void EndRendering();
// a full memory barrier between what's recorded and what's next (outside a rendering)
void Barrier();
// the image into a layout, with a full barrier
void Transition(VKImage &image, VkImageLayout layout);
// the rendering on the selected target, begun if it isn't
void BeginRendering();
// the data of this frame's commands
VKSlice Allocate(VkDeviceSize size, VkDeviceSize alignment);
// run once the frame that's recording has finished on the GPU
void Defer(std::function<void()> destroy);
// submits what's recorded and waits for it (a read-back); recording goes on after it
void SubmitAndWait();

uint32_t MemoryType(uint32_t typeBits, VkMemoryPropertyFlags properties);
bool CreateBuffer(VKBuffer &buffer, VkDeviceSize size, VkBufferUsageFlags usage);
void DestroyBuffer(VKBuffer &buffer);  // deferred
bool CreateImage(VKImage &image, unsigned width, unsigned height, unsigned mips, VkFormat format,
                 VkImageUsageFlags usage, VkImageAspectFlags aspect, const VkComponentMapping *swizzle = NULL);
void DestroyImage(VKImage &image);  // deferred
VkShaderModule CompileGLSL(const std::string &source, bool vertex, const char *name);

// the back buffer's images (RQVKDevice.cpp)
VKImage *BackColor();
VKImage *BackDepth();
// the selected render target: NULL for the back buffer
extern VKRenderTarget *currentTarget;
// the target's images (the back buffer's for NULL) and its size
VKImage *TargetColor(VKRenderTarget *target);
VKImage *TargetDepth(VKRenderTarget *target);
void TargetSize(VKRenderTarget *target, unsigned &width, unsigned &height);

// the state's (RQVKState.cpp): marks the dynamic state to be set again on a new command buffer
void InvalidateState();
// GL's viewport and scissor (GL's numbers: RQVK.h), and what glClear reads of the state
void SetViewport(int x, int y, int width, int height);
void SetScissor(bool enabled, int x, int y, int width, int height);
bool ClearRect(int &x, int &y, int &width, int &height);
bool DepthWriteEnabled();
uint32_t StencilWriteMask();
void TargetChanged();
// before a draw: the pipeline for the shader, the vertex layout and the topology, bound, and the dynamic state
bool PrepareDraw(VKShader *shader, VkPrimitiveTopology topology, const uint32_t *strides, const VkFormat *formats);
// the textures the draws sample (RQVKTexture.cpp): slot's, or a black one; made readable before the rendering begins
void PrepareTextures(VKShader *shader);
void TextureDescriptor(unsigned slot, VkDescriptorImageInfo &info);
void TexturesInit();
void TexturesShutdown();

}  // namespace vk

// a shader (RQVKShader.cpp): the ES2 builder's GLSL, as Vulkan GLSL and SPIR-V, and its uniforms' block
struct VKUniform
{
    std::string name;
    std::string type;  // float, vec2, vec3, vec4, mat3, mat4 (others are kept but not set)
    unsigned arraySize;  // 0 for none
    unsigned offset;  // in the std140 block
};

// the main thread's side of the shader's constants, as ES2Shader's (es2/RQES2.h): sent with rqSelectShader when they
// change
struct VKVectorBinding
{
    float value[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    unsigned numVals = 4;
    bool isDirty = true;
};

struct VKMatrixBinding
{
    float value[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
    bool isDirty = true;
};

class VKShader : public RQShader
{
public:
    // the main thread's
    VKVectorBinding vBindings[SCV_MAX];
    VKMatrixBinding mBindings[SCM_MAX];
    static float colorAttribute[4];
    static bool colorAttributeDirty;
    // the render queue's
    VkShaderModule vertexModule = VK_NULL_HANDLE, pixelModule = VK_NULL_HANDLE;
    unsigned id = 0;  // the pipelines' key
    std::vector<VKUniform> uniforms;
    int vectorOffsets[SCV_MAX];
    int vectorSizes[SCV_MAX];
    int matrixOffsets[SCM_MAX];
    int matrixSizes[SCM_MAX];  // 9 or 16
    int bonesOffset = -1;
    unsigned bonesCapacity = 0;
    std::vector<unsigned char> block;  // the uniforms' std140 block
    bool blockDirty = true;
    VkBuffer blockBuffer = VK_NULL_HANDLE;
    VkDeviceSize blockOffset = 0;
    unsigned blockFrame = ~0u;
    unsigned attributeMask = 0;  // the VAT_ locations the vertex shader reads
    unsigned samplerMask = 0;  // the texture slots the pixel shader samples
    unsigned flags = 0;

    VKShader();
    virtual ~VKShader();
    bool Build(const char *pCode, const char *vCode);
    virtual void SetVectorConstant(RQShaderVectorConstantID id, const float *val, int numVals);
    virtual void SetMatrixConstant(RQShaderMatrixConstantID id, const float *val);
    virtual void SetBonesConstant(int boneCount, const float *val);
    virtual void SetColorAttribute(const float *val);
    virtual void Select();
    static VKShader *activeShader;
};

// the frame's counter (RQVKDevice.cpp), for what's valid within one frame's ring buffer
extern unsigned vkFrameSerial;
// GL's constant colour attribute (glVertexAttrib4fv(VAT_Color)): a disabled VAT_Color reads it
extern float vkConstantColor[4];
