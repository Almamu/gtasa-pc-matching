// written by tools/windowsrender.py from vulkan_core.h and vulkan_win32.h (#4724): the Vulkan functions,
// each looked up in the Vulkan loader on its first call: nothing of vulkan-1.dll is imported
#include <windows.h>
#define VK_USE_PLATFORM_WIN32_KHR
#include <vulkan/vulkan.h>

void *PortVulkanProcAddress(const char *name);

extern "C" {
VkResult VKAPI_CALL vkCreateInstance(const VkInstanceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkInstance* pInstance)
{
    static PFN_vkCreateInstance function;
    if (!function)
        function = (PFN_vkCreateInstance)PortVulkanProcAddress("vkCreateInstance");
    return function(pCreateInfo, pAllocator, pInstance);
}
void VKAPI_CALL vkDestroyInstance(VkInstance instance, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyInstance function;
    if (!function)
        function = (PFN_vkDestroyInstance)PortVulkanProcAddress("vkDestroyInstance");
    function(instance, pAllocator);
}
VkResult VKAPI_CALL vkEnumeratePhysicalDevices(VkInstance instance, uint32_t* pPhysicalDeviceCount, VkPhysicalDevice* pPhysicalDevices)
{
    static PFN_vkEnumeratePhysicalDevices function;
    if (!function)
        function = (PFN_vkEnumeratePhysicalDevices)PortVulkanProcAddress("vkEnumeratePhysicalDevices");
    return function(instance, pPhysicalDeviceCount, pPhysicalDevices);
}
void VKAPI_CALL vkGetPhysicalDeviceFeatures(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures* pFeatures)
{
    static PFN_vkGetPhysicalDeviceFeatures function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceFeatures)PortVulkanProcAddress("vkGetPhysicalDeviceFeatures");
    function(physicalDevice, pFeatures);
}
void VKAPI_CALL vkGetPhysicalDeviceFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties* pFormatProperties)
{
    static PFN_vkGetPhysicalDeviceFormatProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceFormatProperties)PortVulkanProcAddress("vkGetPhysicalDeviceFormatProperties");
    function(physicalDevice, format, pFormatProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceImageFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type, VkImageTiling tiling, VkImageUsageFlags usage, VkImageCreateFlags flags, VkImageFormatProperties* pImageFormatProperties)
{
    static PFN_vkGetPhysicalDeviceImageFormatProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceImageFormatProperties)PortVulkanProcAddress("vkGetPhysicalDeviceImageFormatProperties");
    return function(physicalDevice, format, type, tiling, usage, flags, pImageFormatProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties* pProperties)
{
    static PFN_vkGetPhysicalDeviceProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceProperties)PortVulkanProcAddress("vkGetPhysicalDeviceProperties");
    function(physicalDevice, pProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties* pQueueFamilyProperties)
{
    static PFN_vkGetPhysicalDeviceQueueFamilyProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceQueueFamilyProperties)PortVulkanProcAddress("vkGetPhysicalDeviceQueueFamilyProperties");
    function(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties* pMemoryProperties)
{
    static PFN_vkGetPhysicalDeviceMemoryProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceMemoryProperties)PortVulkanProcAddress("vkGetPhysicalDeviceMemoryProperties");
    function(physicalDevice, pMemoryProperties);
}
PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(VkInstance instance, const char* pName)
{
    static PFN_vkGetInstanceProcAddr function;
    if (!function)
        function = (PFN_vkGetInstanceProcAddr)PortVulkanProcAddress("vkGetInstanceProcAddr");
    return function(instance, pName);
}
PFN_vkVoidFunction VKAPI_CALL vkGetDeviceProcAddr(VkDevice device, const char* pName)
{
    static PFN_vkGetDeviceProcAddr function;
    if (!function)
        function = (PFN_vkGetDeviceProcAddr)PortVulkanProcAddress("vkGetDeviceProcAddr");
    return function(device, pName);
}
VkResult VKAPI_CALL vkCreateDevice(VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDevice* pDevice)
{
    static PFN_vkCreateDevice function;
    if (!function)
        function = (PFN_vkCreateDevice)PortVulkanProcAddress("vkCreateDevice");
    return function(physicalDevice, pCreateInfo, pAllocator, pDevice);
}
void VKAPI_CALL vkDestroyDevice(VkDevice device, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyDevice function;
    if (!function)
        function = (PFN_vkDestroyDevice)PortVulkanProcAddress("vkDestroyDevice");
    function(device, pAllocator);
}
VkResult VKAPI_CALL vkEnumerateInstanceExtensionProperties(const char* pLayerName, uint32_t* pPropertyCount, VkExtensionProperties* pProperties)
{
    static PFN_vkEnumerateInstanceExtensionProperties function;
    if (!function)
        function = (PFN_vkEnumerateInstanceExtensionProperties)PortVulkanProcAddress("vkEnumerateInstanceExtensionProperties");
    return function(pLayerName, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkEnumerateDeviceExtensionProperties(VkPhysicalDevice physicalDevice, const char* pLayerName, uint32_t* pPropertyCount, VkExtensionProperties* pProperties)
{
    static PFN_vkEnumerateDeviceExtensionProperties function;
    if (!function)
        function = (PFN_vkEnumerateDeviceExtensionProperties)PortVulkanProcAddress("vkEnumerateDeviceExtensionProperties");
    return function(physicalDevice, pLayerName, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkEnumerateInstanceLayerProperties(uint32_t* pPropertyCount, VkLayerProperties* pProperties)
{
    static PFN_vkEnumerateInstanceLayerProperties function;
    if (!function)
        function = (PFN_vkEnumerateInstanceLayerProperties)PortVulkanProcAddress("vkEnumerateInstanceLayerProperties");
    return function(pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkEnumerateDeviceLayerProperties(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkLayerProperties* pProperties)
{
    static PFN_vkEnumerateDeviceLayerProperties function;
    if (!function)
        function = (PFN_vkEnumerateDeviceLayerProperties)PortVulkanProcAddress("vkEnumerateDeviceLayerProperties");
    return function(physicalDevice, pPropertyCount, pProperties);
}
void VKAPI_CALL vkGetDeviceQueue(VkDevice device, uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue* pQueue)
{
    static PFN_vkGetDeviceQueue function;
    if (!function)
        function = (PFN_vkGetDeviceQueue)PortVulkanProcAddress("vkGetDeviceQueue");
    function(device, queueFamilyIndex, queueIndex, pQueue);
}
VkResult VKAPI_CALL vkQueueSubmit(VkQueue queue, uint32_t submitCount, const VkSubmitInfo* pSubmits, VkFence fence)
{
    static PFN_vkQueueSubmit function;
    if (!function)
        function = (PFN_vkQueueSubmit)PortVulkanProcAddress("vkQueueSubmit");
    return function(queue, submitCount, pSubmits, fence);
}
VkResult VKAPI_CALL vkQueueWaitIdle(VkQueue queue)
{
    static PFN_vkQueueWaitIdle function;
    if (!function)
        function = (PFN_vkQueueWaitIdle)PortVulkanProcAddress("vkQueueWaitIdle");
    return function(queue);
}
VkResult VKAPI_CALL vkDeviceWaitIdle(VkDevice device)
{
    static PFN_vkDeviceWaitIdle function;
    if (!function)
        function = (PFN_vkDeviceWaitIdle)PortVulkanProcAddress("vkDeviceWaitIdle");
    return function(device);
}
VkResult VKAPI_CALL vkAllocateMemory(VkDevice device, const VkMemoryAllocateInfo* pAllocateInfo, const VkAllocationCallbacks* pAllocator, VkDeviceMemory* pMemory)
{
    static PFN_vkAllocateMemory function;
    if (!function)
        function = (PFN_vkAllocateMemory)PortVulkanProcAddress("vkAllocateMemory");
    return function(device, pAllocateInfo, pAllocator, pMemory);
}
void VKAPI_CALL vkFreeMemory(VkDevice device, VkDeviceMemory memory, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkFreeMemory function;
    if (!function)
        function = (PFN_vkFreeMemory)PortVulkanProcAddress("vkFreeMemory");
    function(device, memory, pAllocator);
}
VkResult VKAPI_CALL vkMapMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size, VkMemoryMapFlags flags, void** ppData)
{
    static PFN_vkMapMemory function;
    if (!function)
        function = (PFN_vkMapMemory)PortVulkanProcAddress("vkMapMemory");
    return function(device, memory, offset, size, flags, ppData);
}
void VKAPI_CALL vkUnmapMemory(VkDevice device, VkDeviceMemory memory)
{
    static PFN_vkUnmapMemory function;
    if (!function)
        function = (PFN_vkUnmapMemory)PortVulkanProcAddress("vkUnmapMemory");
    function(device, memory);
}
VkResult VKAPI_CALL vkFlushMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges)
{
    static PFN_vkFlushMappedMemoryRanges function;
    if (!function)
        function = (PFN_vkFlushMappedMemoryRanges)PortVulkanProcAddress("vkFlushMappedMemoryRanges");
    return function(device, memoryRangeCount, pMemoryRanges);
}
VkResult VKAPI_CALL vkInvalidateMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges)
{
    static PFN_vkInvalidateMappedMemoryRanges function;
    if (!function)
        function = (PFN_vkInvalidateMappedMemoryRanges)PortVulkanProcAddress("vkInvalidateMappedMemoryRanges");
    return function(device, memoryRangeCount, pMemoryRanges);
}
void VKAPI_CALL vkGetDeviceMemoryCommitment(VkDevice device, VkDeviceMemory memory, VkDeviceSize* pCommittedMemoryInBytes)
{
    static PFN_vkGetDeviceMemoryCommitment function;
    if (!function)
        function = (PFN_vkGetDeviceMemoryCommitment)PortVulkanProcAddress("vkGetDeviceMemoryCommitment");
    function(device, memory, pCommittedMemoryInBytes);
}
VkResult VKAPI_CALL vkBindBufferMemory(VkDevice device, VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset)
{
    static PFN_vkBindBufferMemory function;
    if (!function)
        function = (PFN_vkBindBufferMemory)PortVulkanProcAddress("vkBindBufferMemory");
    return function(device, buffer, memory, memoryOffset);
}
VkResult VKAPI_CALL vkBindImageMemory(VkDevice device, VkImage image, VkDeviceMemory memory, VkDeviceSize memoryOffset)
{
    static PFN_vkBindImageMemory function;
    if (!function)
        function = (PFN_vkBindImageMemory)PortVulkanProcAddress("vkBindImageMemory");
    return function(device, image, memory, memoryOffset);
}
void VKAPI_CALL vkGetBufferMemoryRequirements(VkDevice device, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements)
{
    static PFN_vkGetBufferMemoryRequirements function;
    if (!function)
        function = (PFN_vkGetBufferMemoryRequirements)PortVulkanProcAddress("vkGetBufferMemoryRequirements");
    function(device, buffer, pMemoryRequirements);
}
void VKAPI_CALL vkGetImageMemoryRequirements(VkDevice device, VkImage image, VkMemoryRequirements* pMemoryRequirements)
{
    static PFN_vkGetImageMemoryRequirements function;
    if (!function)
        function = (PFN_vkGetImageMemoryRequirements)PortVulkanProcAddress("vkGetImageMemoryRequirements");
    function(device, image, pMemoryRequirements);
}
void VKAPI_CALL vkGetImageSparseMemoryRequirements(VkDevice device, VkImage image, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements* pSparseMemoryRequirements)
{
    static PFN_vkGetImageSparseMemoryRequirements function;
    if (!function)
        function = (PFN_vkGetImageSparseMemoryRequirements)PortVulkanProcAddress("vkGetImageSparseMemoryRequirements");
    function(device, image, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
void VKAPI_CALL vkGetPhysicalDeviceSparseImageFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type, VkSampleCountFlagBits samples, VkImageUsageFlags usage, VkImageTiling tiling, uint32_t* pPropertyCount, VkSparseImageFormatProperties* pProperties)
{
    static PFN_vkGetPhysicalDeviceSparseImageFormatProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSparseImageFormatProperties)PortVulkanProcAddress("vkGetPhysicalDeviceSparseImageFormatProperties");
    function(physicalDevice, format, type, samples, usage, tiling, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkQueueBindSparse(VkQueue queue, uint32_t bindInfoCount, const VkBindSparseInfo* pBindInfo, VkFence fence)
{
    static PFN_vkQueueBindSparse function;
    if (!function)
        function = (PFN_vkQueueBindSparse)PortVulkanProcAddress("vkQueueBindSparse");
    return function(queue, bindInfoCount, pBindInfo, fence);
}
VkResult VKAPI_CALL vkCreateFence(VkDevice device, const VkFenceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence)
{
    static PFN_vkCreateFence function;
    if (!function)
        function = (PFN_vkCreateFence)PortVulkanProcAddress("vkCreateFence");
    return function(device, pCreateInfo, pAllocator, pFence);
}
void VKAPI_CALL vkDestroyFence(VkDevice device, VkFence fence, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyFence function;
    if (!function)
        function = (PFN_vkDestroyFence)PortVulkanProcAddress("vkDestroyFence");
    function(device, fence, pAllocator);
}
VkResult VKAPI_CALL vkResetFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences)
{
    static PFN_vkResetFences function;
    if (!function)
        function = (PFN_vkResetFences)PortVulkanProcAddress("vkResetFences");
    return function(device, fenceCount, pFences);
}
VkResult VKAPI_CALL vkGetFenceStatus(VkDevice device, VkFence fence)
{
    static PFN_vkGetFenceStatus function;
    if (!function)
        function = (PFN_vkGetFenceStatus)PortVulkanProcAddress("vkGetFenceStatus");
    return function(device, fence);
}
VkResult VKAPI_CALL vkWaitForFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences, VkBool32 waitAll, uint64_t timeout)
{
    static PFN_vkWaitForFences function;
    if (!function)
        function = (PFN_vkWaitForFences)PortVulkanProcAddress("vkWaitForFences");
    return function(device, fenceCount, pFences, waitAll, timeout);
}
VkResult VKAPI_CALL vkCreateSemaphore(VkDevice device, const VkSemaphoreCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSemaphore* pSemaphore)
{
    static PFN_vkCreateSemaphore function;
    if (!function)
        function = (PFN_vkCreateSemaphore)PortVulkanProcAddress("vkCreateSemaphore");
    return function(device, pCreateInfo, pAllocator, pSemaphore);
}
void VKAPI_CALL vkDestroySemaphore(VkDevice device, VkSemaphore semaphore, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroySemaphore function;
    if (!function)
        function = (PFN_vkDestroySemaphore)PortVulkanProcAddress("vkDestroySemaphore");
    function(device, semaphore, pAllocator);
}
VkResult VKAPI_CALL vkCreateQueryPool(VkDevice device, const VkQueryPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkQueryPool* pQueryPool)
{
    static PFN_vkCreateQueryPool function;
    if (!function)
        function = (PFN_vkCreateQueryPool)PortVulkanProcAddress("vkCreateQueryPool");
    return function(device, pCreateInfo, pAllocator, pQueryPool);
}
void VKAPI_CALL vkDestroyQueryPool(VkDevice device, VkQueryPool queryPool, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyQueryPool function;
    if (!function)
        function = (PFN_vkDestroyQueryPool)PortVulkanProcAddress("vkDestroyQueryPool");
    function(device, queryPool, pAllocator);
}
VkResult VKAPI_CALL vkGetQueryPoolResults(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, size_t dataSize, void* pData, VkDeviceSize stride, VkQueryResultFlags flags)
{
    static PFN_vkGetQueryPoolResults function;
    if (!function)
        function = (PFN_vkGetQueryPoolResults)PortVulkanProcAddress("vkGetQueryPoolResults");
    return function(device, queryPool, firstQuery, queryCount, dataSize, pData, stride, flags);
}
VkResult VKAPI_CALL vkCreateBuffer(VkDevice device, const VkBufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBuffer* pBuffer)
{
    static PFN_vkCreateBuffer function;
    if (!function)
        function = (PFN_vkCreateBuffer)PortVulkanProcAddress("vkCreateBuffer");
    return function(device, pCreateInfo, pAllocator, pBuffer);
}
void VKAPI_CALL vkDestroyBuffer(VkDevice device, VkBuffer buffer, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyBuffer function;
    if (!function)
        function = (PFN_vkDestroyBuffer)PortVulkanProcAddress("vkDestroyBuffer");
    function(device, buffer, pAllocator);
}
VkResult VKAPI_CALL vkCreateImage(VkDevice device, const VkImageCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImage* pImage)
{
    static PFN_vkCreateImage function;
    if (!function)
        function = (PFN_vkCreateImage)PortVulkanProcAddress("vkCreateImage");
    return function(device, pCreateInfo, pAllocator, pImage);
}
void VKAPI_CALL vkDestroyImage(VkDevice device, VkImage image, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyImage function;
    if (!function)
        function = (PFN_vkDestroyImage)PortVulkanProcAddress("vkDestroyImage");
    function(device, image, pAllocator);
}
void VKAPI_CALL vkGetImageSubresourceLayout(VkDevice device, VkImage image, const VkImageSubresource* pSubresource, VkSubresourceLayout* pLayout)
{
    static PFN_vkGetImageSubresourceLayout function;
    if (!function)
        function = (PFN_vkGetImageSubresourceLayout)PortVulkanProcAddress("vkGetImageSubresourceLayout");
    function(device, image, pSubresource, pLayout);
}
VkResult VKAPI_CALL vkCreateImageView(VkDevice device, const VkImageViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImageView* pView)
{
    static PFN_vkCreateImageView function;
    if (!function)
        function = (PFN_vkCreateImageView)PortVulkanProcAddress("vkCreateImageView");
    return function(device, pCreateInfo, pAllocator, pView);
}
void VKAPI_CALL vkDestroyImageView(VkDevice device, VkImageView imageView, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyImageView function;
    if (!function)
        function = (PFN_vkDestroyImageView)PortVulkanProcAddress("vkDestroyImageView");
    function(device, imageView, pAllocator);
}
VkResult VKAPI_CALL vkCreateCommandPool(VkDevice device, const VkCommandPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCommandPool* pCommandPool)
{
    static PFN_vkCreateCommandPool function;
    if (!function)
        function = (PFN_vkCreateCommandPool)PortVulkanProcAddress("vkCreateCommandPool");
    return function(device, pCreateInfo, pAllocator, pCommandPool);
}
void VKAPI_CALL vkDestroyCommandPool(VkDevice device, VkCommandPool commandPool, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyCommandPool function;
    if (!function)
        function = (PFN_vkDestroyCommandPool)PortVulkanProcAddress("vkDestroyCommandPool");
    function(device, commandPool, pAllocator);
}
VkResult VKAPI_CALL vkResetCommandPool(VkDevice device, VkCommandPool commandPool, VkCommandPoolResetFlags flags)
{
    static PFN_vkResetCommandPool function;
    if (!function)
        function = (PFN_vkResetCommandPool)PortVulkanProcAddress("vkResetCommandPool");
    return function(device, commandPool, flags);
}
VkResult VKAPI_CALL vkAllocateCommandBuffers(VkDevice device, const VkCommandBufferAllocateInfo* pAllocateInfo, VkCommandBuffer* pCommandBuffers)
{
    static PFN_vkAllocateCommandBuffers function;
    if (!function)
        function = (PFN_vkAllocateCommandBuffers)PortVulkanProcAddress("vkAllocateCommandBuffers");
    return function(device, pAllocateInfo, pCommandBuffers);
}
void VKAPI_CALL vkFreeCommandBuffers(VkDevice device, VkCommandPool commandPool, uint32_t commandBufferCount, const VkCommandBuffer* pCommandBuffers)
{
    static PFN_vkFreeCommandBuffers function;
    if (!function)
        function = (PFN_vkFreeCommandBuffers)PortVulkanProcAddress("vkFreeCommandBuffers");
    function(device, commandPool, commandBufferCount, pCommandBuffers);
}
VkResult VKAPI_CALL vkBeginCommandBuffer(VkCommandBuffer commandBuffer, const VkCommandBufferBeginInfo* pBeginInfo)
{
    static PFN_vkBeginCommandBuffer function;
    if (!function)
        function = (PFN_vkBeginCommandBuffer)PortVulkanProcAddress("vkBeginCommandBuffer");
    return function(commandBuffer, pBeginInfo);
}
VkResult VKAPI_CALL vkEndCommandBuffer(VkCommandBuffer commandBuffer)
{
    static PFN_vkEndCommandBuffer function;
    if (!function)
        function = (PFN_vkEndCommandBuffer)PortVulkanProcAddress("vkEndCommandBuffer");
    return function(commandBuffer);
}
VkResult VKAPI_CALL vkResetCommandBuffer(VkCommandBuffer commandBuffer, VkCommandBufferResetFlags flags)
{
    static PFN_vkResetCommandBuffer function;
    if (!function)
        function = (PFN_vkResetCommandBuffer)PortVulkanProcAddress("vkResetCommandBuffer");
    return function(commandBuffer, flags);
}
void VKAPI_CALL vkCmdCopyBuffer(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferCopy* pRegions)
{
    static PFN_vkCmdCopyBuffer function;
    if (!function)
        function = (PFN_vkCmdCopyBuffer)PortVulkanProcAddress("vkCmdCopyBuffer");
    function(commandBuffer, srcBuffer, dstBuffer, regionCount, pRegions);
}
void VKAPI_CALL vkCmdCopyImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageCopy* pRegions)
{
    static PFN_vkCmdCopyImage function;
    if (!function)
        function = (PFN_vkCmdCopyImage)PortVulkanProcAddress("vkCmdCopyImage");
    function(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions);
}
void VKAPI_CALL vkCmdCopyBufferToImage(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy* pRegions)
{
    static PFN_vkCmdCopyBufferToImage function;
    if (!function)
        function = (PFN_vkCmdCopyBufferToImage)PortVulkanProcAddress("vkCmdCopyBufferToImage");
    function(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions);
}
void VKAPI_CALL vkCmdCopyImageToBuffer(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferImageCopy* pRegions)
{
    static PFN_vkCmdCopyImageToBuffer function;
    if (!function)
        function = (PFN_vkCmdCopyImageToBuffer)PortVulkanProcAddress("vkCmdCopyImageToBuffer");
    function(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions);
}
void VKAPI_CALL vkCmdUpdateBuffer(VkCommandBuffer commandBuffer, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize dataSize, const void* pData)
{
    static PFN_vkCmdUpdateBuffer function;
    if (!function)
        function = (PFN_vkCmdUpdateBuffer)PortVulkanProcAddress("vkCmdUpdateBuffer");
    function(commandBuffer, dstBuffer, dstOffset, dataSize, pData);
}
void VKAPI_CALL vkCmdFillBuffer(VkCommandBuffer commandBuffer, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize size, uint32_t data)
{
    static PFN_vkCmdFillBuffer function;
    if (!function)
        function = (PFN_vkCmdFillBuffer)PortVulkanProcAddress("vkCmdFillBuffer");
    function(commandBuffer, dstBuffer, dstOffset, size, data);
}
void VKAPI_CALL vkCmdPipelineBarrier(VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const VkMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier* pImageMemoryBarriers)
{
    static PFN_vkCmdPipelineBarrier function;
    if (!function)
        function = (PFN_vkCmdPipelineBarrier)PortVulkanProcAddress("vkCmdPipelineBarrier");
    function(commandBuffer, srcStageMask, dstStageMask, dependencyFlags, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers);
}
void VKAPI_CALL vkCmdBeginQuery(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, VkQueryControlFlags flags)
{
    static PFN_vkCmdBeginQuery function;
    if (!function)
        function = (PFN_vkCmdBeginQuery)PortVulkanProcAddress("vkCmdBeginQuery");
    function(commandBuffer, queryPool, query, flags);
}
void VKAPI_CALL vkCmdEndQuery(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query)
{
    static PFN_vkCmdEndQuery function;
    if (!function)
        function = (PFN_vkCmdEndQuery)PortVulkanProcAddress("vkCmdEndQuery");
    function(commandBuffer, queryPool, query);
}
void VKAPI_CALL vkCmdResetQueryPool(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount)
{
    static PFN_vkCmdResetQueryPool function;
    if (!function)
        function = (PFN_vkCmdResetQueryPool)PortVulkanProcAddress("vkCmdResetQueryPool");
    function(commandBuffer, queryPool, firstQuery, queryCount);
}
void VKAPI_CALL vkCmdWriteTimestamp(VkCommandBuffer commandBuffer, VkPipelineStageFlagBits pipelineStage, VkQueryPool queryPool, uint32_t query)
{
    static PFN_vkCmdWriteTimestamp function;
    if (!function)
        function = (PFN_vkCmdWriteTimestamp)PortVulkanProcAddress("vkCmdWriteTimestamp");
    function(commandBuffer, pipelineStage, queryPool, query);
}
void VKAPI_CALL vkCmdCopyQueryPoolResults(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize stride, VkQueryResultFlags flags)
{
    static PFN_vkCmdCopyQueryPoolResults function;
    if (!function)
        function = (PFN_vkCmdCopyQueryPoolResults)PortVulkanProcAddress("vkCmdCopyQueryPoolResults");
    function(commandBuffer, queryPool, firstQuery, queryCount, dstBuffer, dstOffset, stride, flags);
}
void VKAPI_CALL vkCmdExecuteCommands(VkCommandBuffer commandBuffer, uint32_t commandBufferCount, const VkCommandBuffer* pCommandBuffers)
{
    static PFN_vkCmdExecuteCommands function;
    if (!function)
        function = (PFN_vkCmdExecuteCommands)PortVulkanProcAddress("vkCmdExecuteCommands");
    function(commandBuffer, commandBufferCount, pCommandBuffers);
}
VkResult VKAPI_CALL vkCreateEvent(VkDevice device, const VkEventCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkEvent* pEvent)
{
    static PFN_vkCreateEvent function;
    if (!function)
        function = (PFN_vkCreateEvent)PortVulkanProcAddress("vkCreateEvent");
    return function(device, pCreateInfo, pAllocator, pEvent);
}
void VKAPI_CALL vkDestroyEvent(VkDevice device, VkEvent event, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyEvent function;
    if (!function)
        function = (PFN_vkDestroyEvent)PortVulkanProcAddress("vkDestroyEvent");
    function(device, event, pAllocator);
}
VkResult VKAPI_CALL vkGetEventStatus(VkDevice device, VkEvent event)
{
    static PFN_vkGetEventStatus function;
    if (!function)
        function = (PFN_vkGetEventStatus)PortVulkanProcAddress("vkGetEventStatus");
    return function(device, event);
}
VkResult VKAPI_CALL vkSetEvent(VkDevice device, VkEvent event)
{
    static PFN_vkSetEvent function;
    if (!function)
        function = (PFN_vkSetEvent)PortVulkanProcAddress("vkSetEvent");
    return function(device, event);
}
VkResult VKAPI_CALL vkResetEvent(VkDevice device, VkEvent event)
{
    static PFN_vkResetEvent function;
    if (!function)
        function = (PFN_vkResetEvent)PortVulkanProcAddress("vkResetEvent");
    return function(device, event);
}
VkResult VKAPI_CALL vkCreateBufferView(VkDevice device, const VkBufferViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBufferView* pView)
{
    static PFN_vkCreateBufferView function;
    if (!function)
        function = (PFN_vkCreateBufferView)PortVulkanProcAddress("vkCreateBufferView");
    return function(device, pCreateInfo, pAllocator, pView);
}
void VKAPI_CALL vkDestroyBufferView(VkDevice device, VkBufferView bufferView, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyBufferView function;
    if (!function)
        function = (PFN_vkDestroyBufferView)PortVulkanProcAddress("vkDestroyBufferView");
    function(device, bufferView, pAllocator);
}
VkResult VKAPI_CALL vkCreateShaderModule(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderModule* pShaderModule)
{
    static PFN_vkCreateShaderModule function;
    if (!function)
        function = (PFN_vkCreateShaderModule)PortVulkanProcAddress("vkCreateShaderModule");
    return function(device, pCreateInfo, pAllocator, pShaderModule);
}
void VKAPI_CALL vkDestroyShaderModule(VkDevice device, VkShaderModule shaderModule, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyShaderModule function;
    if (!function)
        function = (PFN_vkDestroyShaderModule)PortVulkanProcAddress("vkDestroyShaderModule");
    function(device, shaderModule, pAllocator);
}
VkResult VKAPI_CALL vkCreatePipelineCache(VkDevice device, const VkPipelineCacheCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineCache* pPipelineCache)
{
    static PFN_vkCreatePipelineCache function;
    if (!function)
        function = (PFN_vkCreatePipelineCache)PortVulkanProcAddress("vkCreatePipelineCache");
    return function(device, pCreateInfo, pAllocator, pPipelineCache);
}
void VKAPI_CALL vkDestroyPipelineCache(VkDevice device, VkPipelineCache pipelineCache, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyPipelineCache function;
    if (!function)
        function = (PFN_vkDestroyPipelineCache)PortVulkanProcAddress("vkDestroyPipelineCache");
    function(device, pipelineCache, pAllocator);
}
VkResult VKAPI_CALL vkGetPipelineCacheData(VkDevice device, VkPipelineCache pipelineCache, size_t* pDataSize, void* pData)
{
    static PFN_vkGetPipelineCacheData function;
    if (!function)
        function = (PFN_vkGetPipelineCacheData)PortVulkanProcAddress("vkGetPipelineCacheData");
    return function(device, pipelineCache, pDataSize, pData);
}
VkResult VKAPI_CALL vkMergePipelineCaches(VkDevice device, VkPipelineCache dstCache, uint32_t srcCacheCount, const VkPipelineCache* pSrcCaches)
{
    static PFN_vkMergePipelineCaches function;
    if (!function)
        function = (PFN_vkMergePipelineCaches)PortVulkanProcAddress("vkMergePipelineCaches");
    return function(device, dstCache, srcCacheCount, pSrcCaches);
}
VkResult VKAPI_CALL vkCreateComputePipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkComputePipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines)
{
    static PFN_vkCreateComputePipelines function;
    if (!function)
        function = (PFN_vkCreateComputePipelines)PortVulkanProcAddress("vkCreateComputePipelines");
    return function(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
void VKAPI_CALL vkDestroyPipeline(VkDevice device, VkPipeline pipeline, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyPipeline function;
    if (!function)
        function = (PFN_vkDestroyPipeline)PortVulkanProcAddress("vkDestroyPipeline");
    function(device, pipeline, pAllocator);
}
VkResult VKAPI_CALL vkCreatePipelineLayout(VkDevice device, const VkPipelineLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineLayout* pPipelineLayout)
{
    static PFN_vkCreatePipelineLayout function;
    if (!function)
        function = (PFN_vkCreatePipelineLayout)PortVulkanProcAddress("vkCreatePipelineLayout");
    return function(device, pCreateInfo, pAllocator, pPipelineLayout);
}
void VKAPI_CALL vkDestroyPipelineLayout(VkDevice device, VkPipelineLayout pipelineLayout, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyPipelineLayout function;
    if (!function)
        function = (PFN_vkDestroyPipelineLayout)PortVulkanProcAddress("vkDestroyPipelineLayout");
    function(device, pipelineLayout, pAllocator);
}
VkResult VKAPI_CALL vkCreateSampler(VkDevice device, const VkSamplerCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSampler* pSampler)
{
    static PFN_vkCreateSampler function;
    if (!function)
        function = (PFN_vkCreateSampler)PortVulkanProcAddress("vkCreateSampler");
    return function(device, pCreateInfo, pAllocator, pSampler);
}
void VKAPI_CALL vkDestroySampler(VkDevice device, VkSampler sampler, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroySampler function;
    if (!function)
        function = (PFN_vkDestroySampler)PortVulkanProcAddress("vkDestroySampler");
    function(device, sampler, pAllocator);
}
VkResult VKAPI_CALL vkCreateDescriptorSetLayout(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorSetLayout* pSetLayout)
{
    static PFN_vkCreateDescriptorSetLayout function;
    if (!function)
        function = (PFN_vkCreateDescriptorSetLayout)PortVulkanProcAddress("vkCreateDescriptorSetLayout");
    return function(device, pCreateInfo, pAllocator, pSetLayout);
}
void VKAPI_CALL vkDestroyDescriptorSetLayout(VkDevice device, VkDescriptorSetLayout descriptorSetLayout, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyDescriptorSetLayout function;
    if (!function)
        function = (PFN_vkDestroyDescriptorSetLayout)PortVulkanProcAddress("vkDestroyDescriptorSetLayout");
    function(device, descriptorSetLayout, pAllocator);
}
VkResult VKAPI_CALL vkCreateDescriptorPool(VkDevice device, const VkDescriptorPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorPool* pDescriptorPool)
{
    static PFN_vkCreateDescriptorPool function;
    if (!function)
        function = (PFN_vkCreateDescriptorPool)PortVulkanProcAddress("vkCreateDescriptorPool");
    return function(device, pCreateInfo, pAllocator, pDescriptorPool);
}
void VKAPI_CALL vkDestroyDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyDescriptorPool function;
    if (!function)
        function = (PFN_vkDestroyDescriptorPool)PortVulkanProcAddress("vkDestroyDescriptorPool");
    function(device, descriptorPool, pAllocator);
}
VkResult VKAPI_CALL vkResetDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, VkDescriptorPoolResetFlags flags)
{
    static PFN_vkResetDescriptorPool function;
    if (!function)
        function = (PFN_vkResetDescriptorPool)PortVulkanProcAddress("vkResetDescriptorPool");
    return function(device, descriptorPool, flags);
}
VkResult VKAPI_CALL vkAllocateDescriptorSets(VkDevice device, const VkDescriptorSetAllocateInfo* pAllocateInfo, VkDescriptorSet* pDescriptorSets)
{
    static PFN_vkAllocateDescriptorSets function;
    if (!function)
        function = (PFN_vkAllocateDescriptorSets)PortVulkanProcAddress("vkAllocateDescriptorSets");
    return function(device, pAllocateInfo, pDescriptorSets);
}
VkResult VKAPI_CALL vkFreeDescriptorSets(VkDevice device, VkDescriptorPool descriptorPool, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets)
{
    static PFN_vkFreeDescriptorSets function;
    if (!function)
        function = (PFN_vkFreeDescriptorSets)PortVulkanProcAddress("vkFreeDescriptorSets");
    return function(device, descriptorPool, descriptorSetCount, pDescriptorSets);
}
void VKAPI_CALL vkUpdateDescriptorSets(VkDevice device, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const VkCopyDescriptorSet* pDescriptorCopies)
{
    static PFN_vkUpdateDescriptorSets function;
    if (!function)
        function = (PFN_vkUpdateDescriptorSets)PortVulkanProcAddress("vkUpdateDescriptorSets");
    function(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies);
}
void VKAPI_CALL vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline)
{
    static PFN_vkCmdBindPipeline function;
    if (!function)
        function = (PFN_vkCmdBindPipeline)PortVulkanProcAddress("vkCmdBindPipeline");
    function(commandBuffer, pipelineBindPoint, pipeline);
}
void VKAPI_CALL vkCmdBindDescriptorSets(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets, uint32_t dynamicOffsetCount, const uint32_t* pDynamicOffsets)
{
    static PFN_vkCmdBindDescriptorSets function;
    if (!function)
        function = (PFN_vkCmdBindDescriptorSets)PortVulkanProcAddress("vkCmdBindDescriptorSets");
    function(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, pDescriptorSets, dynamicOffsetCount, pDynamicOffsets);
}
void VKAPI_CALL vkCmdClearColorImage(VkCommandBuffer commandBuffer, VkImage image, VkImageLayout imageLayout, const VkClearColorValue* pColor, uint32_t rangeCount, const VkImageSubresourceRange* pRanges)
{
    static PFN_vkCmdClearColorImage function;
    if (!function)
        function = (PFN_vkCmdClearColorImage)PortVulkanProcAddress("vkCmdClearColorImage");
    function(commandBuffer, image, imageLayout, pColor, rangeCount, pRanges);
}
void VKAPI_CALL vkCmdDispatch(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ)
{
    static PFN_vkCmdDispatch function;
    if (!function)
        function = (PFN_vkCmdDispatch)PortVulkanProcAddress("vkCmdDispatch");
    function(commandBuffer, groupCountX, groupCountY, groupCountZ);
}
void VKAPI_CALL vkCmdDispatchIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset)
{
    static PFN_vkCmdDispatchIndirect function;
    if (!function)
        function = (PFN_vkCmdDispatchIndirect)PortVulkanProcAddress("vkCmdDispatchIndirect");
    function(commandBuffer, buffer, offset);
}
void VKAPI_CALL vkCmdSetEvent(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags stageMask)
{
    static PFN_vkCmdSetEvent function;
    if (!function)
        function = (PFN_vkCmdSetEvent)PortVulkanProcAddress("vkCmdSetEvent");
    function(commandBuffer, event, stageMask);
}
void VKAPI_CALL vkCmdResetEvent(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags stageMask)
{
    static PFN_vkCmdResetEvent function;
    if (!function)
        function = (PFN_vkCmdResetEvent)PortVulkanProcAddress("vkCmdResetEvent");
    function(commandBuffer, event, stageMask);
}
void VKAPI_CALL vkCmdWaitEvents(VkCommandBuffer commandBuffer, uint32_t eventCount, const VkEvent* pEvents, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, uint32_t memoryBarrierCount, const VkMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier* pImageMemoryBarriers)
{
    static PFN_vkCmdWaitEvents function;
    if (!function)
        function = (PFN_vkCmdWaitEvents)PortVulkanProcAddress("vkCmdWaitEvents");
    function(commandBuffer, eventCount, pEvents, srcStageMask, dstStageMask, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers);
}
void VKAPI_CALL vkCmdPushConstants(VkCommandBuffer commandBuffer, VkPipelineLayout layout, VkShaderStageFlags stageFlags, uint32_t offset, uint32_t size, const void* pValues)
{
    static PFN_vkCmdPushConstants function;
    if (!function)
        function = (PFN_vkCmdPushConstants)PortVulkanProcAddress("vkCmdPushConstants");
    function(commandBuffer, layout, stageFlags, offset, size, pValues);
}
VkResult VKAPI_CALL vkCreateGraphicsPipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkGraphicsPipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines)
{
    static PFN_vkCreateGraphicsPipelines function;
    if (!function)
        function = (PFN_vkCreateGraphicsPipelines)PortVulkanProcAddress("vkCreateGraphicsPipelines");
    return function(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VkResult VKAPI_CALL vkCreateFramebuffer(VkDevice device, const VkFramebufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFramebuffer* pFramebuffer)
{
    static PFN_vkCreateFramebuffer function;
    if (!function)
        function = (PFN_vkCreateFramebuffer)PortVulkanProcAddress("vkCreateFramebuffer");
    return function(device, pCreateInfo, pAllocator, pFramebuffer);
}
void VKAPI_CALL vkDestroyFramebuffer(VkDevice device, VkFramebuffer framebuffer, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyFramebuffer function;
    if (!function)
        function = (PFN_vkDestroyFramebuffer)PortVulkanProcAddress("vkDestroyFramebuffer");
    function(device, framebuffer, pAllocator);
}
VkResult VKAPI_CALL vkCreateRenderPass(VkDevice device, const VkRenderPassCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass)
{
    static PFN_vkCreateRenderPass function;
    if (!function)
        function = (PFN_vkCreateRenderPass)PortVulkanProcAddress("vkCreateRenderPass");
    return function(device, pCreateInfo, pAllocator, pRenderPass);
}
void VKAPI_CALL vkDestroyRenderPass(VkDevice device, VkRenderPass renderPass, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyRenderPass function;
    if (!function)
        function = (PFN_vkDestroyRenderPass)PortVulkanProcAddress("vkDestroyRenderPass");
    function(device, renderPass, pAllocator);
}
void VKAPI_CALL vkGetRenderAreaGranularity(VkDevice device, VkRenderPass renderPass, VkExtent2D* pGranularity)
{
    static PFN_vkGetRenderAreaGranularity function;
    if (!function)
        function = (PFN_vkGetRenderAreaGranularity)PortVulkanProcAddress("vkGetRenderAreaGranularity");
    function(device, renderPass, pGranularity);
}
void VKAPI_CALL vkCmdSetViewport(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewport* pViewports)
{
    static PFN_vkCmdSetViewport function;
    if (!function)
        function = (PFN_vkCmdSetViewport)PortVulkanProcAddress("vkCmdSetViewport");
    function(commandBuffer, firstViewport, viewportCount, pViewports);
}
void VKAPI_CALL vkCmdSetScissor(VkCommandBuffer commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const VkRect2D* pScissors)
{
    static PFN_vkCmdSetScissor function;
    if (!function)
        function = (PFN_vkCmdSetScissor)PortVulkanProcAddress("vkCmdSetScissor");
    function(commandBuffer, firstScissor, scissorCount, pScissors);
}
void VKAPI_CALL vkCmdSetLineWidth(VkCommandBuffer commandBuffer, float lineWidth)
{
    static PFN_vkCmdSetLineWidth function;
    if (!function)
        function = (PFN_vkCmdSetLineWidth)PortVulkanProcAddress("vkCmdSetLineWidth");
    function(commandBuffer, lineWidth);
}
void VKAPI_CALL vkCmdSetDepthBias(VkCommandBuffer commandBuffer, float depthBiasConstantFactor, float depthBiasClamp, float depthBiasSlopeFactor)
{
    static PFN_vkCmdSetDepthBias function;
    if (!function)
        function = (PFN_vkCmdSetDepthBias)PortVulkanProcAddress("vkCmdSetDepthBias");
    function(commandBuffer, depthBiasConstantFactor, depthBiasClamp, depthBiasSlopeFactor);
}
void VKAPI_CALL vkCmdSetBlendConstants(VkCommandBuffer commandBuffer, const float blendConstants[4])
{
    static PFN_vkCmdSetBlendConstants function;
    if (!function)
        function = (PFN_vkCmdSetBlendConstants)PortVulkanProcAddress("vkCmdSetBlendConstants");
    function(commandBuffer, blendConstants);
}
void VKAPI_CALL vkCmdSetDepthBounds(VkCommandBuffer commandBuffer, float minDepthBounds, float maxDepthBounds)
{
    static PFN_vkCmdSetDepthBounds function;
    if (!function)
        function = (PFN_vkCmdSetDepthBounds)PortVulkanProcAddress("vkCmdSetDepthBounds");
    function(commandBuffer, minDepthBounds, maxDepthBounds);
}
void VKAPI_CALL vkCmdSetStencilCompareMask(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t compareMask)
{
    static PFN_vkCmdSetStencilCompareMask function;
    if (!function)
        function = (PFN_vkCmdSetStencilCompareMask)PortVulkanProcAddress("vkCmdSetStencilCompareMask");
    function(commandBuffer, faceMask, compareMask);
}
void VKAPI_CALL vkCmdSetStencilWriteMask(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t writeMask)
{
    static PFN_vkCmdSetStencilWriteMask function;
    if (!function)
        function = (PFN_vkCmdSetStencilWriteMask)PortVulkanProcAddress("vkCmdSetStencilWriteMask");
    function(commandBuffer, faceMask, writeMask);
}
void VKAPI_CALL vkCmdSetStencilReference(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t reference)
{
    static PFN_vkCmdSetStencilReference function;
    if (!function)
        function = (PFN_vkCmdSetStencilReference)PortVulkanProcAddress("vkCmdSetStencilReference");
    function(commandBuffer, faceMask, reference);
}
void VKAPI_CALL vkCmdBindIndexBuffer(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkIndexType indexType)
{
    static PFN_vkCmdBindIndexBuffer function;
    if (!function)
        function = (PFN_vkCmdBindIndexBuffer)PortVulkanProcAddress("vkCmdBindIndexBuffer");
    function(commandBuffer, buffer, offset, indexType);
}
void VKAPI_CALL vkCmdBindVertexBuffers(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets)
{
    static PFN_vkCmdBindVertexBuffers function;
    if (!function)
        function = (PFN_vkCmdBindVertexBuffers)PortVulkanProcAddress("vkCmdBindVertexBuffers");
    function(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets);
}
void VKAPI_CALL vkCmdDraw(VkCommandBuffer commandBuffer, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance)
{
    static PFN_vkCmdDraw function;
    if (!function)
        function = (PFN_vkCmdDraw)PortVulkanProcAddress("vkCmdDraw");
    function(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance);
}
void VKAPI_CALL vkCmdDrawIndexed(VkCommandBuffer commandBuffer, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance)
{
    static PFN_vkCmdDrawIndexed function;
    if (!function)
        function = (PFN_vkCmdDrawIndexed)PortVulkanProcAddress("vkCmdDrawIndexed");
    function(commandBuffer, indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
}
void VKAPI_CALL vkCmdDrawIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride)
{
    static PFN_vkCmdDrawIndirect function;
    if (!function)
        function = (PFN_vkCmdDrawIndirect)PortVulkanProcAddress("vkCmdDrawIndirect");
    function(commandBuffer, buffer, offset, drawCount, stride);
}
void VKAPI_CALL vkCmdDrawIndexedIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride)
{
    static PFN_vkCmdDrawIndexedIndirect function;
    if (!function)
        function = (PFN_vkCmdDrawIndexedIndirect)PortVulkanProcAddress("vkCmdDrawIndexedIndirect");
    function(commandBuffer, buffer, offset, drawCount, stride);
}
void VKAPI_CALL vkCmdBlitImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageBlit* pRegions, VkFilter filter)
{
    static PFN_vkCmdBlitImage function;
    if (!function)
        function = (PFN_vkCmdBlitImage)PortVulkanProcAddress("vkCmdBlitImage");
    function(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions, filter);
}
void VKAPI_CALL vkCmdClearDepthStencilImage(VkCommandBuffer commandBuffer, VkImage image, VkImageLayout imageLayout, const VkClearDepthStencilValue* pDepthStencil, uint32_t rangeCount, const VkImageSubresourceRange* pRanges)
{
    static PFN_vkCmdClearDepthStencilImage function;
    if (!function)
        function = (PFN_vkCmdClearDepthStencilImage)PortVulkanProcAddress("vkCmdClearDepthStencilImage");
    function(commandBuffer, image, imageLayout, pDepthStencil, rangeCount, pRanges);
}
void VKAPI_CALL vkCmdClearAttachments(VkCommandBuffer commandBuffer, uint32_t attachmentCount, const VkClearAttachment* pAttachments, uint32_t rectCount, const VkClearRect* pRects)
{
    static PFN_vkCmdClearAttachments function;
    if (!function)
        function = (PFN_vkCmdClearAttachments)PortVulkanProcAddress("vkCmdClearAttachments");
    function(commandBuffer, attachmentCount, pAttachments, rectCount, pRects);
}
void VKAPI_CALL vkCmdResolveImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageResolve* pRegions)
{
    static PFN_vkCmdResolveImage function;
    if (!function)
        function = (PFN_vkCmdResolveImage)PortVulkanProcAddress("vkCmdResolveImage");
    function(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions);
}
void VKAPI_CALL vkCmdBeginRenderPass(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, VkSubpassContents contents)
{
    static PFN_vkCmdBeginRenderPass function;
    if (!function)
        function = (PFN_vkCmdBeginRenderPass)PortVulkanProcAddress("vkCmdBeginRenderPass");
    function(commandBuffer, pRenderPassBegin, contents);
}
void VKAPI_CALL vkCmdNextSubpass(VkCommandBuffer commandBuffer, VkSubpassContents contents)
{
    static PFN_vkCmdNextSubpass function;
    if (!function)
        function = (PFN_vkCmdNextSubpass)PortVulkanProcAddress("vkCmdNextSubpass");
    function(commandBuffer, contents);
}
void VKAPI_CALL vkCmdEndRenderPass(VkCommandBuffer commandBuffer)
{
    static PFN_vkCmdEndRenderPass function;
    if (!function)
        function = (PFN_vkCmdEndRenderPass)PortVulkanProcAddress("vkCmdEndRenderPass");
    function(commandBuffer);
}
VkResult VKAPI_CALL vkEnumerateInstanceVersion(uint32_t* pApiVersion)
{
    static PFN_vkEnumerateInstanceVersion function;
    if (!function)
        function = (PFN_vkEnumerateInstanceVersion)PortVulkanProcAddress("vkEnumerateInstanceVersion");
    return function(pApiVersion);
}
VkResult VKAPI_CALL vkBindBufferMemory2(VkDevice device, uint32_t bindInfoCount, const VkBindBufferMemoryInfo* pBindInfos)
{
    static PFN_vkBindBufferMemory2 function;
    if (!function)
        function = (PFN_vkBindBufferMemory2)PortVulkanProcAddress("vkBindBufferMemory2");
    return function(device, bindInfoCount, pBindInfos);
}
VkResult VKAPI_CALL vkBindImageMemory2(VkDevice device, uint32_t bindInfoCount, const VkBindImageMemoryInfo* pBindInfos)
{
    static PFN_vkBindImageMemory2 function;
    if (!function)
        function = (PFN_vkBindImageMemory2)PortVulkanProcAddress("vkBindImageMemory2");
    return function(device, bindInfoCount, pBindInfos);
}
void VKAPI_CALL vkGetDeviceGroupPeerMemoryFeatures(VkDevice device, uint32_t heapIndex, uint32_t localDeviceIndex, uint32_t remoteDeviceIndex, VkPeerMemoryFeatureFlags* pPeerMemoryFeatures)
{
    static PFN_vkGetDeviceGroupPeerMemoryFeatures function;
    if (!function)
        function = (PFN_vkGetDeviceGroupPeerMemoryFeatures)PortVulkanProcAddress("vkGetDeviceGroupPeerMemoryFeatures");
    function(device, heapIndex, localDeviceIndex, remoteDeviceIndex, pPeerMemoryFeatures);
}
void VKAPI_CALL vkCmdSetDeviceMask(VkCommandBuffer commandBuffer, uint32_t deviceMask)
{
    static PFN_vkCmdSetDeviceMask function;
    if (!function)
        function = (PFN_vkCmdSetDeviceMask)PortVulkanProcAddress("vkCmdSetDeviceMask");
    function(commandBuffer, deviceMask);
}
VkResult VKAPI_CALL vkEnumeratePhysicalDeviceGroups(VkInstance instance, uint32_t* pPhysicalDeviceGroupCount, VkPhysicalDeviceGroupProperties* pPhysicalDeviceGroupProperties)
{
    static PFN_vkEnumeratePhysicalDeviceGroups function;
    if (!function)
        function = (PFN_vkEnumeratePhysicalDeviceGroups)PortVulkanProcAddress("vkEnumeratePhysicalDeviceGroups");
    return function(instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties);
}
void VKAPI_CALL vkGetImageMemoryRequirements2(VkDevice device, const VkImageMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetImageMemoryRequirements2 function;
    if (!function)
        function = (PFN_vkGetImageMemoryRequirements2)PortVulkanProcAddress("vkGetImageMemoryRequirements2");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkGetBufferMemoryRequirements2(VkDevice device, const VkBufferMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetBufferMemoryRequirements2 function;
    if (!function)
        function = (PFN_vkGetBufferMemoryRequirements2)PortVulkanProcAddress("vkGetBufferMemoryRequirements2");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkGetImageSparseMemoryRequirements2(VkDevice device, const VkImageSparseMemoryRequirementsInfo2* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements)
{
    static PFN_vkGetImageSparseMemoryRequirements2 function;
    if (!function)
        function = (PFN_vkGetImageSparseMemoryRequirements2)PortVulkanProcAddress("vkGetImageSparseMemoryRequirements2");
    function(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
void VKAPI_CALL vkGetPhysicalDeviceFeatures2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures2* pFeatures)
{
    static PFN_vkGetPhysicalDeviceFeatures2 function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceFeatures2)PortVulkanProcAddress("vkGetPhysicalDeviceFeatures2");
    function(physicalDevice, pFeatures);
}
void VKAPI_CALL vkGetPhysicalDeviceProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties2* pProperties)
{
    static PFN_vkGetPhysicalDeviceProperties2 function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceProperties2)PortVulkanProcAddress("vkGetPhysicalDeviceProperties2");
    function(physicalDevice, pProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceFormatProperties2(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties2* pFormatProperties)
{
    static PFN_vkGetPhysicalDeviceFormatProperties2 function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceFormatProperties2)PortVulkanProcAddress("vkGetPhysicalDeviceFormatProperties2");
    function(physicalDevice, format, pFormatProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceImageFormatProperties2(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceImageFormatInfo2* pImageFormatInfo, VkImageFormatProperties2* pImageFormatProperties)
{
    static PFN_vkGetPhysicalDeviceImageFormatProperties2 function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceImageFormatProperties2)PortVulkanProcAddress("vkGetPhysicalDeviceImageFormatProperties2");
    return function(physicalDevice, pImageFormatInfo, pImageFormatProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties2(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties2* pQueueFamilyProperties)
{
    static PFN_vkGetPhysicalDeviceQueueFamilyProperties2 function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceQueueFamilyProperties2)PortVulkanProcAddress("vkGetPhysicalDeviceQueueFamilyProperties2");
    function(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties2* pMemoryProperties)
{
    static PFN_vkGetPhysicalDeviceMemoryProperties2 function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceMemoryProperties2)PortVulkanProcAddress("vkGetPhysicalDeviceMemoryProperties2");
    function(physicalDevice, pMemoryProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceSparseImageFormatProperties2(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSparseImageFormatInfo2* pFormatInfo, uint32_t* pPropertyCount, VkSparseImageFormatProperties2* pProperties)
{
    static PFN_vkGetPhysicalDeviceSparseImageFormatProperties2 function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSparseImageFormatProperties2)PortVulkanProcAddress("vkGetPhysicalDeviceSparseImageFormatProperties2");
    function(physicalDevice, pFormatInfo, pPropertyCount, pProperties);
}
void VKAPI_CALL vkTrimCommandPool(VkDevice device, VkCommandPool commandPool, VkCommandPoolTrimFlags flags)
{
    static PFN_vkTrimCommandPool function;
    if (!function)
        function = (PFN_vkTrimCommandPool)PortVulkanProcAddress("vkTrimCommandPool");
    function(device, commandPool, flags);
}
void VKAPI_CALL vkGetDeviceQueue2(VkDevice device, const VkDeviceQueueInfo2* pQueueInfo, VkQueue* pQueue)
{
    static PFN_vkGetDeviceQueue2 function;
    if (!function)
        function = (PFN_vkGetDeviceQueue2)PortVulkanProcAddress("vkGetDeviceQueue2");
    function(device, pQueueInfo, pQueue);
}
void VKAPI_CALL vkGetPhysicalDeviceExternalBufferProperties(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalBufferInfo* pExternalBufferInfo, VkExternalBufferProperties* pExternalBufferProperties)
{
    static PFN_vkGetPhysicalDeviceExternalBufferProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceExternalBufferProperties)PortVulkanProcAddress("vkGetPhysicalDeviceExternalBufferProperties");
    function(physicalDevice, pExternalBufferInfo, pExternalBufferProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceExternalFenceProperties(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalFenceInfo* pExternalFenceInfo, VkExternalFenceProperties* pExternalFenceProperties)
{
    static PFN_vkGetPhysicalDeviceExternalFenceProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceExternalFenceProperties)PortVulkanProcAddress("vkGetPhysicalDeviceExternalFenceProperties");
    function(physicalDevice, pExternalFenceInfo, pExternalFenceProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceExternalSemaphoreProperties(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalSemaphoreInfo* pExternalSemaphoreInfo, VkExternalSemaphoreProperties* pExternalSemaphoreProperties)
{
    static PFN_vkGetPhysicalDeviceExternalSemaphoreProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceExternalSemaphoreProperties)PortVulkanProcAddress("vkGetPhysicalDeviceExternalSemaphoreProperties");
    function(physicalDevice, pExternalSemaphoreInfo, pExternalSemaphoreProperties);
}
void VKAPI_CALL vkCmdDispatchBase(VkCommandBuffer commandBuffer, uint32_t baseGroupX, uint32_t baseGroupY, uint32_t baseGroupZ, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ)
{
    static PFN_vkCmdDispatchBase function;
    if (!function)
        function = (PFN_vkCmdDispatchBase)PortVulkanProcAddress("vkCmdDispatchBase");
    function(commandBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ);
}
VkResult VKAPI_CALL vkCreateDescriptorUpdateTemplate(VkDevice device, const VkDescriptorUpdateTemplateCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorUpdateTemplate* pDescriptorUpdateTemplate)
{
    static PFN_vkCreateDescriptorUpdateTemplate function;
    if (!function)
        function = (PFN_vkCreateDescriptorUpdateTemplate)PortVulkanProcAddress("vkCreateDescriptorUpdateTemplate");
    return function(device, pCreateInfo, pAllocator, pDescriptorUpdateTemplate);
}
void VKAPI_CALL vkDestroyDescriptorUpdateTemplate(VkDevice device, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyDescriptorUpdateTemplate function;
    if (!function)
        function = (PFN_vkDestroyDescriptorUpdateTemplate)PortVulkanProcAddress("vkDestroyDescriptorUpdateTemplate");
    function(device, descriptorUpdateTemplate, pAllocator);
}
void VKAPI_CALL vkUpdateDescriptorSetWithTemplate(VkDevice device, VkDescriptorSet descriptorSet, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const void* pData)
{
    static PFN_vkUpdateDescriptorSetWithTemplate function;
    if (!function)
        function = (PFN_vkUpdateDescriptorSetWithTemplate)PortVulkanProcAddress("vkUpdateDescriptorSetWithTemplate");
    function(device, descriptorSet, descriptorUpdateTemplate, pData);
}
void VKAPI_CALL vkGetDescriptorSetLayoutSupport(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, VkDescriptorSetLayoutSupport* pSupport)
{
    static PFN_vkGetDescriptorSetLayoutSupport function;
    if (!function)
        function = (PFN_vkGetDescriptorSetLayoutSupport)PortVulkanProcAddress("vkGetDescriptorSetLayoutSupport");
    function(device, pCreateInfo, pSupport);
}
VkResult VKAPI_CALL vkCreateSamplerYcbcrConversion(VkDevice device, const VkSamplerYcbcrConversionCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSamplerYcbcrConversion* pYcbcrConversion)
{
    static PFN_vkCreateSamplerYcbcrConversion function;
    if (!function)
        function = (PFN_vkCreateSamplerYcbcrConversion)PortVulkanProcAddress("vkCreateSamplerYcbcrConversion");
    return function(device, pCreateInfo, pAllocator, pYcbcrConversion);
}
void VKAPI_CALL vkDestroySamplerYcbcrConversion(VkDevice device, VkSamplerYcbcrConversion ycbcrConversion, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroySamplerYcbcrConversion function;
    if (!function)
        function = (PFN_vkDestroySamplerYcbcrConversion)PortVulkanProcAddress("vkDestroySamplerYcbcrConversion");
    function(device, ycbcrConversion, pAllocator);
}
void VKAPI_CALL vkResetQueryPool(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount)
{
    static PFN_vkResetQueryPool function;
    if (!function)
        function = (PFN_vkResetQueryPool)PortVulkanProcAddress("vkResetQueryPool");
    function(device, queryPool, firstQuery, queryCount);
}
VkResult VKAPI_CALL vkGetSemaphoreCounterValue(VkDevice device, VkSemaphore semaphore, uint64_t* pValue)
{
    static PFN_vkGetSemaphoreCounterValue function;
    if (!function)
        function = (PFN_vkGetSemaphoreCounterValue)PortVulkanProcAddress("vkGetSemaphoreCounterValue");
    return function(device, semaphore, pValue);
}
VkResult VKAPI_CALL vkWaitSemaphores(VkDevice device, const VkSemaphoreWaitInfo* pWaitInfo, uint64_t timeout)
{
    static PFN_vkWaitSemaphores function;
    if (!function)
        function = (PFN_vkWaitSemaphores)PortVulkanProcAddress("vkWaitSemaphores");
    return function(device, pWaitInfo, timeout);
}
VkResult VKAPI_CALL vkSignalSemaphore(VkDevice device, const VkSemaphoreSignalInfo* pSignalInfo)
{
    static PFN_vkSignalSemaphore function;
    if (!function)
        function = (PFN_vkSignalSemaphore)PortVulkanProcAddress("vkSignalSemaphore");
    return function(device, pSignalInfo);
}
VkDeviceAddress VKAPI_CALL vkGetBufferDeviceAddress(VkDevice device, const VkBufferDeviceAddressInfo* pInfo)
{
    static PFN_vkGetBufferDeviceAddress function;
    if (!function)
        function = (PFN_vkGetBufferDeviceAddress)PortVulkanProcAddress("vkGetBufferDeviceAddress");
    return function(device, pInfo);
}
uint64_t VKAPI_CALL vkGetBufferOpaqueCaptureAddress(VkDevice device, const VkBufferDeviceAddressInfo* pInfo)
{
    static PFN_vkGetBufferOpaqueCaptureAddress function;
    if (!function)
        function = (PFN_vkGetBufferOpaqueCaptureAddress)PortVulkanProcAddress("vkGetBufferOpaqueCaptureAddress");
    return function(device, pInfo);
}
uint64_t VKAPI_CALL vkGetDeviceMemoryOpaqueCaptureAddress(VkDevice device, const VkDeviceMemoryOpaqueCaptureAddressInfo* pInfo)
{
    static PFN_vkGetDeviceMemoryOpaqueCaptureAddress function;
    if (!function)
        function = (PFN_vkGetDeviceMemoryOpaqueCaptureAddress)PortVulkanProcAddress("vkGetDeviceMemoryOpaqueCaptureAddress");
    return function(device, pInfo);
}
void VKAPI_CALL vkCmdDrawIndirectCount(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride)
{
    static PFN_vkCmdDrawIndirectCount function;
    if (!function)
        function = (PFN_vkCmdDrawIndirectCount)PortVulkanProcAddress("vkCmdDrawIndirectCount");
    function(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
void VKAPI_CALL vkCmdDrawIndexedIndirectCount(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride)
{
    static PFN_vkCmdDrawIndexedIndirectCount function;
    if (!function)
        function = (PFN_vkCmdDrawIndexedIndirectCount)PortVulkanProcAddress("vkCmdDrawIndexedIndirectCount");
    function(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VkResult VKAPI_CALL vkCreateRenderPass2(VkDevice device, const VkRenderPassCreateInfo2* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass)
{
    static PFN_vkCreateRenderPass2 function;
    if (!function)
        function = (PFN_vkCreateRenderPass2)PortVulkanProcAddress("vkCreateRenderPass2");
    return function(device, pCreateInfo, pAllocator, pRenderPass);
}
void VKAPI_CALL vkCmdBeginRenderPass2(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, const VkSubpassBeginInfo* pSubpassBeginInfo)
{
    static PFN_vkCmdBeginRenderPass2 function;
    if (!function)
        function = (PFN_vkCmdBeginRenderPass2)PortVulkanProcAddress("vkCmdBeginRenderPass2");
    function(commandBuffer, pRenderPassBegin, pSubpassBeginInfo);
}
void VKAPI_CALL vkCmdNextSubpass2(VkCommandBuffer commandBuffer, const VkSubpassBeginInfo* pSubpassBeginInfo, const VkSubpassEndInfo* pSubpassEndInfo)
{
    static PFN_vkCmdNextSubpass2 function;
    if (!function)
        function = (PFN_vkCmdNextSubpass2)PortVulkanProcAddress("vkCmdNextSubpass2");
    function(commandBuffer, pSubpassBeginInfo, pSubpassEndInfo);
}
void VKAPI_CALL vkCmdEndRenderPass2(VkCommandBuffer commandBuffer, const VkSubpassEndInfo* pSubpassEndInfo)
{
    static PFN_vkCmdEndRenderPass2 function;
    if (!function)
        function = (PFN_vkCmdEndRenderPass2)PortVulkanProcAddress("vkCmdEndRenderPass2");
    function(commandBuffer, pSubpassEndInfo);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceToolProperties(VkPhysicalDevice physicalDevice, uint32_t* pToolCount, VkPhysicalDeviceToolProperties* pToolProperties)
{
    static PFN_vkGetPhysicalDeviceToolProperties function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceToolProperties)PortVulkanProcAddress("vkGetPhysicalDeviceToolProperties");
    return function(physicalDevice, pToolCount, pToolProperties);
}
VkResult VKAPI_CALL vkCreatePrivateDataSlot(VkDevice device, const VkPrivateDataSlotCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPrivateDataSlot* pPrivateDataSlot)
{
    static PFN_vkCreatePrivateDataSlot function;
    if (!function)
        function = (PFN_vkCreatePrivateDataSlot)PortVulkanProcAddress("vkCreatePrivateDataSlot");
    return function(device, pCreateInfo, pAllocator, pPrivateDataSlot);
}
void VKAPI_CALL vkDestroyPrivateDataSlot(VkDevice device, VkPrivateDataSlot privateDataSlot, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyPrivateDataSlot function;
    if (!function)
        function = (PFN_vkDestroyPrivateDataSlot)PortVulkanProcAddress("vkDestroyPrivateDataSlot");
    function(device, privateDataSlot, pAllocator);
}
VkResult VKAPI_CALL vkSetPrivateData(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t data)
{
    static PFN_vkSetPrivateData function;
    if (!function)
        function = (PFN_vkSetPrivateData)PortVulkanProcAddress("vkSetPrivateData");
    return function(device, objectType, objectHandle, privateDataSlot, data);
}
void VKAPI_CALL vkGetPrivateData(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t* pData)
{
    static PFN_vkGetPrivateData function;
    if (!function)
        function = (PFN_vkGetPrivateData)PortVulkanProcAddress("vkGetPrivateData");
    function(device, objectType, objectHandle, privateDataSlot, pData);
}
void VKAPI_CALL vkCmdPipelineBarrier2(VkCommandBuffer commandBuffer, const VkDependencyInfo* pDependencyInfo)
{
    static PFN_vkCmdPipelineBarrier2 function;
    if (!function)
        function = (PFN_vkCmdPipelineBarrier2)PortVulkanProcAddress("vkCmdPipelineBarrier2");
    function(commandBuffer, pDependencyInfo);
}
void VKAPI_CALL vkCmdWriteTimestamp2(VkCommandBuffer commandBuffer, VkPipelineStageFlags2 stage, VkQueryPool queryPool, uint32_t query)
{
    static PFN_vkCmdWriteTimestamp2 function;
    if (!function)
        function = (PFN_vkCmdWriteTimestamp2)PortVulkanProcAddress("vkCmdWriteTimestamp2");
    function(commandBuffer, stage, queryPool, query);
}
VkResult VKAPI_CALL vkQueueSubmit2(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2* pSubmits, VkFence fence)
{
    static PFN_vkQueueSubmit2 function;
    if (!function)
        function = (PFN_vkQueueSubmit2)PortVulkanProcAddress("vkQueueSubmit2");
    return function(queue, submitCount, pSubmits, fence);
}
void VKAPI_CALL vkCmdCopyBuffer2(VkCommandBuffer commandBuffer, const VkCopyBufferInfo2* pCopyBufferInfo)
{
    static PFN_vkCmdCopyBuffer2 function;
    if (!function)
        function = (PFN_vkCmdCopyBuffer2)PortVulkanProcAddress("vkCmdCopyBuffer2");
    function(commandBuffer, pCopyBufferInfo);
}
void VKAPI_CALL vkCmdCopyImage2(VkCommandBuffer commandBuffer, const VkCopyImageInfo2* pCopyImageInfo)
{
    static PFN_vkCmdCopyImage2 function;
    if (!function)
        function = (PFN_vkCmdCopyImage2)PortVulkanProcAddress("vkCmdCopyImage2");
    function(commandBuffer, pCopyImageInfo);
}
void VKAPI_CALL vkCmdCopyBufferToImage2(VkCommandBuffer commandBuffer, const VkCopyBufferToImageInfo2* pCopyBufferToImageInfo)
{
    static PFN_vkCmdCopyBufferToImage2 function;
    if (!function)
        function = (PFN_vkCmdCopyBufferToImage2)PortVulkanProcAddress("vkCmdCopyBufferToImage2");
    function(commandBuffer, pCopyBufferToImageInfo);
}
void VKAPI_CALL vkCmdCopyImageToBuffer2(VkCommandBuffer commandBuffer, const VkCopyImageToBufferInfo2* pCopyImageToBufferInfo)
{
    static PFN_vkCmdCopyImageToBuffer2 function;
    if (!function)
        function = (PFN_vkCmdCopyImageToBuffer2)PortVulkanProcAddress("vkCmdCopyImageToBuffer2");
    function(commandBuffer, pCopyImageToBufferInfo);
}
void VKAPI_CALL vkGetDeviceBufferMemoryRequirements(VkDevice device, const VkDeviceBufferMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetDeviceBufferMemoryRequirements function;
    if (!function)
        function = (PFN_vkGetDeviceBufferMemoryRequirements)PortVulkanProcAddress("vkGetDeviceBufferMemoryRequirements");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkGetDeviceImageMemoryRequirements(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetDeviceImageMemoryRequirements function;
    if (!function)
        function = (PFN_vkGetDeviceImageMemoryRequirements)PortVulkanProcAddress("vkGetDeviceImageMemoryRequirements");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkGetDeviceImageSparseMemoryRequirements(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements)
{
    static PFN_vkGetDeviceImageSparseMemoryRequirements function;
    if (!function)
        function = (PFN_vkGetDeviceImageSparseMemoryRequirements)PortVulkanProcAddress("vkGetDeviceImageSparseMemoryRequirements");
    function(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
void VKAPI_CALL vkCmdSetEvent2(VkCommandBuffer commandBuffer, VkEvent event, const VkDependencyInfo* pDependencyInfo)
{
    static PFN_vkCmdSetEvent2 function;
    if (!function)
        function = (PFN_vkCmdSetEvent2)PortVulkanProcAddress("vkCmdSetEvent2");
    function(commandBuffer, event, pDependencyInfo);
}
void VKAPI_CALL vkCmdResetEvent2(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags2 stageMask)
{
    static PFN_vkCmdResetEvent2 function;
    if (!function)
        function = (PFN_vkCmdResetEvent2)PortVulkanProcAddress("vkCmdResetEvent2");
    function(commandBuffer, event, stageMask);
}
void VKAPI_CALL vkCmdWaitEvents2(VkCommandBuffer commandBuffer, uint32_t eventCount, const VkEvent* pEvents, const VkDependencyInfo* pDependencyInfos)
{
    static PFN_vkCmdWaitEvents2 function;
    if (!function)
        function = (PFN_vkCmdWaitEvents2)PortVulkanProcAddress("vkCmdWaitEvents2");
    function(commandBuffer, eventCount, pEvents, pDependencyInfos);
}
void VKAPI_CALL vkCmdBlitImage2(VkCommandBuffer commandBuffer, const VkBlitImageInfo2* pBlitImageInfo)
{
    static PFN_vkCmdBlitImage2 function;
    if (!function)
        function = (PFN_vkCmdBlitImage2)PortVulkanProcAddress("vkCmdBlitImage2");
    function(commandBuffer, pBlitImageInfo);
}
void VKAPI_CALL vkCmdResolveImage2(VkCommandBuffer commandBuffer, const VkResolveImageInfo2* pResolveImageInfo)
{
    static PFN_vkCmdResolveImage2 function;
    if (!function)
        function = (PFN_vkCmdResolveImage2)PortVulkanProcAddress("vkCmdResolveImage2");
    function(commandBuffer, pResolveImageInfo);
}
void VKAPI_CALL vkCmdBeginRendering(VkCommandBuffer commandBuffer, const VkRenderingInfo* pRenderingInfo)
{
    static PFN_vkCmdBeginRendering function;
    if (!function)
        function = (PFN_vkCmdBeginRendering)PortVulkanProcAddress("vkCmdBeginRendering");
    function(commandBuffer, pRenderingInfo);
}
void VKAPI_CALL vkCmdEndRendering(VkCommandBuffer commandBuffer)
{
    static PFN_vkCmdEndRendering function;
    if (!function)
        function = (PFN_vkCmdEndRendering)PortVulkanProcAddress("vkCmdEndRendering");
    function(commandBuffer);
}
void VKAPI_CALL vkCmdSetCullMode(VkCommandBuffer commandBuffer, VkCullModeFlags cullMode)
{
    static PFN_vkCmdSetCullMode function;
    if (!function)
        function = (PFN_vkCmdSetCullMode)PortVulkanProcAddress("vkCmdSetCullMode");
    function(commandBuffer, cullMode);
}
void VKAPI_CALL vkCmdSetFrontFace(VkCommandBuffer commandBuffer, VkFrontFace frontFace)
{
    static PFN_vkCmdSetFrontFace function;
    if (!function)
        function = (PFN_vkCmdSetFrontFace)PortVulkanProcAddress("vkCmdSetFrontFace");
    function(commandBuffer, frontFace);
}
void VKAPI_CALL vkCmdSetPrimitiveTopology(VkCommandBuffer commandBuffer, VkPrimitiveTopology primitiveTopology)
{
    static PFN_vkCmdSetPrimitiveTopology function;
    if (!function)
        function = (PFN_vkCmdSetPrimitiveTopology)PortVulkanProcAddress("vkCmdSetPrimitiveTopology");
    function(commandBuffer, primitiveTopology);
}
void VKAPI_CALL vkCmdSetViewportWithCount(VkCommandBuffer commandBuffer, uint32_t viewportCount, const VkViewport* pViewports)
{
    static PFN_vkCmdSetViewportWithCount function;
    if (!function)
        function = (PFN_vkCmdSetViewportWithCount)PortVulkanProcAddress("vkCmdSetViewportWithCount");
    function(commandBuffer, viewportCount, pViewports);
}
void VKAPI_CALL vkCmdSetScissorWithCount(VkCommandBuffer commandBuffer, uint32_t scissorCount, const VkRect2D* pScissors)
{
    static PFN_vkCmdSetScissorWithCount function;
    if (!function)
        function = (PFN_vkCmdSetScissorWithCount)PortVulkanProcAddress("vkCmdSetScissorWithCount");
    function(commandBuffer, scissorCount, pScissors);
}
void VKAPI_CALL vkCmdBindVertexBuffers2(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets, const VkDeviceSize* pSizes, const VkDeviceSize* pStrides)
{
    static PFN_vkCmdBindVertexBuffers2 function;
    if (!function)
        function = (PFN_vkCmdBindVertexBuffers2)PortVulkanProcAddress("vkCmdBindVertexBuffers2");
    function(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes, pStrides);
}
void VKAPI_CALL vkCmdSetDepthTestEnable(VkCommandBuffer commandBuffer, VkBool32 depthTestEnable)
{
    static PFN_vkCmdSetDepthTestEnable function;
    if (!function)
        function = (PFN_vkCmdSetDepthTestEnable)PortVulkanProcAddress("vkCmdSetDepthTestEnable");
    function(commandBuffer, depthTestEnable);
}
void VKAPI_CALL vkCmdSetDepthWriteEnable(VkCommandBuffer commandBuffer, VkBool32 depthWriteEnable)
{
    static PFN_vkCmdSetDepthWriteEnable function;
    if (!function)
        function = (PFN_vkCmdSetDepthWriteEnable)PortVulkanProcAddress("vkCmdSetDepthWriteEnable");
    function(commandBuffer, depthWriteEnable);
}
void VKAPI_CALL vkCmdSetDepthCompareOp(VkCommandBuffer commandBuffer, VkCompareOp depthCompareOp)
{
    static PFN_vkCmdSetDepthCompareOp function;
    if (!function)
        function = (PFN_vkCmdSetDepthCompareOp)PortVulkanProcAddress("vkCmdSetDepthCompareOp");
    function(commandBuffer, depthCompareOp);
}
void VKAPI_CALL vkCmdSetDepthBoundsTestEnable(VkCommandBuffer commandBuffer, VkBool32 depthBoundsTestEnable)
{
    static PFN_vkCmdSetDepthBoundsTestEnable function;
    if (!function)
        function = (PFN_vkCmdSetDepthBoundsTestEnable)PortVulkanProcAddress("vkCmdSetDepthBoundsTestEnable");
    function(commandBuffer, depthBoundsTestEnable);
}
void VKAPI_CALL vkCmdSetStencilTestEnable(VkCommandBuffer commandBuffer, VkBool32 stencilTestEnable)
{
    static PFN_vkCmdSetStencilTestEnable function;
    if (!function)
        function = (PFN_vkCmdSetStencilTestEnable)PortVulkanProcAddress("vkCmdSetStencilTestEnable");
    function(commandBuffer, stencilTestEnable);
}
void VKAPI_CALL vkCmdSetStencilOp(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, VkStencilOp failOp, VkStencilOp passOp, VkStencilOp depthFailOp, VkCompareOp compareOp)
{
    static PFN_vkCmdSetStencilOp function;
    if (!function)
        function = (PFN_vkCmdSetStencilOp)PortVulkanProcAddress("vkCmdSetStencilOp");
    function(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp);
}
void VKAPI_CALL vkCmdSetRasterizerDiscardEnable(VkCommandBuffer commandBuffer, VkBool32 rasterizerDiscardEnable)
{
    static PFN_vkCmdSetRasterizerDiscardEnable function;
    if (!function)
        function = (PFN_vkCmdSetRasterizerDiscardEnable)PortVulkanProcAddress("vkCmdSetRasterizerDiscardEnable");
    function(commandBuffer, rasterizerDiscardEnable);
}
void VKAPI_CALL vkCmdSetDepthBiasEnable(VkCommandBuffer commandBuffer, VkBool32 depthBiasEnable)
{
    static PFN_vkCmdSetDepthBiasEnable function;
    if (!function)
        function = (PFN_vkCmdSetDepthBiasEnable)PortVulkanProcAddress("vkCmdSetDepthBiasEnable");
    function(commandBuffer, depthBiasEnable);
}
void VKAPI_CALL vkCmdSetPrimitiveRestartEnable(VkCommandBuffer commandBuffer, VkBool32 primitiveRestartEnable)
{
    static PFN_vkCmdSetPrimitiveRestartEnable function;
    if (!function)
        function = (PFN_vkCmdSetPrimitiveRestartEnable)PortVulkanProcAddress("vkCmdSetPrimitiveRestartEnable");
    function(commandBuffer, primitiveRestartEnable);
}
VkResult VKAPI_CALL vkMapMemory2(VkDevice device, const VkMemoryMapInfo* pMemoryMapInfo, void** ppData)
{
    static PFN_vkMapMemory2 function;
    if (!function)
        function = (PFN_vkMapMemory2)PortVulkanProcAddress("vkMapMemory2");
    return function(device, pMemoryMapInfo, ppData);
}
VkResult VKAPI_CALL vkUnmapMemory2(VkDevice device, const VkMemoryUnmapInfo* pMemoryUnmapInfo)
{
    static PFN_vkUnmapMemory2 function;
    if (!function)
        function = (PFN_vkUnmapMemory2)PortVulkanProcAddress("vkUnmapMemory2");
    return function(device, pMemoryUnmapInfo);
}
void VKAPI_CALL vkGetDeviceImageSubresourceLayout(VkDevice device, const VkDeviceImageSubresourceInfo* pInfo, VkSubresourceLayout2* pLayout)
{
    static PFN_vkGetDeviceImageSubresourceLayout function;
    if (!function)
        function = (PFN_vkGetDeviceImageSubresourceLayout)PortVulkanProcAddress("vkGetDeviceImageSubresourceLayout");
    function(device, pInfo, pLayout);
}
void VKAPI_CALL vkGetImageSubresourceLayout2(VkDevice device, VkImage image, const VkImageSubresource2* pSubresource, VkSubresourceLayout2* pLayout)
{
    static PFN_vkGetImageSubresourceLayout2 function;
    if (!function)
        function = (PFN_vkGetImageSubresourceLayout2)PortVulkanProcAddress("vkGetImageSubresourceLayout2");
    function(device, image, pSubresource, pLayout);
}
VkResult VKAPI_CALL vkCopyMemoryToImage(VkDevice device, const VkCopyMemoryToImageInfo* pCopyMemoryToImageInfo)
{
    static PFN_vkCopyMemoryToImage function;
    if (!function)
        function = (PFN_vkCopyMemoryToImage)PortVulkanProcAddress("vkCopyMemoryToImage");
    return function(device, pCopyMemoryToImageInfo);
}
VkResult VKAPI_CALL vkCopyImageToMemory(VkDevice device, const VkCopyImageToMemoryInfo* pCopyImageToMemoryInfo)
{
    static PFN_vkCopyImageToMemory function;
    if (!function)
        function = (PFN_vkCopyImageToMemory)PortVulkanProcAddress("vkCopyImageToMemory");
    return function(device, pCopyImageToMemoryInfo);
}
VkResult VKAPI_CALL vkCopyImageToImage(VkDevice device, const VkCopyImageToImageInfo* pCopyImageToImageInfo)
{
    static PFN_vkCopyImageToImage function;
    if (!function)
        function = (PFN_vkCopyImageToImage)PortVulkanProcAddress("vkCopyImageToImage");
    return function(device, pCopyImageToImageInfo);
}
VkResult VKAPI_CALL vkTransitionImageLayout(VkDevice device, uint32_t transitionCount, const VkHostImageLayoutTransitionInfo* pTransitions)
{
    static PFN_vkTransitionImageLayout function;
    if (!function)
        function = (PFN_vkTransitionImageLayout)PortVulkanProcAddress("vkTransitionImageLayout");
    return function(device, transitionCount, pTransitions);
}
void VKAPI_CALL vkCmdPushDescriptorSet(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t set, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites)
{
    static PFN_vkCmdPushDescriptorSet function;
    if (!function)
        function = (PFN_vkCmdPushDescriptorSet)PortVulkanProcAddress("vkCmdPushDescriptorSet");
    function(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites);
}
void VKAPI_CALL vkCmdPushDescriptorSetWithTemplate(VkCommandBuffer commandBuffer, VkDescriptorUpdateTemplate descriptorUpdateTemplate, VkPipelineLayout layout, uint32_t set, const void* pData)
{
    static PFN_vkCmdPushDescriptorSetWithTemplate function;
    if (!function)
        function = (PFN_vkCmdPushDescriptorSetWithTemplate)PortVulkanProcAddress("vkCmdPushDescriptorSetWithTemplate");
    function(commandBuffer, descriptorUpdateTemplate, layout, set, pData);
}
void VKAPI_CALL vkCmdBindDescriptorSets2(VkCommandBuffer commandBuffer, const VkBindDescriptorSetsInfo* pBindDescriptorSetsInfo)
{
    static PFN_vkCmdBindDescriptorSets2 function;
    if (!function)
        function = (PFN_vkCmdBindDescriptorSets2)PortVulkanProcAddress("vkCmdBindDescriptorSets2");
    function(commandBuffer, pBindDescriptorSetsInfo);
}
void VKAPI_CALL vkCmdPushConstants2(VkCommandBuffer commandBuffer, const VkPushConstantsInfo* pPushConstantsInfo)
{
    static PFN_vkCmdPushConstants2 function;
    if (!function)
        function = (PFN_vkCmdPushConstants2)PortVulkanProcAddress("vkCmdPushConstants2");
    function(commandBuffer, pPushConstantsInfo);
}
void VKAPI_CALL vkCmdPushDescriptorSet2(VkCommandBuffer commandBuffer, const VkPushDescriptorSetInfo* pPushDescriptorSetInfo)
{
    static PFN_vkCmdPushDescriptorSet2 function;
    if (!function)
        function = (PFN_vkCmdPushDescriptorSet2)PortVulkanProcAddress("vkCmdPushDescriptorSet2");
    function(commandBuffer, pPushDescriptorSetInfo);
}
void VKAPI_CALL vkCmdPushDescriptorSetWithTemplate2(VkCommandBuffer commandBuffer, const VkPushDescriptorSetWithTemplateInfo* pPushDescriptorSetWithTemplateInfo)
{
    static PFN_vkCmdPushDescriptorSetWithTemplate2 function;
    if (!function)
        function = (PFN_vkCmdPushDescriptorSetWithTemplate2)PortVulkanProcAddress("vkCmdPushDescriptorSetWithTemplate2");
    function(commandBuffer, pPushDescriptorSetWithTemplateInfo);
}
void VKAPI_CALL vkCmdSetLineStipple(VkCommandBuffer commandBuffer, uint32_t lineStippleFactor, uint16_t lineStipplePattern)
{
    static PFN_vkCmdSetLineStipple function;
    if (!function)
        function = (PFN_vkCmdSetLineStipple)PortVulkanProcAddress("vkCmdSetLineStipple");
    function(commandBuffer, lineStippleFactor, lineStipplePattern);
}
void VKAPI_CALL vkCmdBindIndexBuffer2(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkDeviceSize size, VkIndexType indexType)
{
    static PFN_vkCmdBindIndexBuffer2 function;
    if (!function)
        function = (PFN_vkCmdBindIndexBuffer2)PortVulkanProcAddress("vkCmdBindIndexBuffer2");
    function(commandBuffer, buffer, offset, size, indexType);
}
void VKAPI_CALL vkGetRenderingAreaGranularity(VkDevice device, const VkRenderingAreaInfo* pRenderingAreaInfo, VkExtent2D* pGranularity)
{
    static PFN_vkGetRenderingAreaGranularity function;
    if (!function)
        function = (PFN_vkGetRenderingAreaGranularity)PortVulkanProcAddress("vkGetRenderingAreaGranularity");
    function(device, pRenderingAreaInfo, pGranularity);
}
void VKAPI_CALL vkCmdSetRenderingAttachmentLocations(VkCommandBuffer commandBuffer, const VkRenderingAttachmentLocationInfo* pLocationInfo)
{
    static PFN_vkCmdSetRenderingAttachmentLocations function;
    if (!function)
        function = (PFN_vkCmdSetRenderingAttachmentLocations)PortVulkanProcAddress("vkCmdSetRenderingAttachmentLocations");
    function(commandBuffer, pLocationInfo);
}
void VKAPI_CALL vkCmdSetRenderingInputAttachmentIndices(VkCommandBuffer commandBuffer, const VkRenderingInputAttachmentIndexInfo* pInputAttachmentIndexInfo)
{
    static PFN_vkCmdSetRenderingInputAttachmentIndices function;
    if (!function)
        function = (PFN_vkCmdSetRenderingInputAttachmentIndices)PortVulkanProcAddress("vkCmdSetRenderingInputAttachmentIndices");
    function(commandBuffer, pInputAttachmentIndexInfo);
}
void VKAPI_CALL vkDestroySurfaceKHR(VkInstance instance, VkSurfaceKHR surface, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroySurfaceKHR function;
    if (!function)
        function = (PFN_vkDestroySurfaceKHR)PortVulkanProcAddress("vkDestroySurfaceKHR");
    function(instance, surface, pAllocator);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, VkSurfaceKHR surface, VkBool32* pSupported)
{
    static PFN_vkGetPhysicalDeviceSurfaceSupportKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSurfaceSupportKHR)PortVulkanProcAddress("vkGetPhysicalDeviceSurfaceSupportKHR");
    return function(physicalDevice, queueFamilyIndex, surface, pSupported);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilitiesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkSurfaceCapabilitiesKHR* pSurfaceCapabilities)
{
    static PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
    return function(physicalDevice, surface, pSurfaceCapabilities);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pSurfaceFormatCount, VkSurfaceFormatKHR* pSurfaceFormats)
{
    static PFN_vkGetPhysicalDeviceSurfaceFormatsKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSurfaceFormatsKHR)PortVulkanProcAddress("vkGetPhysicalDeviceSurfaceFormatsKHR");
    return function(physicalDevice, surface, pSurfaceFormatCount, pSurfaceFormats);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceSurfacePresentModesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pPresentModeCount, VkPresentModeKHR* pPresentModes)
{
    static PFN_vkGetPhysicalDeviceSurfacePresentModesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSurfacePresentModesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceSurfacePresentModesKHR");
    return function(physicalDevice, surface, pPresentModeCount, pPresentModes);
}
VkResult VKAPI_CALL vkCreateSwapchainKHR(VkDevice device, const VkSwapchainCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSwapchainKHR* pSwapchain)
{
    static PFN_vkCreateSwapchainKHR function;
    if (!function)
        function = (PFN_vkCreateSwapchainKHR)PortVulkanProcAddress("vkCreateSwapchainKHR");
    return function(device, pCreateInfo, pAllocator, pSwapchain);
}
void VKAPI_CALL vkDestroySwapchainKHR(VkDevice device, VkSwapchainKHR swapchain, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroySwapchainKHR function;
    if (!function)
        function = (PFN_vkDestroySwapchainKHR)PortVulkanProcAddress("vkDestroySwapchainKHR");
    function(device, swapchain, pAllocator);
}
VkResult VKAPI_CALL vkGetSwapchainImagesKHR(VkDevice device, VkSwapchainKHR swapchain, uint32_t* pSwapchainImageCount, VkImage* pSwapchainImages)
{
    static PFN_vkGetSwapchainImagesKHR function;
    if (!function)
        function = (PFN_vkGetSwapchainImagesKHR)PortVulkanProcAddress("vkGetSwapchainImagesKHR");
    return function(device, swapchain, pSwapchainImageCount, pSwapchainImages);
}
VkResult VKAPI_CALL vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore semaphore, VkFence fence, uint32_t* pImageIndex)
{
    static PFN_vkAcquireNextImageKHR function;
    if (!function)
        function = (PFN_vkAcquireNextImageKHR)PortVulkanProcAddress("vkAcquireNextImageKHR");
    return function(device, swapchain, timeout, semaphore, fence, pImageIndex);
}
VkResult VKAPI_CALL vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR* pPresentInfo)
{
    static PFN_vkQueuePresentKHR function;
    if (!function)
        function = (PFN_vkQueuePresentKHR)PortVulkanProcAddress("vkQueuePresentKHR");
    return function(queue, pPresentInfo);
}
VkResult VKAPI_CALL vkGetDeviceGroupPresentCapabilitiesKHR(VkDevice device, VkDeviceGroupPresentCapabilitiesKHR* pDeviceGroupPresentCapabilities)
{
    static PFN_vkGetDeviceGroupPresentCapabilitiesKHR function;
    if (!function)
        function = (PFN_vkGetDeviceGroupPresentCapabilitiesKHR)PortVulkanProcAddress("vkGetDeviceGroupPresentCapabilitiesKHR");
    return function(device, pDeviceGroupPresentCapabilities);
}
VkResult VKAPI_CALL vkGetDeviceGroupSurfacePresentModesKHR(VkDevice device, VkSurfaceKHR surface, VkDeviceGroupPresentModeFlagsKHR* pModes)
{
    static PFN_vkGetDeviceGroupSurfacePresentModesKHR function;
    if (!function)
        function = (PFN_vkGetDeviceGroupSurfacePresentModesKHR)PortVulkanProcAddress("vkGetDeviceGroupSurfacePresentModesKHR");
    return function(device, surface, pModes);
}
VkResult VKAPI_CALL vkGetPhysicalDevicePresentRectanglesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pRectCount, VkRect2D* pRects)
{
    static PFN_vkGetPhysicalDevicePresentRectanglesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDevicePresentRectanglesKHR)PortVulkanProcAddress("vkGetPhysicalDevicePresentRectanglesKHR");
    return function(physicalDevice, surface, pRectCount, pRects);
}
VkResult VKAPI_CALL vkAcquireNextImage2KHR(VkDevice device, const VkAcquireNextImageInfoKHR* pAcquireInfo, uint32_t* pImageIndex)
{
    static PFN_vkAcquireNextImage2KHR function;
    if (!function)
        function = (PFN_vkAcquireNextImage2KHR)PortVulkanProcAddress("vkAcquireNextImage2KHR");
    return function(device, pAcquireInfo, pImageIndex);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceDisplayPropertiesKHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayPropertiesKHR* pProperties)
{
    static PFN_vkGetPhysicalDeviceDisplayPropertiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceDisplayPropertiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceDisplayPropertiesKHR");
    return function(physicalDevice, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceDisplayPlanePropertiesKHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayPlanePropertiesKHR* pProperties)
{
    static PFN_vkGetPhysicalDeviceDisplayPlanePropertiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceDisplayPlanePropertiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceDisplayPlanePropertiesKHR");
    return function(physicalDevice, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkGetDisplayPlaneSupportedDisplaysKHR(VkPhysicalDevice physicalDevice, uint32_t planeIndex, uint32_t* pDisplayCount, VkDisplayKHR* pDisplays)
{
    static PFN_vkGetDisplayPlaneSupportedDisplaysKHR function;
    if (!function)
        function = (PFN_vkGetDisplayPlaneSupportedDisplaysKHR)PortVulkanProcAddress("vkGetDisplayPlaneSupportedDisplaysKHR");
    return function(physicalDevice, planeIndex, pDisplayCount, pDisplays);
}
VkResult VKAPI_CALL vkGetDisplayModePropertiesKHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display, uint32_t* pPropertyCount, VkDisplayModePropertiesKHR* pProperties)
{
    static PFN_vkGetDisplayModePropertiesKHR function;
    if (!function)
        function = (PFN_vkGetDisplayModePropertiesKHR)PortVulkanProcAddress("vkGetDisplayModePropertiesKHR");
    return function(physicalDevice, display, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkCreateDisplayModeKHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display, const VkDisplayModeCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDisplayModeKHR* pMode)
{
    static PFN_vkCreateDisplayModeKHR function;
    if (!function)
        function = (PFN_vkCreateDisplayModeKHR)PortVulkanProcAddress("vkCreateDisplayModeKHR");
    return function(physicalDevice, display, pCreateInfo, pAllocator, pMode);
}
VkResult VKAPI_CALL vkGetDisplayPlaneCapabilitiesKHR(VkPhysicalDevice physicalDevice, VkDisplayModeKHR mode, uint32_t planeIndex, VkDisplayPlaneCapabilitiesKHR* pCapabilities)
{
    static PFN_vkGetDisplayPlaneCapabilitiesKHR function;
    if (!function)
        function = (PFN_vkGetDisplayPlaneCapabilitiesKHR)PortVulkanProcAddress("vkGetDisplayPlaneCapabilitiesKHR");
    return function(physicalDevice, mode, planeIndex, pCapabilities);
}
VkResult VKAPI_CALL vkCreateDisplayPlaneSurfaceKHR(VkInstance instance, const VkDisplaySurfaceCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface)
{
    static PFN_vkCreateDisplayPlaneSurfaceKHR function;
    if (!function)
        function = (PFN_vkCreateDisplayPlaneSurfaceKHR)PortVulkanProcAddress("vkCreateDisplayPlaneSurfaceKHR");
    return function(instance, pCreateInfo, pAllocator, pSurface);
}
VkResult VKAPI_CALL vkCreateSharedSwapchainsKHR(VkDevice device, uint32_t swapchainCount, const VkSwapchainCreateInfoKHR* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkSwapchainKHR* pSwapchains)
{
    static PFN_vkCreateSharedSwapchainsKHR function;
    if (!function)
        function = (PFN_vkCreateSharedSwapchainsKHR)PortVulkanProcAddress("vkCreateSharedSwapchainsKHR");
    return function(device, swapchainCount, pCreateInfos, pAllocator, pSwapchains);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceVideoCapabilitiesKHR(VkPhysicalDevice physicalDevice, const VkVideoProfileInfoKHR* pVideoProfile, VkVideoCapabilitiesKHR* pCapabilities)
{
    static PFN_vkGetPhysicalDeviceVideoCapabilitiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceVideoCapabilitiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceVideoCapabilitiesKHR");
    return function(physicalDevice, pVideoProfile, pCapabilities);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceVideoFormatPropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceVideoFormatInfoKHR* pVideoFormatInfo, uint32_t* pVideoFormatPropertyCount, VkVideoFormatPropertiesKHR* pVideoFormatProperties)
{
    static PFN_vkGetPhysicalDeviceVideoFormatPropertiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceVideoFormatPropertiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceVideoFormatPropertiesKHR");
    return function(physicalDevice, pVideoFormatInfo, pVideoFormatPropertyCount, pVideoFormatProperties);
}
VkResult VKAPI_CALL vkCreateVideoSessionKHR(VkDevice device, const VkVideoSessionCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkVideoSessionKHR* pVideoSession)
{
    static PFN_vkCreateVideoSessionKHR function;
    if (!function)
        function = (PFN_vkCreateVideoSessionKHR)PortVulkanProcAddress("vkCreateVideoSessionKHR");
    return function(device, pCreateInfo, pAllocator, pVideoSession);
}
void VKAPI_CALL vkDestroyVideoSessionKHR(VkDevice device, VkVideoSessionKHR videoSession, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyVideoSessionKHR function;
    if (!function)
        function = (PFN_vkDestroyVideoSessionKHR)PortVulkanProcAddress("vkDestroyVideoSessionKHR");
    function(device, videoSession, pAllocator);
}
VkResult VKAPI_CALL vkGetVideoSessionMemoryRequirementsKHR(VkDevice device, VkVideoSessionKHR videoSession, uint32_t* pMemoryRequirementsCount, VkVideoSessionMemoryRequirementsKHR* pMemoryRequirements)
{
    static PFN_vkGetVideoSessionMemoryRequirementsKHR function;
    if (!function)
        function = (PFN_vkGetVideoSessionMemoryRequirementsKHR)PortVulkanProcAddress("vkGetVideoSessionMemoryRequirementsKHR");
    return function(device, videoSession, pMemoryRequirementsCount, pMemoryRequirements);
}
VkResult VKAPI_CALL vkBindVideoSessionMemoryKHR(VkDevice device, VkVideoSessionKHR videoSession, uint32_t bindSessionMemoryInfoCount, const VkBindVideoSessionMemoryInfoKHR* pBindSessionMemoryInfos)
{
    static PFN_vkBindVideoSessionMemoryKHR function;
    if (!function)
        function = (PFN_vkBindVideoSessionMemoryKHR)PortVulkanProcAddress("vkBindVideoSessionMemoryKHR");
    return function(device, videoSession, bindSessionMemoryInfoCount, pBindSessionMemoryInfos);
}
VkResult VKAPI_CALL vkCreateVideoSessionParametersKHR(VkDevice device, const VkVideoSessionParametersCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkVideoSessionParametersKHR* pVideoSessionParameters)
{
    static PFN_vkCreateVideoSessionParametersKHR function;
    if (!function)
        function = (PFN_vkCreateVideoSessionParametersKHR)PortVulkanProcAddress("vkCreateVideoSessionParametersKHR");
    return function(device, pCreateInfo, pAllocator, pVideoSessionParameters);
}
VkResult VKAPI_CALL vkUpdateVideoSessionParametersKHR(VkDevice device, VkVideoSessionParametersKHR videoSessionParameters, const VkVideoSessionParametersUpdateInfoKHR* pUpdateInfo)
{
    static PFN_vkUpdateVideoSessionParametersKHR function;
    if (!function)
        function = (PFN_vkUpdateVideoSessionParametersKHR)PortVulkanProcAddress("vkUpdateVideoSessionParametersKHR");
    return function(device, videoSessionParameters, pUpdateInfo);
}
void VKAPI_CALL vkDestroyVideoSessionParametersKHR(VkDevice device, VkVideoSessionParametersKHR videoSessionParameters, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyVideoSessionParametersKHR function;
    if (!function)
        function = (PFN_vkDestroyVideoSessionParametersKHR)PortVulkanProcAddress("vkDestroyVideoSessionParametersKHR");
    function(device, videoSessionParameters, pAllocator);
}
void VKAPI_CALL vkCmdBeginVideoCodingKHR(VkCommandBuffer commandBuffer, const VkVideoBeginCodingInfoKHR* pBeginInfo)
{
    static PFN_vkCmdBeginVideoCodingKHR function;
    if (!function)
        function = (PFN_vkCmdBeginVideoCodingKHR)PortVulkanProcAddress("vkCmdBeginVideoCodingKHR");
    function(commandBuffer, pBeginInfo);
}
void VKAPI_CALL vkCmdEndVideoCodingKHR(VkCommandBuffer commandBuffer, const VkVideoEndCodingInfoKHR* pEndCodingInfo)
{
    static PFN_vkCmdEndVideoCodingKHR function;
    if (!function)
        function = (PFN_vkCmdEndVideoCodingKHR)PortVulkanProcAddress("vkCmdEndVideoCodingKHR");
    function(commandBuffer, pEndCodingInfo);
}
void VKAPI_CALL vkCmdControlVideoCodingKHR(VkCommandBuffer commandBuffer, const VkVideoCodingControlInfoKHR* pCodingControlInfo)
{
    static PFN_vkCmdControlVideoCodingKHR function;
    if (!function)
        function = (PFN_vkCmdControlVideoCodingKHR)PortVulkanProcAddress("vkCmdControlVideoCodingKHR");
    function(commandBuffer, pCodingControlInfo);
}
void VKAPI_CALL vkCmdDecodeVideoKHR(VkCommandBuffer commandBuffer, const VkVideoDecodeInfoKHR* pDecodeInfo)
{
    static PFN_vkCmdDecodeVideoKHR function;
    if (!function)
        function = (PFN_vkCmdDecodeVideoKHR)PortVulkanProcAddress("vkCmdDecodeVideoKHR");
    function(commandBuffer, pDecodeInfo);
}
void VKAPI_CALL vkCmdBeginRenderingKHR(VkCommandBuffer commandBuffer, const VkRenderingInfo* pRenderingInfo)
{
    static PFN_vkCmdBeginRenderingKHR function;
    if (!function)
        function = (PFN_vkCmdBeginRenderingKHR)PortVulkanProcAddress("vkCmdBeginRenderingKHR");
    function(commandBuffer, pRenderingInfo);
}
void VKAPI_CALL vkCmdEndRenderingKHR(VkCommandBuffer commandBuffer)
{
    static PFN_vkCmdEndRenderingKHR function;
    if (!function)
        function = (PFN_vkCmdEndRenderingKHR)PortVulkanProcAddress("vkCmdEndRenderingKHR");
    function(commandBuffer);
}
void VKAPI_CALL vkGetPhysicalDeviceFeatures2KHR(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures2* pFeatures)
{
    static PFN_vkGetPhysicalDeviceFeatures2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceFeatures2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceFeatures2KHR");
    function(physicalDevice, pFeatures);
}
void VKAPI_CALL vkGetPhysicalDeviceProperties2KHR(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties2* pProperties)
{
    static PFN_vkGetPhysicalDeviceProperties2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceProperties2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceProperties2KHR");
    function(physicalDevice, pProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceFormatProperties2KHR(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties2* pFormatProperties)
{
    static PFN_vkGetPhysicalDeviceFormatProperties2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceFormatProperties2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceFormatProperties2KHR");
    function(physicalDevice, format, pFormatProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceImageFormatProperties2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceImageFormatInfo2* pImageFormatInfo, VkImageFormatProperties2* pImageFormatProperties)
{
    static PFN_vkGetPhysicalDeviceImageFormatProperties2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceImageFormatProperties2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceImageFormatProperties2KHR");
    return function(physicalDevice, pImageFormatInfo, pImageFormatProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties2KHR(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties2* pQueueFamilyProperties)
{
    static PFN_vkGetPhysicalDeviceQueueFamilyProperties2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceQueueFamilyProperties2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceQueueFamilyProperties2KHR");
    function(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties2KHR(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties2* pMemoryProperties)
{
    static PFN_vkGetPhysicalDeviceMemoryProperties2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceMemoryProperties2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceMemoryProperties2KHR");
    function(physicalDevice, pMemoryProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceSparseImageFormatProperties2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSparseImageFormatInfo2* pFormatInfo, uint32_t* pPropertyCount, VkSparseImageFormatProperties2* pProperties)
{
    static PFN_vkGetPhysicalDeviceSparseImageFormatProperties2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSparseImageFormatProperties2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceSparseImageFormatProperties2KHR");
    function(physicalDevice, pFormatInfo, pPropertyCount, pProperties);
}
void VKAPI_CALL vkGetDeviceGroupPeerMemoryFeaturesKHR(VkDevice device, uint32_t heapIndex, uint32_t localDeviceIndex, uint32_t remoteDeviceIndex, VkPeerMemoryFeatureFlags* pPeerMemoryFeatures)
{
    static PFN_vkGetDeviceGroupPeerMemoryFeaturesKHR function;
    if (!function)
        function = (PFN_vkGetDeviceGroupPeerMemoryFeaturesKHR)PortVulkanProcAddress("vkGetDeviceGroupPeerMemoryFeaturesKHR");
    function(device, heapIndex, localDeviceIndex, remoteDeviceIndex, pPeerMemoryFeatures);
}
void VKAPI_CALL vkCmdSetDeviceMaskKHR(VkCommandBuffer commandBuffer, uint32_t deviceMask)
{
    static PFN_vkCmdSetDeviceMaskKHR function;
    if (!function)
        function = (PFN_vkCmdSetDeviceMaskKHR)PortVulkanProcAddress("vkCmdSetDeviceMaskKHR");
    function(commandBuffer, deviceMask);
}
void VKAPI_CALL vkCmdDispatchBaseKHR(VkCommandBuffer commandBuffer, uint32_t baseGroupX, uint32_t baseGroupY, uint32_t baseGroupZ, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ)
{
    static PFN_vkCmdDispatchBaseKHR function;
    if (!function)
        function = (PFN_vkCmdDispatchBaseKHR)PortVulkanProcAddress("vkCmdDispatchBaseKHR");
    function(commandBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ);
}
void VKAPI_CALL vkTrimCommandPoolKHR(VkDevice device, VkCommandPool commandPool, VkCommandPoolTrimFlags flags)
{
    static PFN_vkTrimCommandPoolKHR function;
    if (!function)
        function = (PFN_vkTrimCommandPoolKHR)PortVulkanProcAddress("vkTrimCommandPoolKHR");
    function(device, commandPool, flags);
}
VkResult VKAPI_CALL vkEnumeratePhysicalDeviceGroupsKHR(VkInstance instance, uint32_t* pPhysicalDeviceGroupCount, VkPhysicalDeviceGroupProperties* pPhysicalDeviceGroupProperties)
{
    static PFN_vkEnumeratePhysicalDeviceGroupsKHR function;
    if (!function)
        function = (PFN_vkEnumeratePhysicalDeviceGroupsKHR)PortVulkanProcAddress("vkEnumeratePhysicalDeviceGroupsKHR");
    return function(instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceExternalBufferPropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalBufferInfo* pExternalBufferInfo, VkExternalBufferProperties* pExternalBufferProperties)
{
    static PFN_vkGetPhysicalDeviceExternalBufferPropertiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceExternalBufferPropertiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceExternalBufferPropertiesKHR");
    function(physicalDevice, pExternalBufferInfo, pExternalBufferProperties);
}
VkResult VKAPI_CALL vkGetMemoryFdKHR(VkDevice device, const VkMemoryGetFdInfoKHR* pGetFdInfo, int* pFd)
{
    static PFN_vkGetMemoryFdKHR function;
    if (!function)
        function = (PFN_vkGetMemoryFdKHR)PortVulkanProcAddress("vkGetMemoryFdKHR");
    return function(device, pGetFdInfo, pFd);
}
VkResult VKAPI_CALL vkGetMemoryFdPropertiesKHR(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, int fd, VkMemoryFdPropertiesKHR* pMemoryFdProperties)
{
    static PFN_vkGetMemoryFdPropertiesKHR function;
    if (!function)
        function = (PFN_vkGetMemoryFdPropertiesKHR)PortVulkanProcAddress("vkGetMemoryFdPropertiesKHR");
    return function(device, handleType, fd, pMemoryFdProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceExternalSemaphorePropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalSemaphoreInfo* pExternalSemaphoreInfo, VkExternalSemaphoreProperties* pExternalSemaphoreProperties)
{
    static PFN_vkGetPhysicalDeviceExternalSemaphorePropertiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceExternalSemaphorePropertiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceExternalSemaphorePropertiesKHR");
    function(physicalDevice, pExternalSemaphoreInfo, pExternalSemaphoreProperties);
}
VkResult VKAPI_CALL vkImportSemaphoreFdKHR(VkDevice device, const VkImportSemaphoreFdInfoKHR* pImportSemaphoreFdInfo)
{
    static PFN_vkImportSemaphoreFdKHR function;
    if (!function)
        function = (PFN_vkImportSemaphoreFdKHR)PortVulkanProcAddress("vkImportSemaphoreFdKHR");
    return function(device, pImportSemaphoreFdInfo);
}
VkResult VKAPI_CALL vkGetSemaphoreFdKHR(VkDevice device, const VkSemaphoreGetFdInfoKHR* pGetFdInfo, int* pFd)
{
    static PFN_vkGetSemaphoreFdKHR function;
    if (!function)
        function = (PFN_vkGetSemaphoreFdKHR)PortVulkanProcAddress("vkGetSemaphoreFdKHR");
    return function(device, pGetFdInfo, pFd);
}
void VKAPI_CALL vkCmdPushDescriptorSetKHR(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t set, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites)
{
    static PFN_vkCmdPushDescriptorSetKHR function;
    if (!function)
        function = (PFN_vkCmdPushDescriptorSetKHR)PortVulkanProcAddress("vkCmdPushDescriptorSetKHR");
    function(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites);
}
void VKAPI_CALL vkCmdPushDescriptorSetWithTemplateKHR(VkCommandBuffer commandBuffer, VkDescriptorUpdateTemplate descriptorUpdateTemplate, VkPipelineLayout layout, uint32_t set, const void* pData)
{
    static PFN_vkCmdPushDescriptorSetWithTemplateKHR function;
    if (!function)
        function = (PFN_vkCmdPushDescriptorSetWithTemplateKHR)PortVulkanProcAddress("vkCmdPushDescriptorSetWithTemplateKHR");
    function(commandBuffer, descriptorUpdateTemplate, layout, set, pData);
}
VkResult VKAPI_CALL vkCreateDescriptorUpdateTemplateKHR(VkDevice device, const VkDescriptorUpdateTemplateCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorUpdateTemplate* pDescriptorUpdateTemplate)
{
    static PFN_vkCreateDescriptorUpdateTemplateKHR function;
    if (!function)
        function = (PFN_vkCreateDescriptorUpdateTemplateKHR)PortVulkanProcAddress("vkCreateDescriptorUpdateTemplateKHR");
    return function(device, pCreateInfo, pAllocator, pDescriptorUpdateTemplate);
}
void VKAPI_CALL vkDestroyDescriptorUpdateTemplateKHR(VkDevice device, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyDescriptorUpdateTemplateKHR function;
    if (!function)
        function = (PFN_vkDestroyDescriptorUpdateTemplateKHR)PortVulkanProcAddress("vkDestroyDescriptorUpdateTemplateKHR");
    function(device, descriptorUpdateTemplate, pAllocator);
}
void VKAPI_CALL vkUpdateDescriptorSetWithTemplateKHR(VkDevice device, VkDescriptorSet descriptorSet, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const void* pData)
{
    static PFN_vkUpdateDescriptorSetWithTemplateKHR function;
    if (!function)
        function = (PFN_vkUpdateDescriptorSetWithTemplateKHR)PortVulkanProcAddress("vkUpdateDescriptorSetWithTemplateKHR");
    function(device, descriptorSet, descriptorUpdateTemplate, pData);
}
VkResult VKAPI_CALL vkCreateRenderPass2KHR(VkDevice device, const VkRenderPassCreateInfo2* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass)
{
    static PFN_vkCreateRenderPass2KHR function;
    if (!function)
        function = (PFN_vkCreateRenderPass2KHR)PortVulkanProcAddress("vkCreateRenderPass2KHR");
    return function(device, pCreateInfo, pAllocator, pRenderPass);
}
void VKAPI_CALL vkCmdBeginRenderPass2KHR(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, const VkSubpassBeginInfo* pSubpassBeginInfo)
{
    static PFN_vkCmdBeginRenderPass2KHR function;
    if (!function)
        function = (PFN_vkCmdBeginRenderPass2KHR)PortVulkanProcAddress("vkCmdBeginRenderPass2KHR");
    function(commandBuffer, pRenderPassBegin, pSubpassBeginInfo);
}
void VKAPI_CALL vkCmdNextSubpass2KHR(VkCommandBuffer commandBuffer, const VkSubpassBeginInfo* pSubpassBeginInfo, const VkSubpassEndInfo* pSubpassEndInfo)
{
    static PFN_vkCmdNextSubpass2KHR function;
    if (!function)
        function = (PFN_vkCmdNextSubpass2KHR)PortVulkanProcAddress("vkCmdNextSubpass2KHR");
    function(commandBuffer, pSubpassBeginInfo, pSubpassEndInfo);
}
void VKAPI_CALL vkCmdEndRenderPass2KHR(VkCommandBuffer commandBuffer, const VkSubpassEndInfo* pSubpassEndInfo)
{
    static PFN_vkCmdEndRenderPass2KHR function;
    if (!function)
        function = (PFN_vkCmdEndRenderPass2KHR)PortVulkanProcAddress("vkCmdEndRenderPass2KHR");
    function(commandBuffer, pSubpassEndInfo);
}
VkResult VKAPI_CALL vkGetSwapchainStatusKHR(VkDevice device, VkSwapchainKHR swapchain)
{
    static PFN_vkGetSwapchainStatusKHR function;
    if (!function)
        function = (PFN_vkGetSwapchainStatusKHR)PortVulkanProcAddress("vkGetSwapchainStatusKHR");
    return function(device, swapchain);
}
void VKAPI_CALL vkGetPhysicalDeviceExternalFencePropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalFenceInfo* pExternalFenceInfo, VkExternalFenceProperties* pExternalFenceProperties)
{
    static PFN_vkGetPhysicalDeviceExternalFencePropertiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceExternalFencePropertiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceExternalFencePropertiesKHR");
    function(physicalDevice, pExternalFenceInfo, pExternalFenceProperties);
}
VkResult VKAPI_CALL vkImportFenceFdKHR(VkDevice device, const VkImportFenceFdInfoKHR* pImportFenceFdInfo)
{
    static PFN_vkImportFenceFdKHR function;
    if (!function)
        function = (PFN_vkImportFenceFdKHR)PortVulkanProcAddress("vkImportFenceFdKHR");
    return function(device, pImportFenceFdInfo);
}
VkResult VKAPI_CALL vkGetFenceFdKHR(VkDevice device, const VkFenceGetFdInfoKHR* pGetFdInfo, int* pFd)
{
    static PFN_vkGetFenceFdKHR function;
    if (!function)
        function = (PFN_vkGetFenceFdKHR)PortVulkanProcAddress("vkGetFenceFdKHR");
    return function(device, pGetFdInfo, pFd);
}
VkResult VKAPI_CALL vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, uint32_t* pCounterCount, VkPerformanceCounterKHR* pCounters, VkPerformanceCounterDescriptionKHR* pCounterDescriptions)
{
    static PFN_vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR function;
    if (!function)
        function = (PFN_vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR)PortVulkanProcAddress("vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR");
    return function(physicalDevice, queueFamilyIndex, pCounterCount, pCounters, pCounterDescriptions);
}
void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR(VkPhysicalDevice physicalDevice, const VkQueryPoolPerformanceCreateInfoKHR* pPerformanceQueryCreateInfo, uint32_t* pNumPasses)
{
    static PFN_vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR");
    function(physicalDevice, pPerformanceQueryCreateInfo, pNumPasses);
}
VkResult VKAPI_CALL vkAcquireProfilingLockKHR(VkDevice device, const VkAcquireProfilingLockInfoKHR* pInfo)
{
    static PFN_vkAcquireProfilingLockKHR function;
    if (!function)
        function = (PFN_vkAcquireProfilingLockKHR)PortVulkanProcAddress("vkAcquireProfilingLockKHR");
    return function(device, pInfo);
}
void VKAPI_CALL vkReleaseProfilingLockKHR(VkDevice device)
{
    static PFN_vkReleaseProfilingLockKHR function;
    if (!function)
        function = (PFN_vkReleaseProfilingLockKHR)PortVulkanProcAddress("vkReleaseProfilingLockKHR");
    function(device);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilities2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, VkSurfaceCapabilities2KHR* pSurfaceCapabilities)
{
    static PFN_vkGetPhysicalDeviceSurfaceCapabilities2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSurfaceCapabilities2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceSurfaceCapabilities2KHR");
    return function(physicalDevice, pSurfaceInfo, pSurfaceCapabilities);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceFormats2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, uint32_t* pSurfaceFormatCount, VkSurfaceFormat2KHR* pSurfaceFormats)
{
    static PFN_vkGetPhysicalDeviceSurfaceFormats2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSurfaceFormats2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceSurfaceFormats2KHR");
    return function(physicalDevice, pSurfaceInfo, pSurfaceFormatCount, pSurfaceFormats);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceDisplayProperties2KHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayProperties2KHR* pProperties)
{
    static PFN_vkGetPhysicalDeviceDisplayProperties2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceDisplayProperties2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceDisplayProperties2KHR");
    return function(physicalDevice, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceDisplayPlaneProperties2KHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayPlaneProperties2KHR* pProperties)
{
    static PFN_vkGetPhysicalDeviceDisplayPlaneProperties2KHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceDisplayPlaneProperties2KHR)PortVulkanProcAddress("vkGetPhysicalDeviceDisplayPlaneProperties2KHR");
    return function(physicalDevice, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkGetDisplayModeProperties2KHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display, uint32_t* pPropertyCount, VkDisplayModeProperties2KHR* pProperties)
{
    static PFN_vkGetDisplayModeProperties2KHR function;
    if (!function)
        function = (PFN_vkGetDisplayModeProperties2KHR)PortVulkanProcAddress("vkGetDisplayModeProperties2KHR");
    return function(physicalDevice, display, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkGetDisplayPlaneCapabilities2KHR(VkPhysicalDevice physicalDevice, const VkDisplayPlaneInfo2KHR* pDisplayPlaneInfo, VkDisplayPlaneCapabilities2KHR* pCapabilities)
{
    static PFN_vkGetDisplayPlaneCapabilities2KHR function;
    if (!function)
        function = (PFN_vkGetDisplayPlaneCapabilities2KHR)PortVulkanProcAddress("vkGetDisplayPlaneCapabilities2KHR");
    return function(physicalDevice, pDisplayPlaneInfo, pCapabilities);
}
void VKAPI_CALL vkGetImageMemoryRequirements2KHR(VkDevice device, const VkImageMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetImageMemoryRequirements2KHR function;
    if (!function)
        function = (PFN_vkGetImageMemoryRequirements2KHR)PortVulkanProcAddress("vkGetImageMemoryRequirements2KHR");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkGetBufferMemoryRequirements2KHR(VkDevice device, const VkBufferMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetBufferMemoryRequirements2KHR function;
    if (!function)
        function = (PFN_vkGetBufferMemoryRequirements2KHR)PortVulkanProcAddress("vkGetBufferMemoryRequirements2KHR");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkGetImageSparseMemoryRequirements2KHR(VkDevice device, const VkImageSparseMemoryRequirementsInfo2* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements)
{
    static PFN_vkGetImageSparseMemoryRequirements2KHR function;
    if (!function)
        function = (PFN_vkGetImageSparseMemoryRequirements2KHR)PortVulkanProcAddress("vkGetImageSparseMemoryRequirements2KHR");
    function(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
VkResult VKAPI_CALL vkCreateSamplerYcbcrConversionKHR(VkDevice device, const VkSamplerYcbcrConversionCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSamplerYcbcrConversion* pYcbcrConversion)
{
    static PFN_vkCreateSamplerYcbcrConversionKHR function;
    if (!function)
        function = (PFN_vkCreateSamplerYcbcrConversionKHR)PortVulkanProcAddress("vkCreateSamplerYcbcrConversionKHR");
    return function(device, pCreateInfo, pAllocator, pYcbcrConversion);
}
void VKAPI_CALL vkDestroySamplerYcbcrConversionKHR(VkDevice device, VkSamplerYcbcrConversion ycbcrConversion, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroySamplerYcbcrConversionKHR function;
    if (!function)
        function = (PFN_vkDestroySamplerYcbcrConversionKHR)PortVulkanProcAddress("vkDestroySamplerYcbcrConversionKHR");
    function(device, ycbcrConversion, pAllocator);
}
VkResult VKAPI_CALL vkBindBufferMemory2KHR(VkDevice device, uint32_t bindInfoCount, const VkBindBufferMemoryInfo* pBindInfos)
{
    static PFN_vkBindBufferMemory2KHR function;
    if (!function)
        function = (PFN_vkBindBufferMemory2KHR)PortVulkanProcAddress("vkBindBufferMemory2KHR");
    return function(device, bindInfoCount, pBindInfos);
}
VkResult VKAPI_CALL vkBindImageMemory2KHR(VkDevice device, uint32_t bindInfoCount, const VkBindImageMemoryInfo* pBindInfos)
{
    static PFN_vkBindImageMemory2KHR function;
    if (!function)
        function = (PFN_vkBindImageMemory2KHR)PortVulkanProcAddress("vkBindImageMemory2KHR");
    return function(device, bindInfoCount, pBindInfos);
}
void VKAPI_CALL vkGetDescriptorSetLayoutSupportKHR(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, VkDescriptorSetLayoutSupport* pSupport)
{
    static PFN_vkGetDescriptorSetLayoutSupportKHR function;
    if (!function)
        function = (PFN_vkGetDescriptorSetLayoutSupportKHR)PortVulkanProcAddress("vkGetDescriptorSetLayoutSupportKHR");
    function(device, pCreateInfo, pSupport);
}
void VKAPI_CALL vkCmdDrawIndirectCountKHR(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride)
{
    static PFN_vkCmdDrawIndirectCountKHR function;
    if (!function)
        function = (PFN_vkCmdDrawIndirectCountKHR)PortVulkanProcAddress("vkCmdDrawIndirectCountKHR");
    function(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
void VKAPI_CALL vkCmdDrawIndexedIndirectCountKHR(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride)
{
    static PFN_vkCmdDrawIndexedIndirectCountKHR function;
    if (!function)
        function = (PFN_vkCmdDrawIndexedIndirectCountKHR)PortVulkanProcAddress("vkCmdDrawIndexedIndirectCountKHR");
    function(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VkResult VKAPI_CALL vkGetSemaphoreCounterValueKHR(VkDevice device, VkSemaphore semaphore, uint64_t* pValue)
{
    static PFN_vkGetSemaphoreCounterValueKHR function;
    if (!function)
        function = (PFN_vkGetSemaphoreCounterValueKHR)PortVulkanProcAddress("vkGetSemaphoreCounterValueKHR");
    return function(device, semaphore, pValue);
}
VkResult VKAPI_CALL vkWaitSemaphoresKHR(VkDevice device, const VkSemaphoreWaitInfo* pWaitInfo, uint64_t timeout)
{
    static PFN_vkWaitSemaphoresKHR function;
    if (!function)
        function = (PFN_vkWaitSemaphoresKHR)PortVulkanProcAddress("vkWaitSemaphoresKHR");
    return function(device, pWaitInfo, timeout);
}
VkResult VKAPI_CALL vkSignalSemaphoreKHR(VkDevice device, const VkSemaphoreSignalInfo* pSignalInfo)
{
    static PFN_vkSignalSemaphoreKHR function;
    if (!function)
        function = (PFN_vkSignalSemaphoreKHR)PortVulkanProcAddress("vkSignalSemaphoreKHR");
    return function(device, pSignalInfo);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceFragmentShadingRatesKHR(VkPhysicalDevice physicalDevice, uint32_t* pFragmentShadingRateCount, VkPhysicalDeviceFragmentShadingRateKHR* pFragmentShadingRates)
{
    static PFN_vkGetPhysicalDeviceFragmentShadingRatesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceFragmentShadingRatesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceFragmentShadingRatesKHR");
    return function(physicalDevice, pFragmentShadingRateCount, pFragmentShadingRates);
}
void VKAPI_CALL vkCmdSetFragmentShadingRateKHR(VkCommandBuffer commandBuffer, const VkExtent2D* pFragmentSize, const VkFragmentShadingRateCombinerOpKHR combinerOps[2])
{
    static PFN_vkCmdSetFragmentShadingRateKHR function;
    if (!function)
        function = (PFN_vkCmdSetFragmentShadingRateKHR)PortVulkanProcAddress("vkCmdSetFragmentShadingRateKHR");
    function(commandBuffer, pFragmentSize, combinerOps);
}
void VKAPI_CALL vkCmdSetRenderingAttachmentLocationsKHR(VkCommandBuffer commandBuffer, const VkRenderingAttachmentLocationInfo* pLocationInfo)
{
    static PFN_vkCmdSetRenderingAttachmentLocationsKHR function;
    if (!function)
        function = (PFN_vkCmdSetRenderingAttachmentLocationsKHR)PortVulkanProcAddress("vkCmdSetRenderingAttachmentLocationsKHR");
    function(commandBuffer, pLocationInfo);
}
void VKAPI_CALL vkCmdSetRenderingInputAttachmentIndicesKHR(VkCommandBuffer commandBuffer, const VkRenderingInputAttachmentIndexInfo* pInputAttachmentIndexInfo)
{
    static PFN_vkCmdSetRenderingInputAttachmentIndicesKHR function;
    if (!function)
        function = (PFN_vkCmdSetRenderingInputAttachmentIndicesKHR)PortVulkanProcAddress("vkCmdSetRenderingInputAttachmentIndicesKHR");
    function(commandBuffer, pInputAttachmentIndexInfo);
}
VkResult VKAPI_CALL vkWaitForPresentKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t presentId, uint64_t timeout)
{
    static PFN_vkWaitForPresentKHR function;
    if (!function)
        function = (PFN_vkWaitForPresentKHR)PortVulkanProcAddress("vkWaitForPresentKHR");
    return function(device, swapchain, presentId, timeout);
}
VkDeviceAddress VKAPI_CALL vkGetBufferDeviceAddressKHR(VkDevice device, const VkBufferDeviceAddressInfo* pInfo)
{
    static PFN_vkGetBufferDeviceAddressKHR function;
    if (!function)
        function = (PFN_vkGetBufferDeviceAddressKHR)PortVulkanProcAddress("vkGetBufferDeviceAddressKHR");
    return function(device, pInfo);
}
uint64_t VKAPI_CALL vkGetBufferOpaqueCaptureAddressKHR(VkDevice device, const VkBufferDeviceAddressInfo* pInfo)
{
    static PFN_vkGetBufferOpaqueCaptureAddressKHR function;
    if (!function)
        function = (PFN_vkGetBufferOpaqueCaptureAddressKHR)PortVulkanProcAddress("vkGetBufferOpaqueCaptureAddressKHR");
    return function(device, pInfo);
}
uint64_t VKAPI_CALL vkGetDeviceMemoryOpaqueCaptureAddressKHR(VkDevice device, const VkDeviceMemoryOpaqueCaptureAddressInfo* pInfo)
{
    static PFN_vkGetDeviceMemoryOpaqueCaptureAddressKHR function;
    if (!function)
        function = (PFN_vkGetDeviceMemoryOpaqueCaptureAddressKHR)PortVulkanProcAddress("vkGetDeviceMemoryOpaqueCaptureAddressKHR");
    return function(device, pInfo);
}
VkResult VKAPI_CALL vkCreateDeferredOperationKHR(VkDevice device, const VkAllocationCallbacks* pAllocator, VkDeferredOperationKHR* pDeferredOperation)
{
    static PFN_vkCreateDeferredOperationKHR function;
    if (!function)
        function = (PFN_vkCreateDeferredOperationKHR)PortVulkanProcAddress("vkCreateDeferredOperationKHR");
    return function(device, pAllocator, pDeferredOperation);
}
void VKAPI_CALL vkDestroyDeferredOperationKHR(VkDevice device, VkDeferredOperationKHR operation, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyDeferredOperationKHR function;
    if (!function)
        function = (PFN_vkDestroyDeferredOperationKHR)PortVulkanProcAddress("vkDestroyDeferredOperationKHR");
    function(device, operation, pAllocator);
}
uint32_t VKAPI_CALL vkGetDeferredOperationMaxConcurrencyKHR(VkDevice device, VkDeferredOperationKHR operation)
{
    static PFN_vkGetDeferredOperationMaxConcurrencyKHR function;
    if (!function)
        function = (PFN_vkGetDeferredOperationMaxConcurrencyKHR)PortVulkanProcAddress("vkGetDeferredOperationMaxConcurrencyKHR");
    return function(device, operation);
}
VkResult VKAPI_CALL vkGetDeferredOperationResultKHR(VkDevice device, VkDeferredOperationKHR operation)
{
    static PFN_vkGetDeferredOperationResultKHR function;
    if (!function)
        function = (PFN_vkGetDeferredOperationResultKHR)PortVulkanProcAddress("vkGetDeferredOperationResultKHR");
    return function(device, operation);
}
VkResult VKAPI_CALL vkDeferredOperationJoinKHR(VkDevice device, VkDeferredOperationKHR operation)
{
    static PFN_vkDeferredOperationJoinKHR function;
    if (!function)
        function = (PFN_vkDeferredOperationJoinKHR)PortVulkanProcAddress("vkDeferredOperationJoinKHR");
    return function(device, operation);
}
VkResult VKAPI_CALL vkGetPipelineExecutablePropertiesKHR(VkDevice device, const VkPipelineInfoKHR* pPipelineInfo, uint32_t* pExecutableCount, VkPipelineExecutablePropertiesKHR* pProperties)
{
    static PFN_vkGetPipelineExecutablePropertiesKHR function;
    if (!function)
        function = (PFN_vkGetPipelineExecutablePropertiesKHR)PortVulkanProcAddress("vkGetPipelineExecutablePropertiesKHR");
    return function(device, pPipelineInfo, pExecutableCount, pProperties);
}
VkResult VKAPI_CALL vkGetPipelineExecutableStatisticsKHR(VkDevice device, const VkPipelineExecutableInfoKHR* pExecutableInfo, uint32_t* pStatisticCount, VkPipelineExecutableStatisticKHR* pStatistics)
{
    static PFN_vkGetPipelineExecutableStatisticsKHR function;
    if (!function)
        function = (PFN_vkGetPipelineExecutableStatisticsKHR)PortVulkanProcAddress("vkGetPipelineExecutableStatisticsKHR");
    return function(device, pExecutableInfo, pStatisticCount, pStatistics);
}
VkResult VKAPI_CALL vkGetPipelineExecutableInternalRepresentationsKHR(VkDevice device, const VkPipelineExecutableInfoKHR* pExecutableInfo, uint32_t* pInternalRepresentationCount, VkPipelineExecutableInternalRepresentationKHR* pInternalRepresentations)
{
    static PFN_vkGetPipelineExecutableInternalRepresentationsKHR function;
    if (!function)
        function = (PFN_vkGetPipelineExecutableInternalRepresentationsKHR)PortVulkanProcAddress("vkGetPipelineExecutableInternalRepresentationsKHR");
    return function(device, pExecutableInfo, pInternalRepresentationCount, pInternalRepresentations);
}
VkResult VKAPI_CALL vkMapMemory2KHR(VkDevice device, const VkMemoryMapInfo* pMemoryMapInfo, void** ppData)
{
    static PFN_vkMapMemory2KHR function;
    if (!function)
        function = (PFN_vkMapMemory2KHR)PortVulkanProcAddress("vkMapMemory2KHR");
    return function(device, pMemoryMapInfo, ppData);
}
VkResult VKAPI_CALL vkUnmapMemory2KHR(VkDevice device, const VkMemoryUnmapInfo* pMemoryUnmapInfo)
{
    static PFN_vkUnmapMemory2KHR function;
    if (!function)
        function = (PFN_vkUnmapMemory2KHR)PortVulkanProcAddress("vkUnmapMemory2KHR");
    return function(device, pMemoryUnmapInfo);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR* pQualityLevelInfo, VkVideoEncodeQualityLevelPropertiesKHR* pQualityLevelProperties)
{
    static PFN_vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR");
    return function(physicalDevice, pQualityLevelInfo, pQualityLevelProperties);
}
VkResult VKAPI_CALL vkGetEncodedVideoSessionParametersKHR(VkDevice device, const VkVideoEncodeSessionParametersGetInfoKHR* pVideoSessionParametersInfo, VkVideoEncodeSessionParametersFeedbackInfoKHR* pFeedbackInfo, size_t* pDataSize, void* pData)
{
    static PFN_vkGetEncodedVideoSessionParametersKHR function;
    if (!function)
        function = (PFN_vkGetEncodedVideoSessionParametersKHR)PortVulkanProcAddress("vkGetEncodedVideoSessionParametersKHR");
    return function(device, pVideoSessionParametersInfo, pFeedbackInfo, pDataSize, pData);
}
void VKAPI_CALL vkCmdEncodeVideoKHR(VkCommandBuffer commandBuffer, const VkVideoEncodeInfoKHR* pEncodeInfo)
{
    static PFN_vkCmdEncodeVideoKHR function;
    if (!function)
        function = (PFN_vkCmdEncodeVideoKHR)PortVulkanProcAddress("vkCmdEncodeVideoKHR");
    function(commandBuffer, pEncodeInfo);
}
void VKAPI_CALL vkCmdSetEvent2KHR(VkCommandBuffer commandBuffer, VkEvent event, const VkDependencyInfo* pDependencyInfo)
{
    static PFN_vkCmdSetEvent2KHR function;
    if (!function)
        function = (PFN_vkCmdSetEvent2KHR)PortVulkanProcAddress("vkCmdSetEvent2KHR");
    function(commandBuffer, event, pDependencyInfo);
}
void VKAPI_CALL vkCmdResetEvent2KHR(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags2 stageMask)
{
    static PFN_vkCmdResetEvent2KHR function;
    if (!function)
        function = (PFN_vkCmdResetEvent2KHR)PortVulkanProcAddress("vkCmdResetEvent2KHR");
    function(commandBuffer, event, stageMask);
}
void VKAPI_CALL vkCmdWaitEvents2KHR(VkCommandBuffer commandBuffer, uint32_t eventCount, const VkEvent* pEvents, const VkDependencyInfo* pDependencyInfos)
{
    static PFN_vkCmdWaitEvents2KHR function;
    if (!function)
        function = (PFN_vkCmdWaitEvents2KHR)PortVulkanProcAddress("vkCmdWaitEvents2KHR");
    function(commandBuffer, eventCount, pEvents, pDependencyInfos);
}
void VKAPI_CALL vkCmdPipelineBarrier2KHR(VkCommandBuffer commandBuffer, const VkDependencyInfo* pDependencyInfo)
{
    static PFN_vkCmdPipelineBarrier2KHR function;
    if (!function)
        function = (PFN_vkCmdPipelineBarrier2KHR)PortVulkanProcAddress("vkCmdPipelineBarrier2KHR");
    function(commandBuffer, pDependencyInfo);
}
void VKAPI_CALL vkCmdWriteTimestamp2KHR(VkCommandBuffer commandBuffer, VkPipelineStageFlags2 stage, VkQueryPool queryPool, uint32_t query)
{
    static PFN_vkCmdWriteTimestamp2KHR function;
    if (!function)
        function = (PFN_vkCmdWriteTimestamp2KHR)PortVulkanProcAddress("vkCmdWriteTimestamp2KHR");
    function(commandBuffer, stage, queryPool, query);
}
VkResult VKAPI_CALL vkQueueSubmit2KHR(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2* pSubmits, VkFence fence)
{
    static PFN_vkQueueSubmit2KHR function;
    if (!function)
        function = (PFN_vkQueueSubmit2KHR)PortVulkanProcAddress("vkQueueSubmit2KHR");
    return function(queue, submitCount, pSubmits, fence);
}
void VKAPI_CALL vkCmdBindIndexBuffer3KHR(VkCommandBuffer commandBuffer, const VkBindIndexBuffer3InfoKHR* pInfo)
{
    static PFN_vkCmdBindIndexBuffer3KHR function;
    if (!function)
        function = (PFN_vkCmdBindIndexBuffer3KHR)PortVulkanProcAddress("vkCmdBindIndexBuffer3KHR");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdBindVertexBuffers3KHR(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBindVertexBuffer3InfoKHR* pBindingInfos)
{
    static PFN_vkCmdBindVertexBuffers3KHR function;
    if (!function)
        function = (PFN_vkCmdBindVertexBuffers3KHR)PortVulkanProcAddress("vkCmdBindVertexBuffers3KHR");
    function(commandBuffer, firstBinding, bindingCount, pBindingInfos);
}
void VKAPI_CALL vkCmdDrawIndirect2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirect2InfoKHR* pInfo)
{
    static PFN_vkCmdDrawIndirect2KHR function;
    if (!function)
        function = (PFN_vkCmdDrawIndirect2KHR)PortVulkanProcAddress("vkCmdDrawIndirect2KHR");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdDrawIndexedIndirect2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirect2InfoKHR* pInfo)
{
    static PFN_vkCmdDrawIndexedIndirect2KHR function;
    if (!function)
        function = (PFN_vkCmdDrawIndexedIndirect2KHR)PortVulkanProcAddress("vkCmdDrawIndexedIndirect2KHR");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdDispatchIndirect2KHR(VkCommandBuffer commandBuffer, const VkDispatchIndirect2InfoKHR* pInfo)
{
    static PFN_vkCmdDispatchIndirect2KHR function;
    if (!function)
        function = (PFN_vkCmdDispatchIndirect2KHR)PortVulkanProcAddress("vkCmdDispatchIndirect2KHR");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdCopyMemoryKHR(VkCommandBuffer commandBuffer, const VkCopyDeviceMemoryInfoKHR* pCopyMemoryInfo)
{
    static PFN_vkCmdCopyMemoryKHR function;
    if (!function)
        function = (PFN_vkCmdCopyMemoryKHR)PortVulkanProcAddress("vkCmdCopyMemoryKHR");
    function(commandBuffer, pCopyMemoryInfo);
}
void VKAPI_CALL vkCmdCopyMemoryToImageKHR(VkCommandBuffer commandBuffer, const VkCopyDeviceMemoryImageInfoKHR* pCopyMemoryInfo)
{
    static PFN_vkCmdCopyMemoryToImageKHR function;
    if (!function)
        function = (PFN_vkCmdCopyMemoryToImageKHR)PortVulkanProcAddress("vkCmdCopyMemoryToImageKHR");
    function(commandBuffer, pCopyMemoryInfo);
}
void VKAPI_CALL vkCmdCopyImageToMemoryKHR(VkCommandBuffer commandBuffer, const VkCopyDeviceMemoryImageInfoKHR* pCopyMemoryInfo)
{
    static PFN_vkCmdCopyImageToMemoryKHR function;
    if (!function)
        function = (PFN_vkCmdCopyImageToMemoryKHR)PortVulkanProcAddress("vkCmdCopyImageToMemoryKHR");
    function(commandBuffer, pCopyMemoryInfo);
}
void VKAPI_CALL vkCmdUpdateMemoryKHR(VkCommandBuffer commandBuffer, const VkDeviceAddressRangeKHR* pDstRange, VkAddressCommandFlagsKHR dstFlags, VkDeviceSize dataSize, const void* pData)
{
    static PFN_vkCmdUpdateMemoryKHR function;
    if (!function)
        function = (PFN_vkCmdUpdateMemoryKHR)PortVulkanProcAddress("vkCmdUpdateMemoryKHR");
    function(commandBuffer, pDstRange, dstFlags, dataSize, pData);
}
void VKAPI_CALL vkCmdFillMemoryKHR(VkCommandBuffer commandBuffer, const VkDeviceAddressRangeKHR* pDstRange, VkAddressCommandFlagsKHR dstFlags, uint32_t data)
{
    static PFN_vkCmdFillMemoryKHR function;
    if (!function)
        function = (PFN_vkCmdFillMemoryKHR)PortVulkanProcAddress("vkCmdFillMemoryKHR");
    function(commandBuffer, pDstRange, dstFlags, data);
}
void VKAPI_CALL vkCmdCopyQueryPoolResultsToMemoryKHR(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, const VkStridedDeviceAddressRangeKHR* pDstRange, VkAddressCommandFlagsKHR dstFlags, VkQueryResultFlags queryResultFlags)
{
    static PFN_vkCmdCopyQueryPoolResultsToMemoryKHR function;
    if (!function)
        function = (PFN_vkCmdCopyQueryPoolResultsToMemoryKHR)PortVulkanProcAddress("vkCmdCopyQueryPoolResultsToMemoryKHR");
    function(commandBuffer, queryPool, firstQuery, queryCount, pDstRange, dstFlags, queryResultFlags);
}
void VKAPI_CALL vkCmdDrawIndirectCount2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirectCount2InfoKHR* pInfo)
{
    static PFN_vkCmdDrawIndirectCount2KHR function;
    if (!function)
        function = (PFN_vkCmdDrawIndirectCount2KHR)PortVulkanProcAddress("vkCmdDrawIndirectCount2KHR");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdDrawIndexedIndirectCount2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirectCount2InfoKHR* pInfo)
{
    static PFN_vkCmdDrawIndexedIndirectCount2KHR function;
    if (!function)
        function = (PFN_vkCmdDrawIndexedIndirectCount2KHR)PortVulkanProcAddress("vkCmdDrawIndexedIndirectCount2KHR");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdBeginConditionalRendering2EXT(VkCommandBuffer commandBuffer, const VkConditionalRenderingBeginInfo2EXT* pConditionalRenderingBegin)
{
    static PFN_vkCmdBeginConditionalRendering2EXT function;
    if (!function)
        function = (PFN_vkCmdBeginConditionalRendering2EXT)PortVulkanProcAddress("vkCmdBeginConditionalRendering2EXT");
    function(commandBuffer, pConditionalRenderingBegin);
}
void VKAPI_CALL vkCmdBindTransformFeedbackBuffers2EXT(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBindTransformFeedbackBuffer2InfoEXT* pBindingInfos)
{
    static PFN_vkCmdBindTransformFeedbackBuffers2EXT function;
    if (!function)
        function = (PFN_vkCmdBindTransformFeedbackBuffers2EXT)PortVulkanProcAddress("vkCmdBindTransformFeedbackBuffers2EXT");
    function(commandBuffer, firstBinding, bindingCount, pBindingInfos);
}
void VKAPI_CALL vkCmdBeginTransformFeedback2EXT(VkCommandBuffer commandBuffer, uint32_t firstCounterRange, uint32_t counterRangeCount, const VkBindTransformFeedbackBuffer2InfoEXT* pCounterInfos)
{
    static PFN_vkCmdBeginTransformFeedback2EXT function;
    if (!function)
        function = (PFN_vkCmdBeginTransformFeedback2EXT)PortVulkanProcAddress("vkCmdBeginTransformFeedback2EXT");
    function(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos);
}
void VKAPI_CALL vkCmdEndTransformFeedback2EXT(VkCommandBuffer commandBuffer, uint32_t firstCounterRange, uint32_t counterRangeCount, const VkBindTransformFeedbackBuffer2InfoEXT* pCounterInfos)
{
    static PFN_vkCmdEndTransformFeedback2EXT function;
    if (!function)
        function = (PFN_vkCmdEndTransformFeedback2EXT)PortVulkanProcAddress("vkCmdEndTransformFeedback2EXT");
    function(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos);
}
void VKAPI_CALL vkCmdDrawIndirectByteCount2EXT(VkCommandBuffer commandBuffer, uint32_t instanceCount, uint32_t firstInstance, const VkBindTransformFeedbackBuffer2InfoEXT* pCounterInfo, uint32_t counterOffset, uint32_t vertexStride)
{
    static PFN_vkCmdDrawIndirectByteCount2EXT function;
    if (!function)
        function = (PFN_vkCmdDrawIndirectByteCount2EXT)PortVulkanProcAddress("vkCmdDrawIndirectByteCount2EXT");
    function(commandBuffer, instanceCount, firstInstance, pCounterInfo, counterOffset, vertexStride);
}
void VKAPI_CALL vkCmdDrawMeshTasksIndirect2EXT(VkCommandBuffer commandBuffer, const VkDrawIndirect2InfoKHR* pInfo)
{
    static PFN_vkCmdDrawMeshTasksIndirect2EXT function;
    if (!function)
        function = (PFN_vkCmdDrawMeshTasksIndirect2EXT)PortVulkanProcAddress("vkCmdDrawMeshTasksIndirect2EXT");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdDrawMeshTasksIndirectCount2EXT(VkCommandBuffer commandBuffer, const VkDrawIndirectCount2InfoKHR* pInfo)
{
    static PFN_vkCmdDrawMeshTasksIndirectCount2EXT function;
    if (!function)
        function = (PFN_vkCmdDrawMeshTasksIndirectCount2EXT)PortVulkanProcAddress("vkCmdDrawMeshTasksIndirectCount2EXT");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdWriteMarkerToMemoryAMD(VkCommandBuffer commandBuffer, const VkMemoryMarkerInfoAMD* pInfo)
{
    static PFN_vkCmdWriteMarkerToMemoryAMD function;
    if (!function)
        function = (PFN_vkCmdWriteMarkerToMemoryAMD)PortVulkanProcAddress("vkCmdWriteMarkerToMemoryAMD");
    function(commandBuffer, pInfo);
}
VkResult VKAPI_CALL vkCreateAccelerationStructure2KHR(VkDevice device, const VkAccelerationStructureCreateInfo2KHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkAccelerationStructureKHR* pAccelerationStructure)
{
    static PFN_vkCreateAccelerationStructure2KHR function;
    if (!function)
        function = (PFN_vkCreateAccelerationStructure2KHR)PortVulkanProcAddress("vkCreateAccelerationStructure2KHR");
    return function(device, pCreateInfo, pAllocator, pAccelerationStructure);
}
void VKAPI_CALL vkCmdCopyBuffer2KHR(VkCommandBuffer commandBuffer, const VkCopyBufferInfo2* pCopyBufferInfo)
{
    static PFN_vkCmdCopyBuffer2KHR function;
    if (!function)
        function = (PFN_vkCmdCopyBuffer2KHR)PortVulkanProcAddress("vkCmdCopyBuffer2KHR");
    function(commandBuffer, pCopyBufferInfo);
}
void VKAPI_CALL vkCmdCopyImage2KHR(VkCommandBuffer commandBuffer, const VkCopyImageInfo2* pCopyImageInfo)
{
    static PFN_vkCmdCopyImage2KHR function;
    if (!function)
        function = (PFN_vkCmdCopyImage2KHR)PortVulkanProcAddress("vkCmdCopyImage2KHR");
    function(commandBuffer, pCopyImageInfo);
}
void VKAPI_CALL vkCmdCopyBufferToImage2KHR(VkCommandBuffer commandBuffer, const VkCopyBufferToImageInfo2* pCopyBufferToImageInfo)
{
    static PFN_vkCmdCopyBufferToImage2KHR function;
    if (!function)
        function = (PFN_vkCmdCopyBufferToImage2KHR)PortVulkanProcAddress("vkCmdCopyBufferToImage2KHR");
    function(commandBuffer, pCopyBufferToImageInfo);
}
void VKAPI_CALL vkCmdCopyImageToBuffer2KHR(VkCommandBuffer commandBuffer, const VkCopyImageToBufferInfo2* pCopyImageToBufferInfo)
{
    static PFN_vkCmdCopyImageToBuffer2KHR function;
    if (!function)
        function = (PFN_vkCmdCopyImageToBuffer2KHR)PortVulkanProcAddress("vkCmdCopyImageToBuffer2KHR");
    function(commandBuffer, pCopyImageToBufferInfo);
}
void VKAPI_CALL vkCmdBlitImage2KHR(VkCommandBuffer commandBuffer, const VkBlitImageInfo2* pBlitImageInfo)
{
    static PFN_vkCmdBlitImage2KHR function;
    if (!function)
        function = (PFN_vkCmdBlitImage2KHR)PortVulkanProcAddress("vkCmdBlitImage2KHR");
    function(commandBuffer, pBlitImageInfo);
}
void VKAPI_CALL vkCmdResolveImage2KHR(VkCommandBuffer commandBuffer, const VkResolveImageInfo2* pResolveImageInfo)
{
    static PFN_vkCmdResolveImage2KHR function;
    if (!function)
        function = (PFN_vkCmdResolveImage2KHR)PortVulkanProcAddress("vkCmdResolveImage2KHR");
    function(commandBuffer, pResolveImageInfo);
}
void VKAPI_CALL vkCmdTraceRaysIndirect2KHR(VkCommandBuffer commandBuffer, VkDeviceAddress indirectDeviceAddress)
{
    static PFN_vkCmdTraceRaysIndirect2KHR function;
    if (!function)
        function = (PFN_vkCmdTraceRaysIndirect2KHR)PortVulkanProcAddress("vkCmdTraceRaysIndirect2KHR");
    function(commandBuffer, indirectDeviceAddress);
}
void VKAPI_CALL vkGetDeviceBufferMemoryRequirementsKHR(VkDevice device, const VkDeviceBufferMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetDeviceBufferMemoryRequirementsKHR function;
    if (!function)
        function = (PFN_vkGetDeviceBufferMemoryRequirementsKHR)PortVulkanProcAddress("vkGetDeviceBufferMemoryRequirementsKHR");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkGetDeviceImageMemoryRequirementsKHR(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetDeviceImageMemoryRequirementsKHR function;
    if (!function)
        function = (PFN_vkGetDeviceImageMemoryRequirementsKHR)PortVulkanProcAddress("vkGetDeviceImageMemoryRequirementsKHR");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkGetDeviceImageSparseMemoryRequirementsKHR(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements)
{
    static PFN_vkGetDeviceImageSparseMemoryRequirementsKHR function;
    if (!function)
        function = (PFN_vkGetDeviceImageSparseMemoryRequirementsKHR)PortVulkanProcAddress("vkGetDeviceImageSparseMemoryRequirementsKHR");
    function(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
void VKAPI_CALL vkCmdBindIndexBuffer2KHR(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkDeviceSize size, VkIndexType indexType)
{
    static PFN_vkCmdBindIndexBuffer2KHR function;
    if (!function)
        function = (PFN_vkCmdBindIndexBuffer2KHR)PortVulkanProcAddress("vkCmdBindIndexBuffer2KHR");
    function(commandBuffer, buffer, offset, size, indexType);
}
void VKAPI_CALL vkGetRenderingAreaGranularityKHR(VkDevice device, const VkRenderingAreaInfo* pRenderingAreaInfo, VkExtent2D* pGranularity)
{
    static PFN_vkGetRenderingAreaGranularityKHR function;
    if (!function)
        function = (PFN_vkGetRenderingAreaGranularityKHR)PortVulkanProcAddress("vkGetRenderingAreaGranularityKHR");
    function(device, pRenderingAreaInfo, pGranularity);
}
void VKAPI_CALL vkGetDeviceImageSubresourceLayoutKHR(VkDevice device, const VkDeviceImageSubresourceInfo* pInfo, VkSubresourceLayout2* pLayout)
{
    static PFN_vkGetDeviceImageSubresourceLayoutKHR function;
    if (!function)
        function = (PFN_vkGetDeviceImageSubresourceLayoutKHR)PortVulkanProcAddress("vkGetDeviceImageSubresourceLayoutKHR");
    function(device, pInfo, pLayout);
}
void VKAPI_CALL vkGetImageSubresourceLayout2KHR(VkDevice device, VkImage image, const VkImageSubresource2* pSubresource, VkSubresourceLayout2* pLayout)
{
    static PFN_vkGetImageSubresourceLayout2KHR function;
    if (!function)
        function = (PFN_vkGetImageSubresourceLayout2KHR)PortVulkanProcAddress("vkGetImageSubresourceLayout2KHR");
    function(device, image, pSubresource, pLayout);
}
VkResult VKAPI_CALL vkWaitForPresent2KHR(VkDevice device, VkSwapchainKHR swapchain, const VkPresentWait2InfoKHR* pPresentWait2Info)
{
    static PFN_vkWaitForPresent2KHR function;
    if (!function)
        function = (PFN_vkWaitForPresent2KHR)PortVulkanProcAddress("vkWaitForPresent2KHR");
    return function(device, swapchain, pPresentWait2Info);
}
VkResult VKAPI_CALL vkCreatePipelineBinariesKHR(VkDevice device, const VkPipelineBinaryCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineBinaryHandlesInfoKHR* pBinaries)
{
    static PFN_vkCreatePipelineBinariesKHR function;
    if (!function)
        function = (PFN_vkCreatePipelineBinariesKHR)PortVulkanProcAddress("vkCreatePipelineBinariesKHR");
    return function(device, pCreateInfo, pAllocator, pBinaries);
}
void VKAPI_CALL vkDestroyPipelineBinaryKHR(VkDevice device, VkPipelineBinaryKHR pipelineBinary, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyPipelineBinaryKHR function;
    if (!function)
        function = (PFN_vkDestroyPipelineBinaryKHR)PortVulkanProcAddress("vkDestroyPipelineBinaryKHR");
    function(device, pipelineBinary, pAllocator);
}
VkResult VKAPI_CALL vkGetPipelineKeyKHR(VkDevice device, const VkPipelineCreateInfoKHR* pPipelineCreateInfo, VkPipelineBinaryKeyKHR* pPipelineKey)
{
    static PFN_vkGetPipelineKeyKHR function;
    if (!function)
        function = (PFN_vkGetPipelineKeyKHR)PortVulkanProcAddress("vkGetPipelineKeyKHR");
    return function(device, pPipelineCreateInfo, pPipelineKey);
}
VkResult VKAPI_CALL vkGetPipelineBinaryDataKHR(VkDevice device, const VkPipelineBinaryDataInfoKHR* pInfo, VkPipelineBinaryKeyKHR* pPipelineBinaryKey, size_t* pPipelineBinaryDataSize, void* pPipelineBinaryData)
{
    static PFN_vkGetPipelineBinaryDataKHR function;
    if (!function)
        function = (PFN_vkGetPipelineBinaryDataKHR)PortVulkanProcAddress("vkGetPipelineBinaryDataKHR");
    return function(device, pInfo, pPipelineBinaryKey, pPipelineBinaryDataSize, pPipelineBinaryData);
}
VkResult VKAPI_CALL vkReleaseCapturedPipelineDataKHR(VkDevice device, const VkReleaseCapturedPipelineDataInfoKHR* pInfo, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkReleaseCapturedPipelineDataKHR function;
    if (!function)
        function = (PFN_vkReleaseCapturedPipelineDataKHR)PortVulkanProcAddress("vkReleaseCapturedPipelineDataKHR");
    return function(device, pInfo, pAllocator);
}
VkResult VKAPI_CALL vkReleaseSwapchainImagesKHR(VkDevice device, const VkReleaseSwapchainImagesInfoKHR* pReleaseInfo)
{
    static PFN_vkReleaseSwapchainImagesKHR function;
    if (!function)
        function = (PFN_vkReleaseSwapchainImagesKHR)PortVulkanProcAddress("vkReleaseSwapchainImagesKHR");
    return function(device, pReleaseInfo);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkCooperativeMatrixPropertiesKHR* pProperties)
{
    static PFN_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR)PortVulkanProcAddress("vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR");
    return function(physicalDevice, pPropertyCount, pProperties);
}
void VKAPI_CALL vkCmdSetLineStippleKHR(VkCommandBuffer commandBuffer, uint32_t lineStippleFactor, uint16_t lineStipplePattern)
{
    static PFN_vkCmdSetLineStippleKHR function;
    if (!function)
        function = (PFN_vkCmdSetLineStippleKHR)PortVulkanProcAddress("vkCmdSetLineStippleKHR");
    function(commandBuffer, lineStippleFactor, lineStipplePattern);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceCalibrateableTimeDomainsKHR(VkPhysicalDevice physicalDevice, uint32_t* pTimeDomainCount, VkTimeDomainKHR* pTimeDomains)
{
    static PFN_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceCalibrateableTimeDomainsKHR)PortVulkanProcAddress("vkGetPhysicalDeviceCalibrateableTimeDomainsKHR");
    return function(physicalDevice, pTimeDomainCount, pTimeDomains);
}
VkResult VKAPI_CALL vkGetCalibratedTimestampsKHR(VkDevice device, uint32_t timestampCount, const VkCalibratedTimestampInfoKHR* pTimestampInfos, uint64_t* pTimestamps, uint64_t* pMaxDeviation)
{
    static PFN_vkGetCalibratedTimestampsKHR function;
    if (!function)
        function = (PFN_vkGetCalibratedTimestampsKHR)PortVulkanProcAddress("vkGetCalibratedTimestampsKHR");
    return function(device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation);
}
void VKAPI_CALL vkCmdBindDescriptorSets2KHR(VkCommandBuffer commandBuffer, const VkBindDescriptorSetsInfo* pBindDescriptorSetsInfo)
{
    static PFN_vkCmdBindDescriptorSets2KHR function;
    if (!function)
        function = (PFN_vkCmdBindDescriptorSets2KHR)PortVulkanProcAddress("vkCmdBindDescriptorSets2KHR");
    function(commandBuffer, pBindDescriptorSetsInfo);
}
void VKAPI_CALL vkCmdPushConstants2KHR(VkCommandBuffer commandBuffer, const VkPushConstantsInfo* pPushConstantsInfo)
{
    static PFN_vkCmdPushConstants2KHR function;
    if (!function)
        function = (PFN_vkCmdPushConstants2KHR)PortVulkanProcAddress("vkCmdPushConstants2KHR");
    function(commandBuffer, pPushConstantsInfo);
}
void VKAPI_CALL vkCmdPushDescriptorSet2KHR(VkCommandBuffer commandBuffer, const VkPushDescriptorSetInfo* pPushDescriptorSetInfo)
{
    static PFN_vkCmdPushDescriptorSet2KHR function;
    if (!function)
        function = (PFN_vkCmdPushDescriptorSet2KHR)PortVulkanProcAddress("vkCmdPushDescriptorSet2KHR");
    function(commandBuffer, pPushDescriptorSetInfo);
}
void VKAPI_CALL vkCmdPushDescriptorSetWithTemplate2KHR(VkCommandBuffer commandBuffer, const VkPushDescriptorSetWithTemplateInfo* pPushDescriptorSetWithTemplateInfo)
{
    static PFN_vkCmdPushDescriptorSetWithTemplate2KHR function;
    if (!function)
        function = (PFN_vkCmdPushDescriptorSetWithTemplate2KHR)PortVulkanProcAddress("vkCmdPushDescriptorSetWithTemplate2KHR");
    function(commandBuffer, pPushDescriptorSetWithTemplateInfo);
}
void VKAPI_CALL vkCmdSetDescriptorBufferOffsets2EXT(VkCommandBuffer commandBuffer, const VkSetDescriptorBufferOffsetsInfoEXT* pSetDescriptorBufferOffsetsInfo)
{
    static PFN_vkCmdSetDescriptorBufferOffsets2EXT function;
    if (!function)
        function = (PFN_vkCmdSetDescriptorBufferOffsets2EXT)PortVulkanProcAddress("vkCmdSetDescriptorBufferOffsets2EXT");
    function(commandBuffer, pSetDescriptorBufferOffsetsInfo);
}
void VKAPI_CALL vkCmdBindDescriptorBufferEmbeddedSamplers2EXT(VkCommandBuffer commandBuffer, const VkBindDescriptorBufferEmbeddedSamplersInfoEXT* pBindDescriptorBufferEmbeddedSamplersInfo)
{
    static PFN_vkCmdBindDescriptorBufferEmbeddedSamplers2EXT function;
    if (!function)
        function = (PFN_vkCmdBindDescriptorBufferEmbeddedSamplers2EXT)PortVulkanProcAddress("vkCmdBindDescriptorBufferEmbeddedSamplers2EXT");
    function(commandBuffer, pBindDescriptorBufferEmbeddedSamplersInfo);
}
void VKAPI_CALL vkCmdCopyMemoryIndirectKHR(VkCommandBuffer commandBuffer, const VkCopyMemoryIndirectInfoKHR* pCopyMemoryIndirectInfo)
{
    static PFN_vkCmdCopyMemoryIndirectKHR function;
    if (!function)
        function = (PFN_vkCmdCopyMemoryIndirectKHR)PortVulkanProcAddress("vkCmdCopyMemoryIndirectKHR");
    function(commandBuffer, pCopyMemoryIndirectInfo);
}
void VKAPI_CALL vkCmdCopyMemoryToImageIndirectKHR(VkCommandBuffer commandBuffer, const VkCopyMemoryToImageIndirectInfoKHR* pCopyMemoryToImageIndirectInfo)
{
    static PFN_vkCmdCopyMemoryToImageIndirectKHR function;
    if (!function)
        function = (PFN_vkCmdCopyMemoryToImageIndirectKHR)PortVulkanProcAddress("vkCmdCopyMemoryToImageIndirectKHR");
    function(commandBuffer, pCopyMemoryToImageIndirectInfo);
}
VkResult VKAPI_CALL vkGetDeviceFaultReportsKHR(VkDevice device, uint64_t timeout, uint32_t* pFaultCounts, VkDeviceFaultInfoKHR* pFaultInfo)
{
    static PFN_vkGetDeviceFaultReportsKHR function;
    if (!function)
        function = (PFN_vkGetDeviceFaultReportsKHR)PortVulkanProcAddress("vkGetDeviceFaultReportsKHR");
    return function(device, timeout, pFaultCounts, pFaultInfo);
}
VkResult VKAPI_CALL vkGetDeviceFaultDebugInfoKHR(VkDevice device, VkDeviceFaultDebugInfoKHR* pDebugInfo)
{
    static PFN_vkGetDeviceFaultDebugInfoKHR function;
    if (!function)
        function = (PFN_vkGetDeviceFaultDebugInfoKHR)PortVulkanProcAddress("vkGetDeviceFaultDebugInfoKHR");
    return function(device, pDebugInfo);
}
void VKAPI_CALL vkCmdEndRendering2KHR(VkCommandBuffer commandBuffer, const VkRenderingEndInfoKHR* pRenderingEndInfo)
{
    static PFN_vkCmdEndRendering2KHR function;
    if (!function)
        function = (PFN_vkCmdEndRendering2KHR)PortVulkanProcAddress("vkCmdEndRendering2KHR");
    function(commandBuffer, pRenderingEndInfo);
}
VkResult VKAPI_CALL vkCreateDebugReportCallbackEXT(VkInstance instance, const VkDebugReportCallbackCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugReportCallbackEXT* pCallback)
{
    static PFN_vkCreateDebugReportCallbackEXT function;
    if (!function)
        function = (PFN_vkCreateDebugReportCallbackEXT)PortVulkanProcAddress("vkCreateDebugReportCallbackEXT");
    return function(instance, pCreateInfo, pAllocator, pCallback);
}
void VKAPI_CALL vkDestroyDebugReportCallbackEXT(VkInstance instance, VkDebugReportCallbackEXT callback, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyDebugReportCallbackEXT function;
    if (!function)
        function = (PFN_vkDestroyDebugReportCallbackEXT)PortVulkanProcAddress("vkDestroyDebugReportCallbackEXT");
    function(instance, callback, pAllocator);
}
void VKAPI_CALL vkDebugReportMessageEXT(VkInstance instance, VkDebugReportFlagsEXT flags, VkDebugReportObjectTypeEXT objectType, uint64_t object, size_t location, int32_t messageCode, const char* pLayerPrefix, const char* pMessage)
{
    static PFN_vkDebugReportMessageEXT function;
    if (!function)
        function = (PFN_vkDebugReportMessageEXT)PortVulkanProcAddress("vkDebugReportMessageEXT");
    function(instance, flags, objectType, object, location, messageCode, pLayerPrefix, pMessage);
}
VkResult VKAPI_CALL vkDebugMarkerSetObjectTagEXT(VkDevice device, const VkDebugMarkerObjectTagInfoEXT* pTagInfo)
{
    static PFN_vkDebugMarkerSetObjectTagEXT function;
    if (!function)
        function = (PFN_vkDebugMarkerSetObjectTagEXT)PortVulkanProcAddress("vkDebugMarkerSetObjectTagEXT");
    return function(device, pTagInfo);
}
VkResult VKAPI_CALL vkDebugMarkerSetObjectNameEXT(VkDevice device, const VkDebugMarkerObjectNameInfoEXT* pNameInfo)
{
    static PFN_vkDebugMarkerSetObjectNameEXT function;
    if (!function)
        function = (PFN_vkDebugMarkerSetObjectNameEXT)PortVulkanProcAddress("vkDebugMarkerSetObjectNameEXT");
    return function(device, pNameInfo);
}
void VKAPI_CALL vkCmdDebugMarkerBeginEXT(VkCommandBuffer commandBuffer, const VkDebugMarkerMarkerInfoEXT* pMarkerInfo)
{
    static PFN_vkCmdDebugMarkerBeginEXT function;
    if (!function)
        function = (PFN_vkCmdDebugMarkerBeginEXT)PortVulkanProcAddress("vkCmdDebugMarkerBeginEXT");
    function(commandBuffer, pMarkerInfo);
}
void VKAPI_CALL vkCmdDebugMarkerEndEXT(VkCommandBuffer commandBuffer)
{
    static PFN_vkCmdDebugMarkerEndEXT function;
    if (!function)
        function = (PFN_vkCmdDebugMarkerEndEXT)PortVulkanProcAddress("vkCmdDebugMarkerEndEXT");
    function(commandBuffer);
}
void VKAPI_CALL vkCmdDebugMarkerInsertEXT(VkCommandBuffer commandBuffer, const VkDebugMarkerMarkerInfoEXT* pMarkerInfo)
{
    static PFN_vkCmdDebugMarkerInsertEXT function;
    if (!function)
        function = (PFN_vkCmdDebugMarkerInsertEXT)PortVulkanProcAddress("vkCmdDebugMarkerInsertEXT");
    function(commandBuffer, pMarkerInfo);
}
void VKAPI_CALL vkCmdBindTransformFeedbackBuffersEXT(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets, const VkDeviceSize* pSizes)
{
    static PFN_vkCmdBindTransformFeedbackBuffersEXT function;
    if (!function)
        function = (PFN_vkCmdBindTransformFeedbackBuffersEXT)PortVulkanProcAddress("vkCmdBindTransformFeedbackBuffersEXT");
    function(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes);
}
void VKAPI_CALL vkCmdBeginTransformFeedbackEXT(VkCommandBuffer commandBuffer, uint32_t firstCounterBuffer, uint32_t counterBufferCount, const VkBuffer* pCounterBuffers, const VkDeviceSize* pCounterBufferOffsets)
{
    static PFN_vkCmdBeginTransformFeedbackEXT function;
    if (!function)
        function = (PFN_vkCmdBeginTransformFeedbackEXT)PortVulkanProcAddress("vkCmdBeginTransformFeedbackEXT");
    function(commandBuffer, firstCounterBuffer, counterBufferCount, pCounterBuffers, pCounterBufferOffsets);
}
void VKAPI_CALL vkCmdEndTransformFeedbackEXT(VkCommandBuffer commandBuffer, uint32_t firstCounterBuffer, uint32_t counterBufferCount, const VkBuffer* pCounterBuffers, const VkDeviceSize* pCounterBufferOffsets)
{
    static PFN_vkCmdEndTransformFeedbackEXT function;
    if (!function)
        function = (PFN_vkCmdEndTransformFeedbackEXT)PortVulkanProcAddress("vkCmdEndTransformFeedbackEXT");
    function(commandBuffer, firstCounterBuffer, counterBufferCount, pCounterBuffers, pCounterBufferOffsets);
}
void VKAPI_CALL vkCmdBeginQueryIndexedEXT(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, VkQueryControlFlags flags, uint32_t index)
{
    static PFN_vkCmdBeginQueryIndexedEXT function;
    if (!function)
        function = (PFN_vkCmdBeginQueryIndexedEXT)PortVulkanProcAddress("vkCmdBeginQueryIndexedEXT");
    function(commandBuffer, queryPool, query, flags, index);
}
void VKAPI_CALL vkCmdEndQueryIndexedEXT(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, uint32_t index)
{
    static PFN_vkCmdEndQueryIndexedEXT function;
    if (!function)
        function = (PFN_vkCmdEndQueryIndexedEXT)PortVulkanProcAddress("vkCmdEndQueryIndexedEXT");
    function(commandBuffer, queryPool, query, index);
}
void VKAPI_CALL vkCmdDrawIndirectByteCountEXT(VkCommandBuffer commandBuffer, uint32_t instanceCount, uint32_t firstInstance, VkBuffer counterBuffer, VkDeviceSize counterBufferOffset, uint32_t counterOffset, uint32_t vertexStride)
{
    static PFN_vkCmdDrawIndirectByteCountEXT function;
    if (!function)
        function = (PFN_vkCmdDrawIndirectByteCountEXT)PortVulkanProcAddress("vkCmdDrawIndirectByteCountEXT");
    function(commandBuffer, instanceCount, firstInstance, counterBuffer, counterBufferOffset, counterOffset, vertexStride);
}
VkResult VKAPI_CALL vkCreateCuModuleNVX(VkDevice device, const VkCuModuleCreateInfoNVX* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCuModuleNVX* pModule)
{
    static PFN_vkCreateCuModuleNVX function;
    if (!function)
        function = (PFN_vkCreateCuModuleNVX)PortVulkanProcAddress("vkCreateCuModuleNVX");
    return function(device, pCreateInfo, pAllocator, pModule);
}
VkResult VKAPI_CALL vkCreateCuFunctionNVX(VkDevice device, const VkCuFunctionCreateInfoNVX* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCuFunctionNVX* pFunction)
{
    static PFN_vkCreateCuFunctionNVX function;
    if (!function)
        function = (PFN_vkCreateCuFunctionNVX)PortVulkanProcAddress("vkCreateCuFunctionNVX");
    return function(device, pCreateInfo, pAllocator, pFunction);
}
void VKAPI_CALL vkDestroyCuModuleNVX(VkDevice device, VkCuModuleNVX module, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyCuModuleNVX function;
    if (!function)
        function = (PFN_vkDestroyCuModuleNVX)PortVulkanProcAddress("vkDestroyCuModuleNVX");
    function(device, module, pAllocator);
}
void VKAPI_CALL vkDestroyCuFunctionNVX(VkDevice device, VkCuFunctionNVX function, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyCuFunctionNVX function;
    if (!function)
        function = (PFN_vkDestroyCuFunctionNVX)PortVulkanProcAddress("vkDestroyCuFunctionNVX");
    function(device, function, pAllocator);
}
void VKAPI_CALL vkCmdCuLaunchKernelNVX(VkCommandBuffer commandBuffer, const VkCuLaunchInfoNVX* pLaunchInfo)
{
    static PFN_vkCmdCuLaunchKernelNVX function;
    if (!function)
        function = (PFN_vkCmdCuLaunchKernelNVX)PortVulkanProcAddress("vkCmdCuLaunchKernelNVX");
    function(commandBuffer, pLaunchInfo);
}
uint32_t VKAPI_CALL vkGetImageViewHandleNVX(VkDevice device, const VkImageViewHandleInfoNVX* pInfo)
{
    static PFN_vkGetImageViewHandleNVX function;
    if (!function)
        function = (PFN_vkGetImageViewHandleNVX)PortVulkanProcAddress("vkGetImageViewHandleNVX");
    return function(device, pInfo);
}
uint64_t VKAPI_CALL vkGetImageViewHandle64NVX(VkDevice device, const VkImageViewHandleInfoNVX* pInfo)
{
    static PFN_vkGetImageViewHandle64NVX function;
    if (!function)
        function = (PFN_vkGetImageViewHandle64NVX)PortVulkanProcAddress("vkGetImageViewHandle64NVX");
    return function(device, pInfo);
}
VkResult VKAPI_CALL vkGetImageViewAddressNVX(VkDevice device, VkImageView imageView, VkImageViewAddressPropertiesNVX* pProperties)
{
    static PFN_vkGetImageViewAddressNVX function;
    if (!function)
        function = (PFN_vkGetImageViewAddressNVX)PortVulkanProcAddress("vkGetImageViewAddressNVX");
    return function(device, imageView, pProperties);
}
uint64_t VKAPI_CALL vkGetDeviceCombinedImageSamplerIndexNVX(VkDevice device, uint64_t imageViewIndex, uint64_t samplerIndex)
{
    static PFN_vkGetDeviceCombinedImageSamplerIndexNVX function;
    if (!function)
        function = (PFN_vkGetDeviceCombinedImageSamplerIndexNVX)PortVulkanProcAddress("vkGetDeviceCombinedImageSamplerIndexNVX");
    return function(device, imageViewIndex, samplerIndex);
}
void VKAPI_CALL vkCmdDrawIndirectCountAMD(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride)
{
    static PFN_vkCmdDrawIndirectCountAMD function;
    if (!function)
        function = (PFN_vkCmdDrawIndirectCountAMD)PortVulkanProcAddress("vkCmdDrawIndirectCountAMD");
    function(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
void VKAPI_CALL vkCmdDrawIndexedIndirectCountAMD(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride)
{
    static PFN_vkCmdDrawIndexedIndirectCountAMD function;
    if (!function)
        function = (PFN_vkCmdDrawIndexedIndirectCountAMD)PortVulkanProcAddress("vkCmdDrawIndexedIndirectCountAMD");
    function(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VkResult VKAPI_CALL vkGetShaderInfoAMD(VkDevice device, VkPipeline pipeline, VkShaderStageFlagBits shaderStage, VkShaderInfoTypeAMD infoType, size_t* pInfoSize, void* pInfo)
{
    static PFN_vkGetShaderInfoAMD function;
    if (!function)
        function = (PFN_vkGetShaderInfoAMD)PortVulkanProcAddress("vkGetShaderInfoAMD");
    return function(device, pipeline, shaderStage, infoType, pInfoSize, pInfo);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceExternalImageFormatPropertiesNV(VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type, VkImageTiling tiling, VkImageUsageFlags usage, VkImageCreateFlags flags, VkExternalMemoryHandleTypeFlagsNV externalHandleType, VkExternalImageFormatPropertiesNV* pExternalImageFormatProperties)
{
    static PFN_vkGetPhysicalDeviceExternalImageFormatPropertiesNV function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceExternalImageFormatPropertiesNV)PortVulkanProcAddress("vkGetPhysicalDeviceExternalImageFormatPropertiesNV");
    return function(physicalDevice, format, type, tiling, usage, flags, externalHandleType, pExternalImageFormatProperties);
}
void VKAPI_CALL vkCmdBeginConditionalRenderingEXT(VkCommandBuffer commandBuffer, const VkConditionalRenderingBeginInfoEXT* pConditionalRenderingBegin)
{
    static PFN_vkCmdBeginConditionalRenderingEXT function;
    if (!function)
        function = (PFN_vkCmdBeginConditionalRenderingEXT)PortVulkanProcAddress("vkCmdBeginConditionalRenderingEXT");
    function(commandBuffer, pConditionalRenderingBegin);
}
void VKAPI_CALL vkCmdEndConditionalRenderingEXT(VkCommandBuffer commandBuffer)
{
    static PFN_vkCmdEndConditionalRenderingEXT function;
    if (!function)
        function = (PFN_vkCmdEndConditionalRenderingEXT)PortVulkanProcAddress("vkCmdEndConditionalRenderingEXT");
    function(commandBuffer);
}
void VKAPI_CALL vkCmdSetViewportWScalingNV(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewportWScalingNV* pViewportWScalings)
{
    static PFN_vkCmdSetViewportWScalingNV function;
    if (!function)
        function = (PFN_vkCmdSetViewportWScalingNV)PortVulkanProcAddress("vkCmdSetViewportWScalingNV");
    function(commandBuffer, firstViewport, viewportCount, pViewportWScalings);
}
VkResult VKAPI_CALL vkReleaseDisplayEXT(VkPhysicalDevice physicalDevice, VkDisplayKHR display)
{
    static PFN_vkReleaseDisplayEXT function;
    if (!function)
        function = (PFN_vkReleaseDisplayEXT)PortVulkanProcAddress("vkReleaseDisplayEXT");
    return function(physicalDevice, display);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilities2EXT(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkSurfaceCapabilities2EXT* pSurfaceCapabilities)
{
    static PFN_vkGetPhysicalDeviceSurfaceCapabilities2EXT function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSurfaceCapabilities2EXT)PortVulkanProcAddress("vkGetPhysicalDeviceSurfaceCapabilities2EXT");
    return function(physicalDevice, surface, pSurfaceCapabilities);
}
VkResult VKAPI_CALL vkDisplayPowerControlEXT(VkDevice device, VkDisplayKHR display, const VkDisplayPowerInfoEXT* pDisplayPowerInfo)
{
    static PFN_vkDisplayPowerControlEXT function;
    if (!function)
        function = (PFN_vkDisplayPowerControlEXT)PortVulkanProcAddress("vkDisplayPowerControlEXT");
    return function(device, display, pDisplayPowerInfo);
}
VkResult VKAPI_CALL vkRegisterDeviceEventEXT(VkDevice device, const VkDeviceEventInfoEXT* pDeviceEventInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence)
{
    static PFN_vkRegisterDeviceEventEXT function;
    if (!function)
        function = (PFN_vkRegisterDeviceEventEXT)PortVulkanProcAddress("vkRegisterDeviceEventEXT");
    return function(device, pDeviceEventInfo, pAllocator, pFence);
}
VkResult VKAPI_CALL vkRegisterDisplayEventEXT(VkDevice device, VkDisplayKHR display, const VkDisplayEventInfoEXT* pDisplayEventInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence)
{
    static PFN_vkRegisterDisplayEventEXT function;
    if (!function)
        function = (PFN_vkRegisterDisplayEventEXT)PortVulkanProcAddress("vkRegisterDisplayEventEXT");
    return function(device, display, pDisplayEventInfo, pAllocator, pFence);
}
VkResult VKAPI_CALL vkGetSwapchainCounterEXT(VkDevice device, VkSwapchainKHR swapchain, VkSurfaceCounterFlagBitsEXT counter, uint64_t* pCounterValue)
{
    static PFN_vkGetSwapchainCounterEXT function;
    if (!function)
        function = (PFN_vkGetSwapchainCounterEXT)PortVulkanProcAddress("vkGetSwapchainCounterEXT");
    return function(device, swapchain, counter, pCounterValue);
}
VkResult VKAPI_CALL vkGetRefreshCycleDurationGOOGLE(VkDevice device, VkSwapchainKHR swapchain, VkRefreshCycleDurationGOOGLE* pDisplayTimingProperties)
{
    static PFN_vkGetRefreshCycleDurationGOOGLE function;
    if (!function)
        function = (PFN_vkGetRefreshCycleDurationGOOGLE)PortVulkanProcAddress("vkGetRefreshCycleDurationGOOGLE");
    return function(device, swapchain, pDisplayTimingProperties);
}
VkResult VKAPI_CALL vkGetPastPresentationTimingGOOGLE(VkDevice device, VkSwapchainKHR swapchain, uint32_t* pPresentationTimingCount, VkPastPresentationTimingGOOGLE* pPresentationTimings)
{
    static PFN_vkGetPastPresentationTimingGOOGLE function;
    if (!function)
        function = (PFN_vkGetPastPresentationTimingGOOGLE)PortVulkanProcAddress("vkGetPastPresentationTimingGOOGLE");
    return function(device, swapchain, pPresentationTimingCount, pPresentationTimings);
}
void VKAPI_CALL vkCmdSetDiscardRectangleEXT(VkCommandBuffer commandBuffer, uint32_t firstDiscardRectangle, uint32_t discardRectangleCount, const VkRect2D* pDiscardRectangles)
{
    static PFN_vkCmdSetDiscardRectangleEXT function;
    if (!function)
        function = (PFN_vkCmdSetDiscardRectangleEXT)PortVulkanProcAddress("vkCmdSetDiscardRectangleEXT");
    function(commandBuffer, firstDiscardRectangle, discardRectangleCount, pDiscardRectangles);
}
void VKAPI_CALL vkCmdSetDiscardRectangleEnableEXT(VkCommandBuffer commandBuffer, VkBool32 discardRectangleEnable)
{
    static PFN_vkCmdSetDiscardRectangleEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetDiscardRectangleEnableEXT)PortVulkanProcAddress("vkCmdSetDiscardRectangleEnableEXT");
    function(commandBuffer, discardRectangleEnable);
}
void VKAPI_CALL vkCmdSetDiscardRectangleModeEXT(VkCommandBuffer commandBuffer, VkDiscardRectangleModeEXT discardRectangleMode)
{
    static PFN_vkCmdSetDiscardRectangleModeEXT function;
    if (!function)
        function = (PFN_vkCmdSetDiscardRectangleModeEXT)PortVulkanProcAddress("vkCmdSetDiscardRectangleModeEXT");
    function(commandBuffer, discardRectangleMode);
}
void VKAPI_CALL vkSetHdrMetadataEXT(VkDevice device, uint32_t swapchainCount, const VkSwapchainKHR* pSwapchains, const VkHdrMetadataEXT* pMetadata)
{
    static PFN_vkSetHdrMetadataEXT function;
    if (!function)
        function = (PFN_vkSetHdrMetadataEXT)PortVulkanProcAddress("vkSetHdrMetadataEXT");
    function(device, swapchainCount, pSwapchains, pMetadata);
}
VkResult VKAPI_CALL vkSetDebugUtilsObjectNameEXT(VkDevice device, const VkDebugUtilsObjectNameInfoEXT* pNameInfo)
{
    static PFN_vkSetDebugUtilsObjectNameEXT function;
    if (!function)
        function = (PFN_vkSetDebugUtilsObjectNameEXT)PortVulkanProcAddress("vkSetDebugUtilsObjectNameEXT");
    return function(device, pNameInfo);
}
VkResult VKAPI_CALL vkSetDebugUtilsObjectTagEXT(VkDevice device, const VkDebugUtilsObjectTagInfoEXT* pTagInfo)
{
    static PFN_vkSetDebugUtilsObjectTagEXT function;
    if (!function)
        function = (PFN_vkSetDebugUtilsObjectTagEXT)PortVulkanProcAddress("vkSetDebugUtilsObjectTagEXT");
    return function(device, pTagInfo);
}
void VKAPI_CALL vkQueueBeginDebugUtilsLabelEXT(VkQueue queue, const VkDebugUtilsLabelEXT* pLabelInfo)
{
    static PFN_vkQueueBeginDebugUtilsLabelEXT function;
    if (!function)
        function = (PFN_vkQueueBeginDebugUtilsLabelEXT)PortVulkanProcAddress("vkQueueBeginDebugUtilsLabelEXT");
    function(queue, pLabelInfo);
}
void VKAPI_CALL vkQueueEndDebugUtilsLabelEXT(VkQueue queue)
{
    static PFN_vkQueueEndDebugUtilsLabelEXT function;
    if (!function)
        function = (PFN_vkQueueEndDebugUtilsLabelEXT)PortVulkanProcAddress("vkQueueEndDebugUtilsLabelEXT");
    function(queue);
}
void VKAPI_CALL vkQueueInsertDebugUtilsLabelEXT(VkQueue queue, const VkDebugUtilsLabelEXT* pLabelInfo)
{
    static PFN_vkQueueInsertDebugUtilsLabelEXT function;
    if (!function)
        function = (PFN_vkQueueInsertDebugUtilsLabelEXT)PortVulkanProcAddress("vkQueueInsertDebugUtilsLabelEXT");
    function(queue, pLabelInfo);
}
void VKAPI_CALL vkCmdBeginDebugUtilsLabelEXT(VkCommandBuffer commandBuffer, const VkDebugUtilsLabelEXT* pLabelInfo)
{
    static PFN_vkCmdBeginDebugUtilsLabelEXT function;
    if (!function)
        function = (PFN_vkCmdBeginDebugUtilsLabelEXT)PortVulkanProcAddress("vkCmdBeginDebugUtilsLabelEXT");
    function(commandBuffer, pLabelInfo);
}
void VKAPI_CALL vkCmdEndDebugUtilsLabelEXT(VkCommandBuffer commandBuffer)
{
    static PFN_vkCmdEndDebugUtilsLabelEXT function;
    if (!function)
        function = (PFN_vkCmdEndDebugUtilsLabelEXT)PortVulkanProcAddress("vkCmdEndDebugUtilsLabelEXT");
    function(commandBuffer);
}
void VKAPI_CALL vkCmdInsertDebugUtilsLabelEXT(VkCommandBuffer commandBuffer, const VkDebugUtilsLabelEXT* pLabelInfo)
{
    static PFN_vkCmdInsertDebugUtilsLabelEXT function;
    if (!function)
        function = (PFN_vkCmdInsertDebugUtilsLabelEXT)PortVulkanProcAddress("vkCmdInsertDebugUtilsLabelEXT");
    function(commandBuffer, pLabelInfo);
}
VkResult VKAPI_CALL vkCreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pMessenger)
{
    static PFN_vkCreateDebugUtilsMessengerEXT function;
    if (!function)
        function = (PFN_vkCreateDebugUtilsMessengerEXT)PortVulkanProcAddress("vkCreateDebugUtilsMessengerEXT");
    return function(instance, pCreateInfo, pAllocator, pMessenger);
}
void VKAPI_CALL vkDestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT messenger, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyDebugUtilsMessengerEXT function;
    if (!function)
        function = (PFN_vkDestroyDebugUtilsMessengerEXT)PortVulkanProcAddress("vkDestroyDebugUtilsMessengerEXT");
    function(instance, messenger, pAllocator);
}
void VKAPI_CALL vkSubmitDebugUtilsMessageEXT(VkInstance instance, VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageTypes, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData)
{
    static PFN_vkSubmitDebugUtilsMessageEXT function;
    if (!function)
        function = (PFN_vkSubmitDebugUtilsMessageEXT)PortVulkanProcAddress("vkSubmitDebugUtilsMessageEXT");
    function(instance, messageSeverity, messageTypes, pCallbackData);
}
VkResult VKAPI_CALL vkCreateGpaSessionAMD(VkDevice device, const VkGpaSessionCreateInfoAMD* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkGpaSessionAMD* pGpaSession)
{
    static PFN_vkCreateGpaSessionAMD function;
    if (!function)
        function = (PFN_vkCreateGpaSessionAMD)PortVulkanProcAddress("vkCreateGpaSessionAMD");
    return function(device, pCreateInfo, pAllocator, pGpaSession);
}
void VKAPI_CALL vkDestroyGpaSessionAMD(VkDevice device, VkGpaSessionAMD gpaSession, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyGpaSessionAMD function;
    if (!function)
        function = (PFN_vkDestroyGpaSessionAMD)PortVulkanProcAddress("vkDestroyGpaSessionAMD");
    function(device, gpaSession, pAllocator);
}
VkResult VKAPI_CALL vkSetGpaDeviceClockModeAMD(VkDevice device, VkGpaDeviceClockModeInfoAMD* pInfo)
{
    static PFN_vkSetGpaDeviceClockModeAMD function;
    if (!function)
        function = (PFN_vkSetGpaDeviceClockModeAMD)PortVulkanProcAddress("vkSetGpaDeviceClockModeAMD");
    return function(device, pInfo);
}
VkResult VKAPI_CALL vkGetGpaDeviceClockInfoAMD(VkDevice device, VkGpaDeviceGetClockInfoAMD* pInfo)
{
    static PFN_vkGetGpaDeviceClockInfoAMD function;
    if (!function)
        function = (PFN_vkGetGpaDeviceClockInfoAMD)PortVulkanProcAddress("vkGetGpaDeviceClockInfoAMD");
    return function(device, pInfo);
}
VkResult VKAPI_CALL vkCmdBeginGpaSessionAMD(VkCommandBuffer commandBuffer, VkGpaSessionAMD gpaSession)
{
    static PFN_vkCmdBeginGpaSessionAMD function;
    if (!function)
        function = (PFN_vkCmdBeginGpaSessionAMD)PortVulkanProcAddress("vkCmdBeginGpaSessionAMD");
    return function(commandBuffer, gpaSession);
}
VkResult VKAPI_CALL vkCmdEndGpaSessionAMD(VkCommandBuffer commandBuffer, VkGpaSessionAMD gpaSession)
{
    static PFN_vkCmdEndGpaSessionAMD function;
    if (!function)
        function = (PFN_vkCmdEndGpaSessionAMD)PortVulkanProcAddress("vkCmdEndGpaSessionAMD");
    return function(commandBuffer, gpaSession);
}
VkResult VKAPI_CALL vkCmdBeginGpaSampleAMD(VkCommandBuffer commandBuffer, VkGpaSessionAMD gpaSession, const VkGpaSampleBeginInfoAMD* pGpaSampleBeginInfo, uint32_t* pSampleID)
{
    static PFN_vkCmdBeginGpaSampleAMD function;
    if (!function)
        function = (PFN_vkCmdBeginGpaSampleAMD)PortVulkanProcAddress("vkCmdBeginGpaSampleAMD");
    return function(commandBuffer, gpaSession, pGpaSampleBeginInfo, pSampleID);
}
void VKAPI_CALL vkCmdEndGpaSampleAMD(VkCommandBuffer commandBuffer, VkGpaSessionAMD gpaSession, uint32_t sampleID)
{
    static PFN_vkCmdEndGpaSampleAMD function;
    if (!function)
        function = (PFN_vkCmdEndGpaSampleAMD)PortVulkanProcAddress("vkCmdEndGpaSampleAMD");
    function(commandBuffer, gpaSession, sampleID);
}
VkResult VKAPI_CALL vkGetGpaSessionStatusAMD(VkDevice device, VkGpaSessionAMD gpaSession)
{
    static PFN_vkGetGpaSessionStatusAMD function;
    if (!function)
        function = (PFN_vkGetGpaSessionStatusAMD)PortVulkanProcAddress("vkGetGpaSessionStatusAMD");
    return function(device, gpaSession);
}
VkResult VKAPI_CALL vkGetGpaSessionResultsAMD(VkDevice device, VkGpaSessionAMD gpaSession, uint32_t sampleID, size_t* pSizeInBytes, void* pData)
{
    static PFN_vkGetGpaSessionResultsAMD function;
    if (!function)
        function = (PFN_vkGetGpaSessionResultsAMD)PortVulkanProcAddress("vkGetGpaSessionResultsAMD");
    return function(device, gpaSession, sampleID, pSizeInBytes, pData);
}
VkResult VKAPI_CALL vkResetGpaSessionAMD(VkDevice device, VkGpaSessionAMD gpaSession)
{
    static PFN_vkResetGpaSessionAMD function;
    if (!function)
        function = (PFN_vkResetGpaSessionAMD)PortVulkanProcAddress("vkResetGpaSessionAMD");
    return function(device, gpaSession);
}
void VKAPI_CALL vkCmdCopyGpaSessionResultsAMD(VkCommandBuffer commandBuffer, VkGpaSessionAMD gpaSession)
{
    static PFN_vkCmdCopyGpaSessionResultsAMD function;
    if (!function)
        function = (PFN_vkCmdCopyGpaSessionResultsAMD)PortVulkanProcAddress("vkCmdCopyGpaSessionResultsAMD");
    function(commandBuffer, gpaSession);
}
VkResult VKAPI_CALL vkWriteSamplerDescriptorsEXT(VkDevice device, uint32_t samplerCount, const VkSamplerCreateInfo* pSamplers, const VkHostAddressRangeEXT* pDescriptors)
{
    static PFN_vkWriteSamplerDescriptorsEXT function;
    if (!function)
        function = (PFN_vkWriteSamplerDescriptorsEXT)PortVulkanProcAddress("vkWriteSamplerDescriptorsEXT");
    return function(device, samplerCount, pSamplers, pDescriptors);
}
VkResult VKAPI_CALL vkWriteResourceDescriptorsEXT(VkDevice device, uint32_t resourceCount, const VkResourceDescriptorInfoEXT* pResources, const VkHostAddressRangeEXT* pDescriptors)
{
    static PFN_vkWriteResourceDescriptorsEXT function;
    if (!function)
        function = (PFN_vkWriteResourceDescriptorsEXT)PortVulkanProcAddress("vkWriteResourceDescriptorsEXT");
    return function(device, resourceCount, pResources, pDescriptors);
}
void VKAPI_CALL vkCmdBindSamplerHeapEXT(VkCommandBuffer commandBuffer, const VkBindHeapInfoEXT* pBindInfo)
{
    static PFN_vkCmdBindSamplerHeapEXT function;
    if (!function)
        function = (PFN_vkCmdBindSamplerHeapEXT)PortVulkanProcAddress("vkCmdBindSamplerHeapEXT");
    function(commandBuffer, pBindInfo);
}
void VKAPI_CALL vkCmdBindResourceHeapEXT(VkCommandBuffer commandBuffer, const VkBindHeapInfoEXT* pBindInfo)
{
    static PFN_vkCmdBindResourceHeapEXT function;
    if (!function)
        function = (PFN_vkCmdBindResourceHeapEXT)PortVulkanProcAddress("vkCmdBindResourceHeapEXT");
    function(commandBuffer, pBindInfo);
}
void VKAPI_CALL vkCmdPushDataEXT(VkCommandBuffer commandBuffer, const VkPushDataInfoEXT* pPushDataInfo)
{
    static PFN_vkCmdPushDataEXT function;
    if (!function)
        function = (PFN_vkCmdPushDataEXT)PortVulkanProcAddress("vkCmdPushDataEXT");
    function(commandBuffer, pPushDataInfo);
}
VkResult VKAPI_CALL vkGetImageOpaqueCaptureDataEXT(VkDevice device, uint32_t imageCount, const VkImage* pImages, VkHostAddressRangeEXT* pDatas)
{
    static PFN_vkGetImageOpaqueCaptureDataEXT function;
    if (!function)
        function = (PFN_vkGetImageOpaqueCaptureDataEXT)PortVulkanProcAddress("vkGetImageOpaqueCaptureDataEXT");
    return function(device, imageCount, pImages, pDatas);
}
VkDeviceSize VKAPI_CALL vkGetPhysicalDeviceDescriptorSizeEXT(VkPhysicalDevice physicalDevice, VkDescriptorType descriptorType)
{
    static PFN_vkGetPhysicalDeviceDescriptorSizeEXT function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceDescriptorSizeEXT)PortVulkanProcAddress("vkGetPhysicalDeviceDescriptorSizeEXT");
    return function(physicalDevice, descriptorType);
}
VkResult VKAPI_CALL vkRegisterCustomBorderColorEXT(VkDevice device, const VkSamplerCustomBorderColorCreateInfoEXT* pBorderColor, VkBool32 requestIndex, uint32_t* pIndex)
{
    static PFN_vkRegisterCustomBorderColorEXT function;
    if (!function)
        function = (PFN_vkRegisterCustomBorderColorEXT)PortVulkanProcAddress("vkRegisterCustomBorderColorEXT");
    return function(device, pBorderColor, requestIndex, pIndex);
}
void VKAPI_CALL vkUnregisterCustomBorderColorEXT(VkDevice device, uint32_t index)
{
    static PFN_vkUnregisterCustomBorderColorEXT function;
    if (!function)
        function = (PFN_vkUnregisterCustomBorderColorEXT)PortVulkanProcAddress("vkUnregisterCustomBorderColorEXT");
    function(device, index);
}
VkResult VKAPI_CALL vkGetTensorOpaqueCaptureDataARM(VkDevice device, uint32_t tensorCount, const VkTensorARM* pTensors, VkHostAddressRangeEXT* pDatas)
{
    static PFN_vkGetTensorOpaqueCaptureDataARM function;
    if (!function)
        function = (PFN_vkGetTensorOpaqueCaptureDataARM)PortVulkanProcAddress("vkGetTensorOpaqueCaptureDataARM");
    return function(device, tensorCount, pTensors, pDatas);
}
void VKAPI_CALL vkCmdSetSampleLocationsEXT(VkCommandBuffer commandBuffer, const VkSampleLocationsInfoEXT* pSampleLocationsInfo)
{
    static PFN_vkCmdSetSampleLocationsEXT function;
    if (!function)
        function = (PFN_vkCmdSetSampleLocationsEXT)PortVulkanProcAddress("vkCmdSetSampleLocationsEXT");
    function(commandBuffer, pSampleLocationsInfo);
}
void VKAPI_CALL vkGetPhysicalDeviceMultisamplePropertiesEXT(VkPhysicalDevice physicalDevice, VkSampleCountFlagBits samples, VkMultisamplePropertiesEXT* pMultisampleProperties)
{
    static PFN_vkGetPhysicalDeviceMultisamplePropertiesEXT function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceMultisamplePropertiesEXT)PortVulkanProcAddress("vkGetPhysicalDeviceMultisamplePropertiesEXT");
    function(physicalDevice, samples, pMultisampleProperties);
}
VkResult VKAPI_CALL vkGetImageDrmFormatModifierPropertiesEXT(VkDevice device, VkImage image, VkImageDrmFormatModifierPropertiesEXT* pProperties)
{
    static PFN_vkGetImageDrmFormatModifierPropertiesEXT function;
    if (!function)
        function = (PFN_vkGetImageDrmFormatModifierPropertiesEXT)PortVulkanProcAddress("vkGetImageDrmFormatModifierPropertiesEXT");
    return function(device, image, pProperties);
}
VkResult VKAPI_CALL vkCreateValidationCacheEXT(VkDevice device, const VkValidationCacheCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkValidationCacheEXT* pValidationCache)
{
    static PFN_vkCreateValidationCacheEXT function;
    if (!function)
        function = (PFN_vkCreateValidationCacheEXT)PortVulkanProcAddress("vkCreateValidationCacheEXT");
    return function(device, pCreateInfo, pAllocator, pValidationCache);
}
void VKAPI_CALL vkDestroyValidationCacheEXT(VkDevice device, VkValidationCacheEXT validationCache, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyValidationCacheEXT function;
    if (!function)
        function = (PFN_vkDestroyValidationCacheEXT)PortVulkanProcAddress("vkDestroyValidationCacheEXT");
    function(device, validationCache, pAllocator);
}
VkResult VKAPI_CALL vkMergeValidationCachesEXT(VkDevice device, VkValidationCacheEXT dstCache, uint32_t srcCacheCount, const VkValidationCacheEXT* pSrcCaches)
{
    static PFN_vkMergeValidationCachesEXT function;
    if (!function)
        function = (PFN_vkMergeValidationCachesEXT)PortVulkanProcAddress("vkMergeValidationCachesEXT");
    return function(device, dstCache, srcCacheCount, pSrcCaches);
}
VkResult VKAPI_CALL vkGetValidationCacheDataEXT(VkDevice device, VkValidationCacheEXT validationCache, size_t* pDataSize, void* pData)
{
    static PFN_vkGetValidationCacheDataEXT function;
    if (!function)
        function = (PFN_vkGetValidationCacheDataEXT)PortVulkanProcAddress("vkGetValidationCacheDataEXT");
    return function(device, validationCache, pDataSize, pData);
}
void VKAPI_CALL vkCmdBindShadingRateImageNV(VkCommandBuffer commandBuffer, VkImageView imageView, VkImageLayout imageLayout)
{
    static PFN_vkCmdBindShadingRateImageNV function;
    if (!function)
        function = (PFN_vkCmdBindShadingRateImageNV)PortVulkanProcAddress("vkCmdBindShadingRateImageNV");
    function(commandBuffer, imageView, imageLayout);
}
void VKAPI_CALL vkCmdSetViewportShadingRatePaletteNV(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkShadingRatePaletteNV* pShadingRatePalettes)
{
    static PFN_vkCmdSetViewportShadingRatePaletteNV function;
    if (!function)
        function = (PFN_vkCmdSetViewportShadingRatePaletteNV)PortVulkanProcAddress("vkCmdSetViewportShadingRatePaletteNV");
    function(commandBuffer, firstViewport, viewportCount, pShadingRatePalettes);
}
void VKAPI_CALL vkCmdSetCoarseSampleOrderNV(VkCommandBuffer commandBuffer, VkCoarseSampleOrderTypeNV sampleOrderType, uint32_t customSampleOrderCount, const VkCoarseSampleOrderCustomNV* pCustomSampleOrders)
{
    static PFN_vkCmdSetCoarseSampleOrderNV function;
    if (!function)
        function = (PFN_vkCmdSetCoarseSampleOrderNV)PortVulkanProcAddress("vkCmdSetCoarseSampleOrderNV");
    function(commandBuffer, sampleOrderType, customSampleOrderCount, pCustomSampleOrders);
}
VkResult VKAPI_CALL vkCreateAccelerationStructureNV(VkDevice device, const VkAccelerationStructureCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkAccelerationStructureNV* pAccelerationStructure)
{
    static PFN_vkCreateAccelerationStructureNV function;
    if (!function)
        function = (PFN_vkCreateAccelerationStructureNV)PortVulkanProcAddress("vkCreateAccelerationStructureNV");
    return function(device, pCreateInfo, pAllocator, pAccelerationStructure);
}
void VKAPI_CALL vkDestroyAccelerationStructureNV(VkDevice device, VkAccelerationStructureNV accelerationStructure, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyAccelerationStructureNV function;
    if (!function)
        function = (PFN_vkDestroyAccelerationStructureNV)PortVulkanProcAddress("vkDestroyAccelerationStructureNV");
    function(device, accelerationStructure, pAllocator);
}
void VKAPI_CALL vkGetAccelerationStructureMemoryRequirementsNV(VkDevice device, const VkAccelerationStructureMemoryRequirementsInfoNV* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetAccelerationStructureMemoryRequirementsNV function;
    if (!function)
        function = (PFN_vkGetAccelerationStructureMemoryRequirementsNV)PortVulkanProcAddress("vkGetAccelerationStructureMemoryRequirementsNV");
    function(device, pInfo, pMemoryRequirements);
}
VkResult VKAPI_CALL vkBindAccelerationStructureMemoryNV(VkDevice device, uint32_t bindInfoCount, const VkBindAccelerationStructureMemoryInfoNV* pBindInfos)
{
    static PFN_vkBindAccelerationStructureMemoryNV function;
    if (!function)
        function = (PFN_vkBindAccelerationStructureMemoryNV)PortVulkanProcAddress("vkBindAccelerationStructureMemoryNV");
    return function(device, bindInfoCount, pBindInfos);
}
void VKAPI_CALL vkCmdBuildAccelerationStructureNV(VkCommandBuffer commandBuffer, const VkAccelerationStructureInfoNV* pInfo, VkBuffer instanceData, VkDeviceSize instanceOffset, VkBool32 update, VkAccelerationStructureNV dst, VkAccelerationStructureNV src, VkBuffer scratch, VkDeviceSize scratchOffset)
{
    static PFN_vkCmdBuildAccelerationStructureNV function;
    if (!function)
        function = (PFN_vkCmdBuildAccelerationStructureNV)PortVulkanProcAddress("vkCmdBuildAccelerationStructureNV");
    function(commandBuffer, pInfo, instanceData, instanceOffset, update, dst, src, scratch, scratchOffset);
}
void VKAPI_CALL vkCmdCopyAccelerationStructureNV(VkCommandBuffer commandBuffer, VkAccelerationStructureNV dst, VkAccelerationStructureNV src, VkCopyAccelerationStructureModeKHR mode)
{
    static PFN_vkCmdCopyAccelerationStructureNV function;
    if (!function)
        function = (PFN_vkCmdCopyAccelerationStructureNV)PortVulkanProcAddress("vkCmdCopyAccelerationStructureNV");
    function(commandBuffer, dst, src, mode);
}
void VKAPI_CALL vkCmdTraceRaysNV(VkCommandBuffer commandBuffer, VkBuffer raygenShaderBindingTableBuffer, VkDeviceSize raygenShaderBindingOffset, VkBuffer missShaderBindingTableBuffer, VkDeviceSize missShaderBindingOffset, VkDeviceSize missShaderBindingStride, VkBuffer hitShaderBindingTableBuffer, VkDeviceSize hitShaderBindingOffset, VkDeviceSize hitShaderBindingStride, VkBuffer callableShaderBindingTableBuffer, VkDeviceSize callableShaderBindingOffset, VkDeviceSize callableShaderBindingStride, uint32_t width, uint32_t height, uint32_t depth)
{
    static PFN_vkCmdTraceRaysNV function;
    if (!function)
        function = (PFN_vkCmdTraceRaysNV)PortVulkanProcAddress("vkCmdTraceRaysNV");
    function(commandBuffer, raygenShaderBindingTableBuffer, raygenShaderBindingOffset, missShaderBindingTableBuffer, missShaderBindingOffset, missShaderBindingStride, hitShaderBindingTableBuffer, hitShaderBindingOffset, hitShaderBindingStride, callableShaderBindingTableBuffer, callableShaderBindingOffset, callableShaderBindingStride, width, height, depth);
}
VkResult VKAPI_CALL vkCreateRayTracingPipelinesNV(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkRayTracingPipelineCreateInfoNV* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines)
{
    static PFN_vkCreateRayTracingPipelinesNV function;
    if (!function)
        function = (PFN_vkCreateRayTracingPipelinesNV)PortVulkanProcAddress("vkCreateRayTracingPipelinesNV");
    return function(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VkResult VKAPI_CALL vkGetRayTracingShaderGroupHandlesKHR(VkDevice device, VkPipeline pipeline, uint32_t firstGroup, uint32_t groupCount, size_t dataSize, void* pData)
{
    static PFN_vkGetRayTracingShaderGroupHandlesKHR function;
    if (!function)
        function = (PFN_vkGetRayTracingShaderGroupHandlesKHR)PortVulkanProcAddress("vkGetRayTracingShaderGroupHandlesKHR");
    return function(device, pipeline, firstGroup, groupCount, dataSize, pData);
}
VkResult VKAPI_CALL vkGetRayTracingShaderGroupHandlesNV(VkDevice device, VkPipeline pipeline, uint32_t firstGroup, uint32_t groupCount, size_t dataSize, void* pData)
{
    static PFN_vkGetRayTracingShaderGroupHandlesNV function;
    if (!function)
        function = (PFN_vkGetRayTracingShaderGroupHandlesNV)PortVulkanProcAddress("vkGetRayTracingShaderGroupHandlesNV");
    return function(device, pipeline, firstGroup, groupCount, dataSize, pData);
}
VkResult VKAPI_CALL vkGetAccelerationStructureHandleNV(VkDevice device, VkAccelerationStructureNV accelerationStructure, size_t dataSize, void* pData)
{
    static PFN_vkGetAccelerationStructureHandleNV function;
    if (!function)
        function = (PFN_vkGetAccelerationStructureHandleNV)PortVulkanProcAddress("vkGetAccelerationStructureHandleNV");
    return function(device, accelerationStructure, dataSize, pData);
}
void VKAPI_CALL vkCmdWriteAccelerationStructuresPropertiesNV(VkCommandBuffer commandBuffer, uint32_t accelerationStructureCount, const VkAccelerationStructureNV* pAccelerationStructures, VkQueryType queryType, VkQueryPool queryPool, uint32_t firstQuery)
{
    static PFN_vkCmdWriteAccelerationStructuresPropertiesNV function;
    if (!function)
        function = (PFN_vkCmdWriteAccelerationStructuresPropertiesNV)PortVulkanProcAddress("vkCmdWriteAccelerationStructuresPropertiesNV");
    function(commandBuffer, accelerationStructureCount, pAccelerationStructures, queryType, queryPool, firstQuery);
}
VkResult VKAPI_CALL vkCompileDeferredNV(VkDevice device, VkPipeline pipeline, uint32_t shader)
{
    static PFN_vkCompileDeferredNV function;
    if (!function)
        function = (PFN_vkCompileDeferredNV)PortVulkanProcAddress("vkCompileDeferredNV");
    return function(device, pipeline, shader);
}
VkResult VKAPI_CALL vkGetMemoryHostPointerPropertiesEXT(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, const void* pHostPointer, VkMemoryHostPointerPropertiesEXT* pMemoryHostPointerProperties)
{
    static PFN_vkGetMemoryHostPointerPropertiesEXT function;
    if (!function)
        function = (PFN_vkGetMemoryHostPointerPropertiesEXT)PortVulkanProcAddress("vkGetMemoryHostPointerPropertiesEXT");
    return function(device, handleType, pHostPointer, pMemoryHostPointerProperties);
}
void VKAPI_CALL vkCmdWriteBufferMarkerAMD(VkCommandBuffer commandBuffer, VkPipelineStageFlagBits pipelineStage, VkBuffer dstBuffer, VkDeviceSize dstOffset, uint32_t marker)
{
    static PFN_vkCmdWriteBufferMarkerAMD function;
    if (!function)
        function = (PFN_vkCmdWriteBufferMarkerAMD)PortVulkanProcAddress("vkCmdWriteBufferMarkerAMD");
    function(commandBuffer, pipelineStage, dstBuffer, dstOffset, marker);
}
void VKAPI_CALL vkCmdWriteBufferMarker2AMD(VkCommandBuffer commandBuffer, VkPipelineStageFlags2 stage, VkBuffer dstBuffer, VkDeviceSize dstOffset, uint32_t marker)
{
    static PFN_vkCmdWriteBufferMarker2AMD function;
    if (!function)
        function = (PFN_vkCmdWriteBufferMarker2AMD)PortVulkanProcAddress("vkCmdWriteBufferMarker2AMD");
    function(commandBuffer, stage, dstBuffer, dstOffset, marker);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceCalibrateableTimeDomainsEXT(VkPhysicalDevice physicalDevice, uint32_t* pTimeDomainCount, VkTimeDomainKHR* pTimeDomains)
{
    static PFN_vkGetPhysicalDeviceCalibrateableTimeDomainsEXT function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceCalibrateableTimeDomainsEXT)PortVulkanProcAddress("vkGetPhysicalDeviceCalibrateableTimeDomainsEXT");
    return function(physicalDevice, pTimeDomainCount, pTimeDomains);
}
VkResult VKAPI_CALL vkGetCalibratedTimestampsEXT(VkDevice device, uint32_t timestampCount, const VkCalibratedTimestampInfoKHR* pTimestampInfos, uint64_t* pTimestamps, uint64_t* pMaxDeviation)
{
    static PFN_vkGetCalibratedTimestampsEXT function;
    if (!function)
        function = (PFN_vkGetCalibratedTimestampsEXT)PortVulkanProcAddress("vkGetCalibratedTimestampsEXT");
    return function(device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation);
}
void VKAPI_CALL vkCmdDrawMeshTasksNV(VkCommandBuffer commandBuffer, uint32_t taskCount, uint32_t firstTask)
{
    static PFN_vkCmdDrawMeshTasksNV function;
    if (!function)
        function = (PFN_vkCmdDrawMeshTasksNV)PortVulkanProcAddress("vkCmdDrawMeshTasksNV");
    function(commandBuffer, taskCount, firstTask);
}
void VKAPI_CALL vkCmdDrawMeshTasksIndirectNV(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride)
{
    static PFN_vkCmdDrawMeshTasksIndirectNV function;
    if (!function)
        function = (PFN_vkCmdDrawMeshTasksIndirectNV)PortVulkanProcAddress("vkCmdDrawMeshTasksIndirectNV");
    function(commandBuffer, buffer, offset, drawCount, stride);
}
void VKAPI_CALL vkCmdDrawMeshTasksIndirectCountNV(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride)
{
    static PFN_vkCmdDrawMeshTasksIndirectCountNV function;
    if (!function)
        function = (PFN_vkCmdDrawMeshTasksIndirectCountNV)PortVulkanProcAddress("vkCmdDrawMeshTasksIndirectCountNV");
    function(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
void VKAPI_CALL vkCmdSetExclusiveScissorEnableNV(VkCommandBuffer commandBuffer, uint32_t firstExclusiveScissor, uint32_t exclusiveScissorCount, const VkBool32* pExclusiveScissorEnables)
{
    static PFN_vkCmdSetExclusiveScissorEnableNV function;
    if (!function)
        function = (PFN_vkCmdSetExclusiveScissorEnableNV)PortVulkanProcAddress("vkCmdSetExclusiveScissorEnableNV");
    function(commandBuffer, firstExclusiveScissor, exclusiveScissorCount, pExclusiveScissorEnables);
}
void VKAPI_CALL vkCmdSetExclusiveScissorNV(VkCommandBuffer commandBuffer, uint32_t firstExclusiveScissor, uint32_t exclusiveScissorCount, const VkRect2D* pExclusiveScissors)
{
    static PFN_vkCmdSetExclusiveScissorNV function;
    if (!function)
        function = (PFN_vkCmdSetExclusiveScissorNV)PortVulkanProcAddress("vkCmdSetExclusiveScissorNV");
    function(commandBuffer, firstExclusiveScissor, exclusiveScissorCount, pExclusiveScissors);
}
void VKAPI_CALL vkCmdSetCheckpointNV(VkCommandBuffer commandBuffer, const void* pCheckpointMarker)
{
    static PFN_vkCmdSetCheckpointNV function;
    if (!function)
        function = (PFN_vkCmdSetCheckpointNV)PortVulkanProcAddress("vkCmdSetCheckpointNV");
    function(commandBuffer, pCheckpointMarker);
}
void VKAPI_CALL vkGetQueueCheckpointDataNV(VkQueue queue, uint32_t* pCheckpointDataCount, VkCheckpointDataNV* pCheckpointData)
{
    static PFN_vkGetQueueCheckpointDataNV function;
    if (!function)
        function = (PFN_vkGetQueueCheckpointDataNV)PortVulkanProcAddress("vkGetQueueCheckpointDataNV");
    function(queue, pCheckpointDataCount, pCheckpointData);
}
void VKAPI_CALL vkGetQueueCheckpointData2NV(VkQueue queue, uint32_t* pCheckpointDataCount, VkCheckpointData2NV* pCheckpointData)
{
    static PFN_vkGetQueueCheckpointData2NV function;
    if (!function)
        function = (PFN_vkGetQueueCheckpointData2NV)PortVulkanProcAddress("vkGetQueueCheckpointData2NV");
    function(queue, pCheckpointDataCount, pCheckpointData);
}
VkResult VKAPI_CALL vkSetSwapchainPresentTimingQueueSizeEXT(VkDevice device, VkSwapchainKHR swapchain, uint32_t size)
{
    static PFN_vkSetSwapchainPresentTimingQueueSizeEXT function;
    if (!function)
        function = (PFN_vkSetSwapchainPresentTimingQueueSizeEXT)PortVulkanProcAddress("vkSetSwapchainPresentTimingQueueSizeEXT");
    return function(device, swapchain, size);
}
VkResult VKAPI_CALL vkGetSwapchainTimingPropertiesEXT(VkDevice device, VkSwapchainKHR swapchain, VkSwapchainTimingPropertiesEXT* pSwapchainTimingProperties, uint64_t* pSwapchainTimingPropertiesCounter)
{
    static PFN_vkGetSwapchainTimingPropertiesEXT function;
    if (!function)
        function = (PFN_vkGetSwapchainTimingPropertiesEXT)PortVulkanProcAddress("vkGetSwapchainTimingPropertiesEXT");
    return function(device, swapchain, pSwapchainTimingProperties, pSwapchainTimingPropertiesCounter);
}
VkResult VKAPI_CALL vkGetSwapchainTimeDomainPropertiesEXT(VkDevice device, VkSwapchainKHR swapchain, VkSwapchainTimeDomainPropertiesEXT* pSwapchainTimeDomainProperties, uint64_t* pTimeDomainsCounter)
{
    static PFN_vkGetSwapchainTimeDomainPropertiesEXT function;
    if (!function)
        function = (PFN_vkGetSwapchainTimeDomainPropertiesEXT)PortVulkanProcAddress("vkGetSwapchainTimeDomainPropertiesEXT");
    return function(device, swapchain, pSwapchainTimeDomainProperties, pTimeDomainsCounter);
}
VkResult VKAPI_CALL vkGetPastPresentationTimingEXT(VkDevice device, const VkPastPresentationTimingInfoEXT* pPastPresentationTimingInfo, VkPastPresentationTimingPropertiesEXT* pPastPresentationTimingProperties)
{
    static PFN_vkGetPastPresentationTimingEXT function;
    if (!function)
        function = (PFN_vkGetPastPresentationTimingEXT)PortVulkanProcAddress("vkGetPastPresentationTimingEXT");
    return function(device, pPastPresentationTimingInfo, pPastPresentationTimingProperties);
}
VkResult VKAPI_CALL vkInitializePerformanceApiINTEL(VkDevice device, const VkInitializePerformanceApiInfoINTEL* pInitializeInfo)
{
    static PFN_vkInitializePerformanceApiINTEL function;
    if (!function)
        function = (PFN_vkInitializePerformanceApiINTEL)PortVulkanProcAddress("vkInitializePerformanceApiINTEL");
    return function(device, pInitializeInfo);
}
void VKAPI_CALL vkUninitializePerformanceApiINTEL(VkDevice device)
{
    static PFN_vkUninitializePerformanceApiINTEL function;
    if (!function)
        function = (PFN_vkUninitializePerformanceApiINTEL)PortVulkanProcAddress("vkUninitializePerformanceApiINTEL");
    function(device);
}
VkResult VKAPI_CALL vkCmdSetPerformanceMarkerINTEL(VkCommandBuffer commandBuffer, const VkPerformanceMarkerInfoINTEL* pMarkerInfo)
{
    static PFN_vkCmdSetPerformanceMarkerINTEL function;
    if (!function)
        function = (PFN_vkCmdSetPerformanceMarkerINTEL)PortVulkanProcAddress("vkCmdSetPerformanceMarkerINTEL");
    return function(commandBuffer, pMarkerInfo);
}
VkResult VKAPI_CALL vkCmdSetPerformanceStreamMarkerINTEL(VkCommandBuffer commandBuffer, const VkPerformanceStreamMarkerInfoINTEL* pMarkerInfo)
{
    static PFN_vkCmdSetPerformanceStreamMarkerINTEL function;
    if (!function)
        function = (PFN_vkCmdSetPerformanceStreamMarkerINTEL)PortVulkanProcAddress("vkCmdSetPerformanceStreamMarkerINTEL");
    return function(commandBuffer, pMarkerInfo);
}
VkResult VKAPI_CALL vkCmdSetPerformanceOverrideINTEL(VkCommandBuffer commandBuffer, const VkPerformanceOverrideInfoINTEL* pOverrideInfo)
{
    static PFN_vkCmdSetPerformanceOverrideINTEL function;
    if (!function)
        function = (PFN_vkCmdSetPerformanceOverrideINTEL)PortVulkanProcAddress("vkCmdSetPerformanceOverrideINTEL");
    return function(commandBuffer, pOverrideInfo);
}
VkResult VKAPI_CALL vkAcquirePerformanceConfigurationINTEL(VkDevice device, const VkPerformanceConfigurationAcquireInfoINTEL* pAcquireInfo, VkPerformanceConfigurationINTEL* pConfiguration)
{
    static PFN_vkAcquirePerformanceConfigurationINTEL function;
    if (!function)
        function = (PFN_vkAcquirePerformanceConfigurationINTEL)PortVulkanProcAddress("vkAcquirePerformanceConfigurationINTEL");
    return function(device, pAcquireInfo, pConfiguration);
}
VkResult VKAPI_CALL vkReleasePerformanceConfigurationINTEL(VkDevice device, VkPerformanceConfigurationINTEL configuration)
{
    static PFN_vkReleasePerformanceConfigurationINTEL function;
    if (!function)
        function = (PFN_vkReleasePerformanceConfigurationINTEL)PortVulkanProcAddress("vkReleasePerformanceConfigurationINTEL");
    return function(device, configuration);
}
VkResult VKAPI_CALL vkQueueSetPerformanceConfigurationINTEL(VkQueue queue, VkPerformanceConfigurationINTEL configuration)
{
    static PFN_vkQueueSetPerformanceConfigurationINTEL function;
    if (!function)
        function = (PFN_vkQueueSetPerformanceConfigurationINTEL)PortVulkanProcAddress("vkQueueSetPerformanceConfigurationINTEL");
    return function(queue, configuration);
}
VkResult VKAPI_CALL vkGetPerformanceParameterINTEL(VkDevice device, VkPerformanceParameterTypeINTEL parameter, VkPerformanceValueINTEL* pValue)
{
    static PFN_vkGetPerformanceParameterINTEL function;
    if (!function)
        function = (PFN_vkGetPerformanceParameterINTEL)PortVulkanProcAddress("vkGetPerformanceParameterINTEL");
    return function(device, parameter, pValue);
}
void VKAPI_CALL vkSetLocalDimmingAMD(VkDevice device, VkSwapchainKHR swapChain, VkBool32 localDimmingEnable)
{
    static PFN_vkSetLocalDimmingAMD function;
    if (!function)
        function = (PFN_vkSetLocalDimmingAMD)PortVulkanProcAddress("vkSetLocalDimmingAMD");
    function(device, swapChain, localDimmingEnable);
}
VkDeviceAddress VKAPI_CALL vkGetBufferDeviceAddressEXT(VkDevice device, const VkBufferDeviceAddressInfo* pInfo)
{
    static PFN_vkGetBufferDeviceAddressEXT function;
    if (!function)
        function = (PFN_vkGetBufferDeviceAddressEXT)PortVulkanProcAddress("vkGetBufferDeviceAddressEXT");
    return function(device, pInfo);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceToolPropertiesEXT(VkPhysicalDevice physicalDevice, uint32_t* pToolCount, VkPhysicalDeviceToolProperties* pToolProperties)
{
    static PFN_vkGetPhysicalDeviceToolPropertiesEXT function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceToolPropertiesEXT)PortVulkanProcAddress("vkGetPhysicalDeviceToolPropertiesEXT");
    return function(physicalDevice, pToolCount, pToolProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceCooperativeMatrixPropertiesNV(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkCooperativeMatrixPropertiesNV* pProperties)
{
    static PFN_vkGetPhysicalDeviceCooperativeMatrixPropertiesNV function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceCooperativeMatrixPropertiesNV)PortVulkanProcAddress("vkGetPhysicalDeviceCooperativeMatrixPropertiesNV");
    return function(physicalDevice, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV(VkPhysicalDevice physicalDevice, uint32_t* pCombinationCount, VkFramebufferMixedSamplesCombinationNV* pCombinations)
{
    static PFN_vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV)PortVulkanProcAddress("vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV");
    return function(physicalDevice, pCombinationCount, pCombinations);
}
VkResult VKAPI_CALL vkCreateHeadlessSurfaceEXT(VkInstance instance, const VkHeadlessSurfaceCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface)
{
    static PFN_vkCreateHeadlessSurfaceEXT function;
    if (!function)
        function = (PFN_vkCreateHeadlessSurfaceEXT)PortVulkanProcAddress("vkCreateHeadlessSurfaceEXT");
    return function(instance, pCreateInfo, pAllocator, pSurface);
}
void VKAPI_CALL vkCmdSetLineStippleEXT(VkCommandBuffer commandBuffer, uint32_t lineStippleFactor, uint16_t lineStipplePattern)
{
    static PFN_vkCmdSetLineStippleEXT function;
    if (!function)
        function = (PFN_vkCmdSetLineStippleEXT)PortVulkanProcAddress("vkCmdSetLineStippleEXT");
    function(commandBuffer, lineStippleFactor, lineStipplePattern);
}
void VKAPI_CALL vkResetQueryPoolEXT(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount)
{
    static PFN_vkResetQueryPoolEXT function;
    if (!function)
        function = (PFN_vkResetQueryPoolEXT)PortVulkanProcAddress("vkResetQueryPoolEXT");
    function(device, queryPool, firstQuery, queryCount);
}
void VKAPI_CALL vkCmdSetCullModeEXT(VkCommandBuffer commandBuffer, VkCullModeFlags cullMode)
{
    static PFN_vkCmdSetCullModeEXT function;
    if (!function)
        function = (PFN_vkCmdSetCullModeEXT)PortVulkanProcAddress("vkCmdSetCullModeEXT");
    function(commandBuffer, cullMode);
}
void VKAPI_CALL vkCmdSetFrontFaceEXT(VkCommandBuffer commandBuffer, VkFrontFace frontFace)
{
    static PFN_vkCmdSetFrontFaceEXT function;
    if (!function)
        function = (PFN_vkCmdSetFrontFaceEXT)PortVulkanProcAddress("vkCmdSetFrontFaceEXT");
    function(commandBuffer, frontFace);
}
void VKAPI_CALL vkCmdSetPrimitiveTopologyEXT(VkCommandBuffer commandBuffer, VkPrimitiveTopology primitiveTopology)
{
    static PFN_vkCmdSetPrimitiveTopologyEXT function;
    if (!function)
        function = (PFN_vkCmdSetPrimitiveTopologyEXT)PortVulkanProcAddress("vkCmdSetPrimitiveTopologyEXT");
    function(commandBuffer, primitiveTopology);
}
void VKAPI_CALL vkCmdSetViewportWithCountEXT(VkCommandBuffer commandBuffer, uint32_t viewportCount, const VkViewport* pViewports)
{
    static PFN_vkCmdSetViewportWithCountEXT function;
    if (!function)
        function = (PFN_vkCmdSetViewportWithCountEXT)PortVulkanProcAddress("vkCmdSetViewportWithCountEXT");
    function(commandBuffer, viewportCount, pViewports);
}
void VKAPI_CALL vkCmdSetScissorWithCountEXT(VkCommandBuffer commandBuffer, uint32_t scissorCount, const VkRect2D* pScissors)
{
    static PFN_vkCmdSetScissorWithCountEXT function;
    if (!function)
        function = (PFN_vkCmdSetScissorWithCountEXT)PortVulkanProcAddress("vkCmdSetScissorWithCountEXT");
    function(commandBuffer, scissorCount, pScissors);
}
void VKAPI_CALL vkCmdBindVertexBuffers2EXT(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets, const VkDeviceSize* pSizes, const VkDeviceSize* pStrides)
{
    static PFN_vkCmdBindVertexBuffers2EXT function;
    if (!function)
        function = (PFN_vkCmdBindVertexBuffers2EXT)PortVulkanProcAddress("vkCmdBindVertexBuffers2EXT");
    function(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes, pStrides);
}
void VKAPI_CALL vkCmdSetDepthTestEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthTestEnable)
{
    static PFN_vkCmdSetDepthTestEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthTestEnableEXT)PortVulkanProcAddress("vkCmdSetDepthTestEnableEXT");
    function(commandBuffer, depthTestEnable);
}
void VKAPI_CALL vkCmdSetDepthWriteEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthWriteEnable)
{
    static PFN_vkCmdSetDepthWriteEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthWriteEnableEXT)PortVulkanProcAddress("vkCmdSetDepthWriteEnableEXT");
    function(commandBuffer, depthWriteEnable);
}
void VKAPI_CALL vkCmdSetDepthCompareOpEXT(VkCommandBuffer commandBuffer, VkCompareOp depthCompareOp)
{
    static PFN_vkCmdSetDepthCompareOpEXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthCompareOpEXT)PortVulkanProcAddress("vkCmdSetDepthCompareOpEXT");
    function(commandBuffer, depthCompareOp);
}
void VKAPI_CALL vkCmdSetDepthBoundsTestEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthBoundsTestEnable)
{
    static PFN_vkCmdSetDepthBoundsTestEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthBoundsTestEnableEXT)PortVulkanProcAddress("vkCmdSetDepthBoundsTestEnableEXT");
    function(commandBuffer, depthBoundsTestEnable);
}
void VKAPI_CALL vkCmdSetStencilTestEnableEXT(VkCommandBuffer commandBuffer, VkBool32 stencilTestEnable)
{
    static PFN_vkCmdSetStencilTestEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetStencilTestEnableEXT)PortVulkanProcAddress("vkCmdSetStencilTestEnableEXT");
    function(commandBuffer, stencilTestEnable);
}
void VKAPI_CALL vkCmdSetStencilOpEXT(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, VkStencilOp failOp, VkStencilOp passOp, VkStencilOp depthFailOp, VkCompareOp compareOp)
{
    static PFN_vkCmdSetStencilOpEXT function;
    if (!function)
        function = (PFN_vkCmdSetStencilOpEXT)PortVulkanProcAddress("vkCmdSetStencilOpEXT");
    function(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp);
}
VkResult VKAPI_CALL vkCopyMemoryToImageEXT(VkDevice device, const VkCopyMemoryToImageInfo* pCopyMemoryToImageInfo)
{
    static PFN_vkCopyMemoryToImageEXT function;
    if (!function)
        function = (PFN_vkCopyMemoryToImageEXT)PortVulkanProcAddress("vkCopyMemoryToImageEXT");
    return function(device, pCopyMemoryToImageInfo);
}
VkResult VKAPI_CALL vkCopyImageToMemoryEXT(VkDevice device, const VkCopyImageToMemoryInfo* pCopyImageToMemoryInfo)
{
    static PFN_vkCopyImageToMemoryEXT function;
    if (!function)
        function = (PFN_vkCopyImageToMemoryEXT)PortVulkanProcAddress("vkCopyImageToMemoryEXT");
    return function(device, pCopyImageToMemoryInfo);
}
VkResult VKAPI_CALL vkCopyImageToImageEXT(VkDevice device, const VkCopyImageToImageInfo* pCopyImageToImageInfo)
{
    static PFN_vkCopyImageToImageEXT function;
    if (!function)
        function = (PFN_vkCopyImageToImageEXT)PortVulkanProcAddress("vkCopyImageToImageEXT");
    return function(device, pCopyImageToImageInfo);
}
VkResult VKAPI_CALL vkTransitionImageLayoutEXT(VkDevice device, uint32_t transitionCount, const VkHostImageLayoutTransitionInfo* pTransitions)
{
    static PFN_vkTransitionImageLayoutEXT function;
    if (!function)
        function = (PFN_vkTransitionImageLayoutEXT)PortVulkanProcAddress("vkTransitionImageLayoutEXT");
    return function(device, transitionCount, pTransitions);
}
void VKAPI_CALL vkGetImageSubresourceLayout2EXT(VkDevice device, VkImage image, const VkImageSubresource2* pSubresource, VkSubresourceLayout2* pLayout)
{
    static PFN_vkGetImageSubresourceLayout2EXT function;
    if (!function)
        function = (PFN_vkGetImageSubresourceLayout2EXT)PortVulkanProcAddress("vkGetImageSubresourceLayout2EXT");
    function(device, image, pSubresource, pLayout);
}
VkResult VKAPI_CALL vkReleaseSwapchainImagesEXT(VkDevice device, const VkReleaseSwapchainImagesInfoKHR* pReleaseInfo)
{
    static PFN_vkReleaseSwapchainImagesEXT function;
    if (!function)
        function = (PFN_vkReleaseSwapchainImagesEXT)PortVulkanProcAddress("vkReleaseSwapchainImagesEXT");
    return function(device, pReleaseInfo);
}
void VKAPI_CALL vkGetGeneratedCommandsMemoryRequirementsNV(VkDevice device, const VkGeneratedCommandsMemoryRequirementsInfoNV* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetGeneratedCommandsMemoryRequirementsNV function;
    if (!function)
        function = (PFN_vkGetGeneratedCommandsMemoryRequirementsNV)PortVulkanProcAddress("vkGetGeneratedCommandsMemoryRequirementsNV");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkCmdPreprocessGeneratedCommandsNV(VkCommandBuffer commandBuffer, const VkGeneratedCommandsInfoNV* pGeneratedCommandsInfo)
{
    static PFN_vkCmdPreprocessGeneratedCommandsNV function;
    if (!function)
        function = (PFN_vkCmdPreprocessGeneratedCommandsNV)PortVulkanProcAddress("vkCmdPreprocessGeneratedCommandsNV");
    function(commandBuffer, pGeneratedCommandsInfo);
}
void VKAPI_CALL vkCmdExecuteGeneratedCommandsNV(VkCommandBuffer commandBuffer, VkBool32 isPreprocessed, const VkGeneratedCommandsInfoNV* pGeneratedCommandsInfo)
{
    static PFN_vkCmdExecuteGeneratedCommandsNV function;
    if (!function)
        function = (PFN_vkCmdExecuteGeneratedCommandsNV)PortVulkanProcAddress("vkCmdExecuteGeneratedCommandsNV");
    function(commandBuffer, isPreprocessed, pGeneratedCommandsInfo);
}
void VKAPI_CALL vkCmdBindPipelineShaderGroupNV(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline, uint32_t groupIndex)
{
    static PFN_vkCmdBindPipelineShaderGroupNV function;
    if (!function)
        function = (PFN_vkCmdBindPipelineShaderGroupNV)PortVulkanProcAddress("vkCmdBindPipelineShaderGroupNV");
    function(commandBuffer, pipelineBindPoint, pipeline, groupIndex);
}
VkResult VKAPI_CALL vkCreateIndirectCommandsLayoutNV(VkDevice device, const VkIndirectCommandsLayoutCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkIndirectCommandsLayoutNV* pIndirectCommandsLayout)
{
    static PFN_vkCreateIndirectCommandsLayoutNV function;
    if (!function)
        function = (PFN_vkCreateIndirectCommandsLayoutNV)PortVulkanProcAddress("vkCreateIndirectCommandsLayoutNV");
    return function(device, pCreateInfo, pAllocator, pIndirectCommandsLayout);
}
void VKAPI_CALL vkDestroyIndirectCommandsLayoutNV(VkDevice device, VkIndirectCommandsLayoutNV indirectCommandsLayout, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyIndirectCommandsLayoutNV function;
    if (!function)
        function = (PFN_vkDestroyIndirectCommandsLayoutNV)PortVulkanProcAddress("vkDestroyIndirectCommandsLayoutNV");
    function(device, indirectCommandsLayout, pAllocator);
}
void VKAPI_CALL vkCmdSetDepthBias2EXT(VkCommandBuffer commandBuffer, const VkDepthBiasInfoEXT* pDepthBiasInfo)
{
    static PFN_vkCmdSetDepthBias2EXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthBias2EXT)PortVulkanProcAddress("vkCmdSetDepthBias2EXT");
    function(commandBuffer, pDepthBiasInfo);
}
VkResult VKAPI_CALL vkAcquireDrmDisplayEXT(VkPhysicalDevice physicalDevice, int32_t drmFd, VkDisplayKHR display)
{
    static PFN_vkAcquireDrmDisplayEXT function;
    if (!function)
        function = (PFN_vkAcquireDrmDisplayEXT)PortVulkanProcAddress("vkAcquireDrmDisplayEXT");
    return function(physicalDevice, drmFd, display);
}
VkResult VKAPI_CALL vkGetDrmDisplayEXT(VkPhysicalDevice physicalDevice, int32_t drmFd, uint32_t connectorId, VkDisplayKHR* display)
{
    static PFN_vkGetDrmDisplayEXT function;
    if (!function)
        function = (PFN_vkGetDrmDisplayEXT)PortVulkanProcAddress("vkGetDrmDisplayEXT");
    return function(physicalDevice, drmFd, connectorId, display);
}
VkResult VKAPI_CALL vkCreatePrivateDataSlotEXT(VkDevice device, const VkPrivateDataSlotCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPrivateDataSlot* pPrivateDataSlot)
{
    static PFN_vkCreatePrivateDataSlotEXT function;
    if (!function)
        function = (PFN_vkCreatePrivateDataSlotEXT)PortVulkanProcAddress("vkCreatePrivateDataSlotEXT");
    return function(device, pCreateInfo, pAllocator, pPrivateDataSlot);
}
void VKAPI_CALL vkDestroyPrivateDataSlotEXT(VkDevice device, VkPrivateDataSlot privateDataSlot, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyPrivateDataSlotEXT function;
    if (!function)
        function = (PFN_vkDestroyPrivateDataSlotEXT)PortVulkanProcAddress("vkDestroyPrivateDataSlotEXT");
    function(device, privateDataSlot, pAllocator);
}
VkResult VKAPI_CALL vkSetPrivateDataEXT(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t data)
{
    static PFN_vkSetPrivateDataEXT function;
    if (!function)
        function = (PFN_vkSetPrivateDataEXT)PortVulkanProcAddress("vkSetPrivateDataEXT");
    return function(device, objectType, objectHandle, privateDataSlot, data);
}
void VKAPI_CALL vkGetPrivateDataEXT(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t* pData)
{
    static PFN_vkGetPrivateDataEXT function;
    if (!function)
        function = (PFN_vkGetPrivateDataEXT)PortVulkanProcAddress("vkGetPrivateDataEXT");
    function(device, objectType, objectHandle, privateDataSlot, pData);
}
VkResult VKAPI_CALL vkQueueSetPerfHintQCOM(VkQueue queue, const VkPerfHintInfoQCOM* pPerfHintInfo)
{
    static PFN_vkQueueSetPerfHintQCOM function;
    if (!function)
        function = (PFN_vkQueueSetPerfHintQCOM)PortVulkanProcAddress("vkQueueSetPerfHintQCOM");
    return function(queue, pPerfHintInfo);
}
void VKAPI_CALL vkCmdDispatchTileQCOM(VkCommandBuffer commandBuffer, const VkDispatchTileInfoQCOM* pDispatchTileInfo)
{
    static PFN_vkCmdDispatchTileQCOM function;
    if (!function)
        function = (PFN_vkCmdDispatchTileQCOM)PortVulkanProcAddress("vkCmdDispatchTileQCOM");
    function(commandBuffer, pDispatchTileInfo);
}
void VKAPI_CALL vkCmdBeginPerTileExecutionQCOM(VkCommandBuffer commandBuffer, const VkPerTileBeginInfoQCOM* pPerTileBeginInfo)
{
    static PFN_vkCmdBeginPerTileExecutionQCOM function;
    if (!function)
        function = (PFN_vkCmdBeginPerTileExecutionQCOM)PortVulkanProcAddress("vkCmdBeginPerTileExecutionQCOM");
    function(commandBuffer, pPerTileBeginInfo);
}
void VKAPI_CALL vkCmdEndPerTileExecutionQCOM(VkCommandBuffer commandBuffer, const VkPerTileEndInfoQCOM* pPerTileEndInfo)
{
    static PFN_vkCmdEndPerTileExecutionQCOM function;
    if (!function)
        function = (PFN_vkCmdEndPerTileExecutionQCOM)PortVulkanProcAddress("vkCmdEndPerTileExecutionQCOM");
    function(commandBuffer, pPerTileEndInfo);
}
void VKAPI_CALL vkSetLatencySleepModeLegacyNV(VkDevice device, VkBool32 lowLatencyMode, VkBool32 lowLatencyBoost, uint32_t minimumIntervalUs)
{
    static PFN_vkSetLatencySleepModeLegacyNV function;
    if (!function)
        function = (PFN_vkSetLatencySleepModeLegacyNV)PortVulkanProcAddress("vkSetLatencySleepModeLegacyNV");
    function(device, lowLatencyMode, lowLatencyBoost, minimumIntervalUs);
}
void VKAPI_CALL vkLatencySleepLegacyNV(VkDevice device, VkSemaphore signalSemaphore, uint64_t value)
{
    static PFN_vkLatencySleepLegacyNV function;
    if (!function)
        function = (PFN_vkLatencySleepLegacyNV)PortVulkanProcAddress("vkLatencySleepLegacyNV");
    function(device, signalSemaphore, value);
}
void VKAPI_CALL vkSetLatencyMarkerLegacyNV(VkDevice device, uint64_t frameID, uint32_t marker)
{
    static PFN_vkSetLatencyMarkerLegacyNV function;
    if (!function)
        function = (PFN_vkSetLatencyMarkerLegacyNV)PortVulkanProcAddress("vkSetLatencyMarkerLegacyNV");
    function(device, frameID, marker);
}
void VKAPI_CALL vkGetLatencyTimingsLegacyNV(VkDevice device, void* pTimings)
{
    static PFN_vkGetLatencyTimingsLegacyNV function;
    if (!function)
        function = (PFN_vkGetLatencyTimingsLegacyNV)PortVulkanProcAddress("vkGetLatencyTimingsLegacyNV");
    function(device, pTimings);
}
void VKAPI_CALL vkQueueNotifyOutOfBandLegacyNV(VkQueue queue, uint32_t queueType)
{
    static PFN_vkQueueNotifyOutOfBandLegacyNV function;
    if (!function)
        function = (PFN_vkQueueNotifyOutOfBandLegacyNV)PortVulkanProcAddress("vkQueueNotifyOutOfBandLegacyNV");
    function(queue, queueType);
}
void VKAPI_CALL vkGetSleepStatusLegacyNV(VkDevice device, VkBool32* pLowLatencyMode)
{
    static PFN_vkGetSleepStatusLegacyNV function;
    if (!function)
        function = (PFN_vkGetSleepStatusLegacyNV)PortVulkanProcAddress("vkGetSleepStatusLegacyNV");
    function(device, pLowLatencyMode);
}
void VKAPI_CALL vkShutdownLatencyDeviceLegacyNV(VkDevice device)
{
    static PFN_vkShutdownLatencyDeviceLegacyNV function;
    if (!function)
        function = (PFN_vkShutdownLatencyDeviceLegacyNV)PortVulkanProcAddress("vkShutdownLatencyDeviceLegacyNV");
    function(device);
}
void VKAPI_CALL vkGetDescriptorSetLayoutSizeEXT(VkDevice device, VkDescriptorSetLayout layout, VkDeviceSize* pLayoutSizeInBytes)
{
    static PFN_vkGetDescriptorSetLayoutSizeEXT function;
    if (!function)
        function = (PFN_vkGetDescriptorSetLayoutSizeEXT)PortVulkanProcAddress("vkGetDescriptorSetLayoutSizeEXT");
    function(device, layout, pLayoutSizeInBytes);
}
void VKAPI_CALL vkGetDescriptorSetLayoutBindingOffsetEXT(VkDevice device, VkDescriptorSetLayout layout, uint32_t binding, VkDeviceSize* pOffset)
{
    static PFN_vkGetDescriptorSetLayoutBindingOffsetEXT function;
    if (!function)
        function = (PFN_vkGetDescriptorSetLayoutBindingOffsetEXT)PortVulkanProcAddress("vkGetDescriptorSetLayoutBindingOffsetEXT");
    function(device, layout, binding, pOffset);
}
void VKAPI_CALL vkGetDescriptorEXT(VkDevice device, const VkDescriptorGetInfoEXT* pDescriptorInfo, size_t dataSize, void* pDescriptor)
{
    static PFN_vkGetDescriptorEXT function;
    if (!function)
        function = (PFN_vkGetDescriptorEXT)PortVulkanProcAddress("vkGetDescriptorEXT");
    function(device, pDescriptorInfo, dataSize, pDescriptor);
}
void VKAPI_CALL vkCmdBindDescriptorBuffersEXT(VkCommandBuffer commandBuffer, uint32_t bufferCount, const VkDescriptorBufferBindingInfoEXT* pBindingInfos)
{
    static PFN_vkCmdBindDescriptorBuffersEXT function;
    if (!function)
        function = (PFN_vkCmdBindDescriptorBuffersEXT)PortVulkanProcAddress("vkCmdBindDescriptorBuffersEXT");
    function(commandBuffer, bufferCount, pBindingInfos);
}
void VKAPI_CALL vkCmdSetDescriptorBufferOffsetsEXT(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t setCount, const uint32_t* pBufferIndices, const VkDeviceSize* pOffsets)
{
    static PFN_vkCmdSetDescriptorBufferOffsetsEXT function;
    if (!function)
        function = (PFN_vkCmdSetDescriptorBufferOffsetsEXT)PortVulkanProcAddress("vkCmdSetDescriptorBufferOffsetsEXT");
    function(commandBuffer, pipelineBindPoint, layout, firstSet, setCount, pBufferIndices, pOffsets);
}
void VKAPI_CALL vkCmdBindDescriptorBufferEmbeddedSamplersEXT(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t set)
{
    static PFN_vkCmdBindDescriptorBufferEmbeddedSamplersEXT function;
    if (!function)
        function = (PFN_vkCmdBindDescriptorBufferEmbeddedSamplersEXT)PortVulkanProcAddress("vkCmdBindDescriptorBufferEmbeddedSamplersEXT");
    function(commandBuffer, pipelineBindPoint, layout, set);
}
VkResult VKAPI_CALL vkGetBufferOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkBufferCaptureDescriptorDataInfoEXT* pInfo, void* pData)
{
    static PFN_vkGetBufferOpaqueCaptureDescriptorDataEXT function;
    if (!function)
        function = (PFN_vkGetBufferOpaqueCaptureDescriptorDataEXT)PortVulkanProcAddress("vkGetBufferOpaqueCaptureDescriptorDataEXT");
    return function(device, pInfo, pData);
}
VkResult VKAPI_CALL vkGetImageOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkImageCaptureDescriptorDataInfoEXT* pInfo, void* pData)
{
    static PFN_vkGetImageOpaqueCaptureDescriptorDataEXT function;
    if (!function)
        function = (PFN_vkGetImageOpaqueCaptureDescriptorDataEXT)PortVulkanProcAddress("vkGetImageOpaqueCaptureDescriptorDataEXT");
    return function(device, pInfo, pData);
}
VkResult VKAPI_CALL vkGetImageViewOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkImageViewCaptureDescriptorDataInfoEXT* pInfo, void* pData)
{
    static PFN_vkGetImageViewOpaqueCaptureDescriptorDataEXT function;
    if (!function)
        function = (PFN_vkGetImageViewOpaqueCaptureDescriptorDataEXT)PortVulkanProcAddress("vkGetImageViewOpaqueCaptureDescriptorDataEXT");
    return function(device, pInfo, pData);
}
VkResult VKAPI_CALL vkGetSamplerOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkSamplerCaptureDescriptorDataInfoEXT* pInfo, void* pData)
{
    static PFN_vkGetSamplerOpaqueCaptureDescriptorDataEXT function;
    if (!function)
        function = (PFN_vkGetSamplerOpaqueCaptureDescriptorDataEXT)PortVulkanProcAddress("vkGetSamplerOpaqueCaptureDescriptorDataEXT");
    return function(device, pInfo, pData);
}
VkResult VKAPI_CALL vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkAccelerationStructureCaptureDescriptorDataInfoEXT* pInfo, void* pData)
{
    static PFN_vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT function;
    if (!function)
        function = (PFN_vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT)PortVulkanProcAddress("vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT");
    return function(device, pInfo, pData);
}
void VKAPI_CALL vkCmdSetFragmentShadingRateEnumNV(VkCommandBuffer commandBuffer, VkFragmentShadingRateNV shadingRate, const VkFragmentShadingRateCombinerOpKHR combinerOps[2])
{
    static PFN_vkCmdSetFragmentShadingRateEnumNV function;
    if (!function)
        function = (PFN_vkCmdSetFragmentShadingRateEnumNV)PortVulkanProcAddress("vkCmdSetFragmentShadingRateEnumNV");
    function(commandBuffer, shadingRate, combinerOps);
}
VkResult VKAPI_CALL vkGetDeviceFaultInfoEXT(VkDevice device, VkDeviceFaultCountsEXT* pFaultCounts, VkDeviceFaultInfoEXT* pFaultInfo)
{
    static PFN_vkGetDeviceFaultInfoEXT function;
    if (!function)
        function = (PFN_vkGetDeviceFaultInfoEXT)PortVulkanProcAddress("vkGetDeviceFaultInfoEXT");
    return function(device, pFaultCounts, pFaultInfo);
}
void VKAPI_CALL vkCmdSetVertexInputEXT(VkCommandBuffer commandBuffer, uint32_t vertexBindingDescriptionCount, const VkVertexInputBindingDescription2EXT* pVertexBindingDescriptions, uint32_t vertexAttributeDescriptionCount, const VkVertexInputAttributeDescription2EXT* pVertexAttributeDescriptions)
{
    static PFN_vkCmdSetVertexInputEXT function;
    if (!function)
        function = (PFN_vkCmdSetVertexInputEXT)PortVulkanProcAddress("vkCmdSetVertexInputEXT");
    function(commandBuffer, vertexBindingDescriptionCount, pVertexBindingDescriptions, vertexAttributeDescriptionCount, pVertexAttributeDescriptions);
}
VkResult VKAPI_CALL vkGetDeviceSubpassShadingMaxWorkgroupSizeHUAWEI(VkDevice device, VkRenderPass renderpass, VkExtent2D* pMaxWorkgroupSize)
{
    static PFN_vkGetDeviceSubpassShadingMaxWorkgroupSizeHUAWEI function;
    if (!function)
        function = (PFN_vkGetDeviceSubpassShadingMaxWorkgroupSizeHUAWEI)PortVulkanProcAddress("vkGetDeviceSubpassShadingMaxWorkgroupSizeHUAWEI");
    return function(device, renderpass, pMaxWorkgroupSize);
}
void VKAPI_CALL vkCmdSubpassShadingHUAWEI(VkCommandBuffer commandBuffer)
{
    static PFN_vkCmdSubpassShadingHUAWEI function;
    if (!function)
        function = (PFN_vkCmdSubpassShadingHUAWEI)PortVulkanProcAddress("vkCmdSubpassShadingHUAWEI");
    function(commandBuffer);
}
void VKAPI_CALL vkCmdBindInvocationMaskHUAWEI(VkCommandBuffer commandBuffer, VkImageView imageView, VkImageLayout imageLayout)
{
    static PFN_vkCmdBindInvocationMaskHUAWEI function;
    if (!function)
        function = (PFN_vkCmdBindInvocationMaskHUAWEI)PortVulkanProcAddress("vkCmdBindInvocationMaskHUAWEI");
    function(commandBuffer, imageView, imageLayout);
}
VkResult VKAPI_CALL vkGetMemoryRemoteAddressNV(VkDevice device, const VkMemoryGetRemoteAddressInfoNV* pMemoryGetRemoteAddressInfo, VkRemoteAddressNV* pAddress)
{
    static PFN_vkGetMemoryRemoteAddressNV function;
    if (!function)
        function = (PFN_vkGetMemoryRemoteAddressNV)PortVulkanProcAddress("vkGetMemoryRemoteAddressNV");
    return function(device, pMemoryGetRemoteAddressInfo, pAddress);
}
VkResult VKAPI_CALL vkGetPipelinePropertiesEXT(VkDevice device, const VkPipelineInfoKHR* pPipelineInfo, VkBaseOutStructure* pPipelineProperties)
{
    static PFN_vkGetPipelinePropertiesEXT function;
    if (!function)
        function = (PFN_vkGetPipelinePropertiesEXT)PortVulkanProcAddress("vkGetPipelinePropertiesEXT");
    return function(device, pPipelineInfo, pPipelineProperties);
}
void VKAPI_CALL vkCmdSetPatchControlPointsEXT(VkCommandBuffer commandBuffer, uint32_t patchControlPoints)
{
    static PFN_vkCmdSetPatchControlPointsEXT function;
    if (!function)
        function = (PFN_vkCmdSetPatchControlPointsEXT)PortVulkanProcAddress("vkCmdSetPatchControlPointsEXT");
    function(commandBuffer, patchControlPoints);
}
void VKAPI_CALL vkCmdSetRasterizerDiscardEnableEXT(VkCommandBuffer commandBuffer, VkBool32 rasterizerDiscardEnable)
{
    static PFN_vkCmdSetRasterizerDiscardEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetRasterizerDiscardEnableEXT)PortVulkanProcAddress("vkCmdSetRasterizerDiscardEnableEXT");
    function(commandBuffer, rasterizerDiscardEnable);
}
void VKAPI_CALL vkCmdSetDepthBiasEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthBiasEnable)
{
    static PFN_vkCmdSetDepthBiasEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthBiasEnableEXT)PortVulkanProcAddress("vkCmdSetDepthBiasEnableEXT");
    function(commandBuffer, depthBiasEnable);
}
void VKAPI_CALL vkCmdSetLogicOpEXT(VkCommandBuffer commandBuffer, VkLogicOp logicOp)
{
    static PFN_vkCmdSetLogicOpEXT function;
    if (!function)
        function = (PFN_vkCmdSetLogicOpEXT)PortVulkanProcAddress("vkCmdSetLogicOpEXT");
    function(commandBuffer, logicOp);
}
void VKAPI_CALL vkCmdSetPrimitiveRestartEnableEXT(VkCommandBuffer commandBuffer, VkBool32 primitiveRestartEnable)
{
    static PFN_vkCmdSetPrimitiveRestartEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetPrimitiveRestartEnableEXT)PortVulkanProcAddress("vkCmdSetPrimitiveRestartEnableEXT");
    function(commandBuffer, primitiveRestartEnable);
}
void VKAPI_CALL vkCmdSetColorWriteEnableEXT(VkCommandBuffer commandBuffer, uint32_t attachmentCount, const VkBool32* pColorWriteEnables)
{
    static PFN_vkCmdSetColorWriteEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetColorWriteEnableEXT)PortVulkanProcAddress("vkCmdSetColorWriteEnableEXT");
    function(commandBuffer, attachmentCount, pColorWriteEnables);
}
void VKAPI_CALL vkCmdDrawMultiEXT(VkCommandBuffer commandBuffer, uint32_t drawCount, const VkMultiDrawInfoEXT* pVertexInfo, uint32_t instanceCount, uint32_t firstInstance, uint32_t stride)
{
    static PFN_vkCmdDrawMultiEXT function;
    if (!function)
        function = (PFN_vkCmdDrawMultiEXT)PortVulkanProcAddress("vkCmdDrawMultiEXT");
    function(commandBuffer, drawCount, pVertexInfo, instanceCount, firstInstance, stride);
}
void VKAPI_CALL vkCmdDrawMultiIndexedEXT(VkCommandBuffer commandBuffer, uint32_t drawCount, const VkMultiDrawIndexedInfoEXT* pIndexInfo, uint32_t instanceCount, uint32_t firstInstance, uint32_t stride, const int32_t* pVertexOffset)
{
    static PFN_vkCmdDrawMultiIndexedEXT function;
    if (!function)
        function = (PFN_vkCmdDrawMultiIndexedEXT)PortVulkanProcAddress("vkCmdDrawMultiIndexedEXT");
    function(commandBuffer, drawCount, pIndexInfo, instanceCount, firstInstance, stride, pVertexOffset);
}
VkResult VKAPI_CALL vkCreateMicromapEXT(VkDevice device, const VkMicromapCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkMicromapEXT* pMicromap)
{
    static PFN_vkCreateMicromapEXT function;
    if (!function)
        function = (PFN_vkCreateMicromapEXT)PortVulkanProcAddress("vkCreateMicromapEXT");
    return function(device, pCreateInfo, pAllocator, pMicromap);
}
void VKAPI_CALL vkDestroyMicromapEXT(VkDevice device, VkMicromapEXT micromap, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyMicromapEXT function;
    if (!function)
        function = (PFN_vkDestroyMicromapEXT)PortVulkanProcAddress("vkDestroyMicromapEXT");
    function(device, micromap, pAllocator);
}
void VKAPI_CALL vkCmdBuildMicromapsEXT(VkCommandBuffer commandBuffer, uint32_t infoCount, const VkMicromapBuildInfoEXT* pInfos)
{
    static PFN_vkCmdBuildMicromapsEXT function;
    if (!function)
        function = (PFN_vkCmdBuildMicromapsEXT)PortVulkanProcAddress("vkCmdBuildMicromapsEXT");
    function(commandBuffer, infoCount, pInfos);
}
VkResult VKAPI_CALL vkBuildMicromapsEXT(VkDevice device, VkDeferredOperationKHR deferredOperation, uint32_t infoCount, const VkMicromapBuildInfoEXT* pInfos)
{
    static PFN_vkBuildMicromapsEXT function;
    if (!function)
        function = (PFN_vkBuildMicromapsEXT)PortVulkanProcAddress("vkBuildMicromapsEXT");
    return function(device, deferredOperation, infoCount, pInfos);
}
VkResult VKAPI_CALL vkCopyMicromapEXT(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyMicromapInfoEXT* pInfo)
{
    static PFN_vkCopyMicromapEXT function;
    if (!function)
        function = (PFN_vkCopyMicromapEXT)PortVulkanProcAddress("vkCopyMicromapEXT");
    return function(device, deferredOperation, pInfo);
}
VkResult VKAPI_CALL vkCopyMicromapToMemoryEXT(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyMicromapToMemoryInfoEXT* pInfo)
{
    static PFN_vkCopyMicromapToMemoryEXT function;
    if (!function)
        function = (PFN_vkCopyMicromapToMemoryEXT)PortVulkanProcAddress("vkCopyMicromapToMemoryEXT");
    return function(device, deferredOperation, pInfo);
}
VkResult VKAPI_CALL vkCopyMemoryToMicromapEXT(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyMemoryToMicromapInfoEXT* pInfo)
{
    static PFN_vkCopyMemoryToMicromapEXT function;
    if (!function)
        function = (PFN_vkCopyMemoryToMicromapEXT)PortVulkanProcAddress("vkCopyMemoryToMicromapEXT");
    return function(device, deferredOperation, pInfo);
}
VkResult VKAPI_CALL vkWriteMicromapsPropertiesEXT(VkDevice device, uint32_t micromapCount, const VkMicromapEXT* pMicromaps, VkQueryType queryType, size_t dataSize, void* pData, size_t stride)
{
    static PFN_vkWriteMicromapsPropertiesEXT function;
    if (!function)
        function = (PFN_vkWriteMicromapsPropertiesEXT)PortVulkanProcAddress("vkWriteMicromapsPropertiesEXT");
    return function(device, micromapCount, pMicromaps, queryType, dataSize, pData, stride);
}
void VKAPI_CALL vkCmdCopyMicromapEXT(VkCommandBuffer commandBuffer, const VkCopyMicromapInfoEXT* pInfo)
{
    static PFN_vkCmdCopyMicromapEXT function;
    if (!function)
        function = (PFN_vkCmdCopyMicromapEXT)PortVulkanProcAddress("vkCmdCopyMicromapEXT");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdCopyMicromapToMemoryEXT(VkCommandBuffer commandBuffer, const VkCopyMicromapToMemoryInfoEXT* pInfo)
{
    static PFN_vkCmdCopyMicromapToMemoryEXT function;
    if (!function)
        function = (PFN_vkCmdCopyMicromapToMemoryEXT)PortVulkanProcAddress("vkCmdCopyMicromapToMemoryEXT");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdCopyMemoryToMicromapEXT(VkCommandBuffer commandBuffer, const VkCopyMemoryToMicromapInfoEXT* pInfo)
{
    static PFN_vkCmdCopyMemoryToMicromapEXT function;
    if (!function)
        function = (PFN_vkCmdCopyMemoryToMicromapEXT)PortVulkanProcAddress("vkCmdCopyMemoryToMicromapEXT");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdWriteMicromapsPropertiesEXT(VkCommandBuffer commandBuffer, uint32_t micromapCount, const VkMicromapEXT* pMicromaps, VkQueryType queryType, VkQueryPool queryPool, uint32_t firstQuery)
{
    static PFN_vkCmdWriteMicromapsPropertiesEXT function;
    if (!function)
        function = (PFN_vkCmdWriteMicromapsPropertiesEXT)PortVulkanProcAddress("vkCmdWriteMicromapsPropertiesEXT");
    function(commandBuffer, micromapCount, pMicromaps, queryType, queryPool, firstQuery);
}
void VKAPI_CALL vkGetDeviceMicromapCompatibilityEXT(VkDevice device, const VkMicromapVersionInfoEXT* pVersionInfo, VkAccelerationStructureCompatibilityKHR* pCompatibility)
{
    static PFN_vkGetDeviceMicromapCompatibilityEXT function;
    if (!function)
        function = (PFN_vkGetDeviceMicromapCompatibilityEXT)PortVulkanProcAddress("vkGetDeviceMicromapCompatibilityEXT");
    function(device, pVersionInfo, pCompatibility);
}
void VKAPI_CALL vkGetMicromapBuildSizesEXT(VkDevice device, VkAccelerationStructureBuildTypeKHR buildType, const VkMicromapBuildInfoEXT* pBuildInfo, VkMicromapBuildSizesInfoEXT* pSizeInfo)
{
    static PFN_vkGetMicromapBuildSizesEXT function;
    if (!function)
        function = (PFN_vkGetMicromapBuildSizesEXT)PortVulkanProcAddress("vkGetMicromapBuildSizesEXT");
    function(device, buildType, pBuildInfo, pSizeInfo);
}
void VKAPI_CALL vkCmdDrawClusterHUAWEI(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ)
{
    static PFN_vkCmdDrawClusterHUAWEI function;
    if (!function)
        function = (PFN_vkCmdDrawClusterHUAWEI)PortVulkanProcAddress("vkCmdDrawClusterHUAWEI");
    function(commandBuffer, groupCountX, groupCountY, groupCountZ);
}
void VKAPI_CALL vkCmdDrawClusterIndirectHUAWEI(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset)
{
    static PFN_vkCmdDrawClusterIndirectHUAWEI function;
    if (!function)
        function = (PFN_vkCmdDrawClusterIndirectHUAWEI)PortVulkanProcAddress("vkCmdDrawClusterIndirectHUAWEI");
    function(commandBuffer, buffer, offset);
}
void VKAPI_CALL vkSetDeviceMemoryPriorityEXT(VkDevice device, VkDeviceMemory memory, float priority)
{
    static PFN_vkSetDeviceMemoryPriorityEXT function;
    if (!function)
        function = (PFN_vkSetDeviceMemoryPriorityEXT)PortVulkanProcAddress("vkSetDeviceMemoryPriorityEXT");
    function(device, memory, priority);
}
void VKAPI_CALL vkCmdSetDispatchParametersARM(VkCommandBuffer commandBuffer, const VkDispatchParametersARM* pDispatchParameters)
{
    static PFN_vkCmdSetDispatchParametersARM function;
    if (!function)
        function = (PFN_vkCmdSetDispatchParametersARM)PortVulkanProcAddress("vkCmdSetDispatchParametersARM");
    function(commandBuffer, pDispatchParameters);
}
void VKAPI_CALL vkGetDescriptorSetLayoutHostMappingInfoVALVE(VkDevice device, const VkDescriptorSetBindingReferenceVALVE* pBindingReference, VkDescriptorSetLayoutHostMappingInfoVALVE* pHostMapping)
{
    static PFN_vkGetDescriptorSetLayoutHostMappingInfoVALVE function;
    if (!function)
        function = (PFN_vkGetDescriptorSetLayoutHostMappingInfoVALVE)PortVulkanProcAddress("vkGetDescriptorSetLayoutHostMappingInfoVALVE");
    function(device, pBindingReference, pHostMapping);
}
void VKAPI_CALL vkGetDescriptorSetHostMappingVALVE(VkDevice device, VkDescriptorSet descriptorSet, void** ppData)
{
    static PFN_vkGetDescriptorSetHostMappingVALVE function;
    if (!function)
        function = (PFN_vkGetDescriptorSetHostMappingVALVE)PortVulkanProcAddress("vkGetDescriptorSetHostMappingVALVE");
    function(device, descriptorSet, ppData);
}
void VKAPI_CALL vkCmdCopyMemoryIndirectNV(VkCommandBuffer commandBuffer, VkDeviceAddress copyBufferAddress, uint32_t copyCount, uint32_t stride)
{
    static PFN_vkCmdCopyMemoryIndirectNV function;
    if (!function)
        function = (PFN_vkCmdCopyMemoryIndirectNV)PortVulkanProcAddress("vkCmdCopyMemoryIndirectNV");
    function(commandBuffer, copyBufferAddress, copyCount, stride);
}
void VKAPI_CALL vkCmdCopyMemoryToImageIndirectNV(VkCommandBuffer commandBuffer, VkDeviceAddress copyBufferAddress, uint32_t copyCount, uint32_t stride, VkImage dstImage, VkImageLayout dstImageLayout, const VkImageSubresourceLayers* pImageSubresources)
{
    static PFN_vkCmdCopyMemoryToImageIndirectNV function;
    if (!function)
        function = (PFN_vkCmdCopyMemoryToImageIndirectNV)PortVulkanProcAddress("vkCmdCopyMemoryToImageIndirectNV");
    function(commandBuffer, copyBufferAddress, copyCount, stride, dstImage, dstImageLayout, pImageSubresources);
}
void VKAPI_CALL vkCmdDecompressMemoryNV(VkCommandBuffer commandBuffer, uint32_t decompressRegionCount, const VkDecompressMemoryRegionNV* pDecompressMemoryRegions)
{
    static PFN_vkCmdDecompressMemoryNV function;
    if (!function)
        function = (PFN_vkCmdDecompressMemoryNV)PortVulkanProcAddress("vkCmdDecompressMemoryNV");
    function(commandBuffer, decompressRegionCount, pDecompressMemoryRegions);
}
void VKAPI_CALL vkCmdDecompressMemoryIndirectCountNV(VkCommandBuffer commandBuffer, VkDeviceAddress indirectCommandsAddress, VkDeviceAddress indirectCommandsCountAddress, uint32_t stride)
{
    static PFN_vkCmdDecompressMemoryIndirectCountNV function;
    if (!function)
        function = (PFN_vkCmdDecompressMemoryIndirectCountNV)PortVulkanProcAddress("vkCmdDecompressMemoryIndirectCountNV");
    function(commandBuffer, indirectCommandsAddress, indirectCommandsCountAddress, stride);
}
void VKAPI_CALL vkGetPipelineIndirectMemoryRequirementsNV(VkDevice device, const VkComputePipelineCreateInfo* pCreateInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetPipelineIndirectMemoryRequirementsNV function;
    if (!function)
        function = (PFN_vkGetPipelineIndirectMemoryRequirementsNV)PortVulkanProcAddress("vkGetPipelineIndirectMemoryRequirementsNV");
    function(device, pCreateInfo, pMemoryRequirements);
}
void VKAPI_CALL vkCmdUpdatePipelineIndirectBufferNV(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline)
{
    static PFN_vkCmdUpdatePipelineIndirectBufferNV function;
    if (!function)
        function = (PFN_vkCmdUpdatePipelineIndirectBufferNV)PortVulkanProcAddress("vkCmdUpdatePipelineIndirectBufferNV");
    function(commandBuffer, pipelineBindPoint, pipeline);
}
VkDeviceAddress VKAPI_CALL vkGetPipelineIndirectDeviceAddressNV(VkDevice device, const VkPipelineIndirectDeviceAddressInfoNV* pInfo)
{
    static PFN_vkGetPipelineIndirectDeviceAddressNV function;
    if (!function)
        function = (PFN_vkGetPipelineIndirectDeviceAddressNV)PortVulkanProcAddress("vkGetPipelineIndirectDeviceAddressNV");
    return function(device, pInfo);
}
void VKAPI_CALL vkCmdSetDepthClampEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthClampEnable)
{
    static PFN_vkCmdSetDepthClampEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthClampEnableEXT)PortVulkanProcAddress("vkCmdSetDepthClampEnableEXT");
    function(commandBuffer, depthClampEnable);
}
void VKAPI_CALL vkCmdSetPolygonModeEXT(VkCommandBuffer commandBuffer, VkPolygonMode polygonMode)
{
    static PFN_vkCmdSetPolygonModeEXT function;
    if (!function)
        function = (PFN_vkCmdSetPolygonModeEXT)PortVulkanProcAddress("vkCmdSetPolygonModeEXT");
    function(commandBuffer, polygonMode);
}
void VKAPI_CALL vkCmdSetRasterizationSamplesEXT(VkCommandBuffer commandBuffer, VkSampleCountFlagBits rasterizationSamples)
{
    static PFN_vkCmdSetRasterizationSamplesEXT function;
    if (!function)
        function = (PFN_vkCmdSetRasterizationSamplesEXT)PortVulkanProcAddress("vkCmdSetRasterizationSamplesEXT");
    function(commandBuffer, rasterizationSamples);
}
void VKAPI_CALL vkCmdSetSampleMaskEXT(VkCommandBuffer commandBuffer, VkSampleCountFlagBits samples, const VkSampleMask* pSampleMask)
{
    static PFN_vkCmdSetSampleMaskEXT function;
    if (!function)
        function = (PFN_vkCmdSetSampleMaskEXT)PortVulkanProcAddress("vkCmdSetSampleMaskEXT");
    function(commandBuffer, samples, pSampleMask);
}
void VKAPI_CALL vkCmdSetAlphaToCoverageEnableEXT(VkCommandBuffer commandBuffer, VkBool32 alphaToCoverageEnable)
{
    static PFN_vkCmdSetAlphaToCoverageEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetAlphaToCoverageEnableEXT)PortVulkanProcAddress("vkCmdSetAlphaToCoverageEnableEXT");
    function(commandBuffer, alphaToCoverageEnable);
}
void VKAPI_CALL vkCmdSetAlphaToOneEnableEXT(VkCommandBuffer commandBuffer, VkBool32 alphaToOneEnable)
{
    static PFN_vkCmdSetAlphaToOneEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetAlphaToOneEnableEXT)PortVulkanProcAddress("vkCmdSetAlphaToOneEnableEXT");
    function(commandBuffer, alphaToOneEnable);
}
void VKAPI_CALL vkCmdSetLogicOpEnableEXT(VkCommandBuffer commandBuffer, VkBool32 logicOpEnable)
{
    static PFN_vkCmdSetLogicOpEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetLogicOpEnableEXT)PortVulkanProcAddress("vkCmdSetLogicOpEnableEXT");
    function(commandBuffer, logicOpEnable);
}
void VKAPI_CALL vkCmdSetColorBlendEnableEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkBool32* pColorBlendEnables)
{
    static PFN_vkCmdSetColorBlendEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetColorBlendEnableEXT)PortVulkanProcAddress("vkCmdSetColorBlendEnableEXT");
    function(commandBuffer, firstAttachment, attachmentCount, pColorBlendEnables);
}
void VKAPI_CALL vkCmdSetColorBlendEquationEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorBlendEquationEXT* pColorBlendEquations)
{
    static PFN_vkCmdSetColorBlendEquationEXT function;
    if (!function)
        function = (PFN_vkCmdSetColorBlendEquationEXT)PortVulkanProcAddress("vkCmdSetColorBlendEquationEXT");
    function(commandBuffer, firstAttachment, attachmentCount, pColorBlendEquations);
}
void VKAPI_CALL vkCmdSetColorWriteMaskEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorComponentFlags* pColorWriteMasks)
{
    static PFN_vkCmdSetColorWriteMaskEXT function;
    if (!function)
        function = (PFN_vkCmdSetColorWriteMaskEXT)PortVulkanProcAddress("vkCmdSetColorWriteMaskEXT");
    function(commandBuffer, firstAttachment, attachmentCount, pColorWriteMasks);
}
void VKAPI_CALL vkCmdSetTessellationDomainOriginEXT(VkCommandBuffer commandBuffer, VkTessellationDomainOrigin domainOrigin)
{
    static PFN_vkCmdSetTessellationDomainOriginEXT function;
    if (!function)
        function = (PFN_vkCmdSetTessellationDomainOriginEXT)PortVulkanProcAddress("vkCmdSetTessellationDomainOriginEXT");
    function(commandBuffer, domainOrigin);
}
void VKAPI_CALL vkCmdSetRasterizationStreamEXT(VkCommandBuffer commandBuffer, uint32_t rasterizationStream)
{
    static PFN_vkCmdSetRasterizationStreamEXT function;
    if (!function)
        function = (PFN_vkCmdSetRasterizationStreamEXT)PortVulkanProcAddress("vkCmdSetRasterizationStreamEXT");
    function(commandBuffer, rasterizationStream);
}
void VKAPI_CALL vkCmdSetConservativeRasterizationModeEXT(VkCommandBuffer commandBuffer, VkConservativeRasterizationModeEXT conservativeRasterizationMode)
{
    static PFN_vkCmdSetConservativeRasterizationModeEXT function;
    if (!function)
        function = (PFN_vkCmdSetConservativeRasterizationModeEXT)PortVulkanProcAddress("vkCmdSetConservativeRasterizationModeEXT");
    function(commandBuffer, conservativeRasterizationMode);
}
void VKAPI_CALL vkCmdSetExtraPrimitiveOverestimationSizeEXT(VkCommandBuffer commandBuffer, float extraPrimitiveOverestimationSize)
{
    static PFN_vkCmdSetExtraPrimitiveOverestimationSizeEXT function;
    if (!function)
        function = (PFN_vkCmdSetExtraPrimitiveOverestimationSizeEXT)PortVulkanProcAddress("vkCmdSetExtraPrimitiveOverestimationSizeEXT");
    function(commandBuffer, extraPrimitiveOverestimationSize);
}
void VKAPI_CALL vkCmdSetDepthClipEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthClipEnable)
{
    static PFN_vkCmdSetDepthClipEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthClipEnableEXT)PortVulkanProcAddress("vkCmdSetDepthClipEnableEXT");
    function(commandBuffer, depthClipEnable);
}
void VKAPI_CALL vkCmdSetSampleLocationsEnableEXT(VkCommandBuffer commandBuffer, VkBool32 sampleLocationsEnable)
{
    static PFN_vkCmdSetSampleLocationsEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetSampleLocationsEnableEXT)PortVulkanProcAddress("vkCmdSetSampleLocationsEnableEXT");
    function(commandBuffer, sampleLocationsEnable);
}
void VKAPI_CALL vkCmdSetColorBlendAdvancedEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorBlendAdvancedEXT* pColorBlendAdvanced)
{
    static PFN_vkCmdSetColorBlendAdvancedEXT function;
    if (!function)
        function = (PFN_vkCmdSetColorBlendAdvancedEXT)PortVulkanProcAddress("vkCmdSetColorBlendAdvancedEXT");
    function(commandBuffer, firstAttachment, attachmentCount, pColorBlendAdvanced);
}
void VKAPI_CALL vkCmdSetProvokingVertexModeEXT(VkCommandBuffer commandBuffer, VkProvokingVertexModeEXT provokingVertexMode)
{
    static PFN_vkCmdSetProvokingVertexModeEXT function;
    if (!function)
        function = (PFN_vkCmdSetProvokingVertexModeEXT)PortVulkanProcAddress("vkCmdSetProvokingVertexModeEXT");
    function(commandBuffer, provokingVertexMode);
}
void VKAPI_CALL vkCmdSetLineRasterizationModeEXT(VkCommandBuffer commandBuffer, VkLineRasterizationModeEXT lineRasterizationMode)
{
    static PFN_vkCmdSetLineRasterizationModeEXT function;
    if (!function)
        function = (PFN_vkCmdSetLineRasterizationModeEXT)PortVulkanProcAddress("vkCmdSetLineRasterizationModeEXT");
    function(commandBuffer, lineRasterizationMode);
}
void VKAPI_CALL vkCmdSetLineStippleEnableEXT(VkCommandBuffer commandBuffer, VkBool32 stippledLineEnable)
{
    static PFN_vkCmdSetLineStippleEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetLineStippleEnableEXT)PortVulkanProcAddress("vkCmdSetLineStippleEnableEXT");
    function(commandBuffer, stippledLineEnable);
}
void VKAPI_CALL vkCmdSetDepthClipNegativeOneToOneEXT(VkCommandBuffer commandBuffer, VkBool32 negativeOneToOne)
{
    static PFN_vkCmdSetDepthClipNegativeOneToOneEXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthClipNegativeOneToOneEXT)PortVulkanProcAddress("vkCmdSetDepthClipNegativeOneToOneEXT");
    function(commandBuffer, negativeOneToOne);
}
void VKAPI_CALL vkCmdSetViewportWScalingEnableNV(VkCommandBuffer commandBuffer, VkBool32 viewportWScalingEnable)
{
    static PFN_vkCmdSetViewportWScalingEnableNV function;
    if (!function)
        function = (PFN_vkCmdSetViewportWScalingEnableNV)PortVulkanProcAddress("vkCmdSetViewportWScalingEnableNV");
    function(commandBuffer, viewportWScalingEnable);
}
void VKAPI_CALL vkCmdSetViewportSwizzleNV(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewportSwizzleNV* pViewportSwizzles)
{
    static PFN_vkCmdSetViewportSwizzleNV function;
    if (!function)
        function = (PFN_vkCmdSetViewportSwizzleNV)PortVulkanProcAddress("vkCmdSetViewportSwizzleNV");
    function(commandBuffer, firstViewport, viewportCount, pViewportSwizzles);
}
void VKAPI_CALL vkCmdSetCoverageToColorEnableNV(VkCommandBuffer commandBuffer, VkBool32 coverageToColorEnable)
{
    static PFN_vkCmdSetCoverageToColorEnableNV function;
    if (!function)
        function = (PFN_vkCmdSetCoverageToColorEnableNV)PortVulkanProcAddress("vkCmdSetCoverageToColorEnableNV");
    function(commandBuffer, coverageToColorEnable);
}
void VKAPI_CALL vkCmdSetCoverageToColorLocationNV(VkCommandBuffer commandBuffer, uint32_t coverageToColorLocation)
{
    static PFN_vkCmdSetCoverageToColorLocationNV function;
    if (!function)
        function = (PFN_vkCmdSetCoverageToColorLocationNV)PortVulkanProcAddress("vkCmdSetCoverageToColorLocationNV");
    function(commandBuffer, coverageToColorLocation);
}
void VKAPI_CALL vkCmdSetCoverageModulationModeNV(VkCommandBuffer commandBuffer, VkCoverageModulationModeNV coverageModulationMode)
{
    static PFN_vkCmdSetCoverageModulationModeNV function;
    if (!function)
        function = (PFN_vkCmdSetCoverageModulationModeNV)PortVulkanProcAddress("vkCmdSetCoverageModulationModeNV");
    function(commandBuffer, coverageModulationMode);
}
void VKAPI_CALL vkCmdSetCoverageModulationTableEnableNV(VkCommandBuffer commandBuffer, VkBool32 coverageModulationTableEnable)
{
    static PFN_vkCmdSetCoverageModulationTableEnableNV function;
    if (!function)
        function = (PFN_vkCmdSetCoverageModulationTableEnableNV)PortVulkanProcAddress("vkCmdSetCoverageModulationTableEnableNV");
    function(commandBuffer, coverageModulationTableEnable);
}
void VKAPI_CALL vkCmdSetCoverageModulationTableNV(VkCommandBuffer commandBuffer, uint32_t coverageModulationTableCount, const float* pCoverageModulationTable)
{
    static PFN_vkCmdSetCoverageModulationTableNV function;
    if (!function)
        function = (PFN_vkCmdSetCoverageModulationTableNV)PortVulkanProcAddress("vkCmdSetCoverageModulationTableNV");
    function(commandBuffer, coverageModulationTableCount, pCoverageModulationTable);
}
void VKAPI_CALL vkCmdSetShadingRateImageEnableNV(VkCommandBuffer commandBuffer, VkBool32 shadingRateImageEnable)
{
    static PFN_vkCmdSetShadingRateImageEnableNV function;
    if (!function)
        function = (PFN_vkCmdSetShadingRateImageEnableNV)PortVulkanProcAddress("vkCmdSetShadingRateImageEnableNV");
    function(commandBuffer, shadingRateImageEnable);
}
void VKAPI_CALL vkCmdSetRepresentativeFragmentTestEnableNV(VkCommandBuffer commandBuffer, VkBool32 representativeFragmentTestEnable)
{
    static PFN_vkCmdSetRepresentativeFragmentTestEnableNV function;
    if (!function)
        function = (PFN_vkCmdSetRepresentativeFragmentTestEnableNV)PortVulkanProcAddress("vkCmdSetRepresentativeFragmentTestEnableNV");
    function(commandBuffer, representativeFragmentTestEnable);
}
void VKAPI_CALL vkCmdSetCoverageReductionModeNV(VkCommandBuffer commandBuffer, VkCoverageReductionModeNV coverageReductionMode)
{
    static PFN_vkCmdSetCoverageReductionModeNV function;
    if (!function)
        function = (PFN_vkCmdSetCoverageReductionModeNV)PortVulkanProcAddress("vkCmdSetCoverageReductionModeNV");
    function(commandBuffer, coverageReductionMode);
}
VkResult VKAPI_CALL vkCreateTensorARM(VkDevice device, const VkTensorCreateInfoARM* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkTensorARM* pTensor)
{
    static PFN_vkCreateTensorARM function;
    if (!function)
        function = (PFN_vkCreateTensorARM)PortVulkanProcAddress("vkCreateTensorARM");
    return function(device, pCreateInfo, pAllocator, pTensor);
}
void VKAPI_CALL vkDestroyTensorARM(VkDevice device, VkTensorARM tensor, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyTensorARM function;
    if (!function)
        function = (PFN_vkDestroyTensorARM)PortVulkanProcAddress("vkDestroyTensorARM");
    function(device, tensor, pAllocator);
}
VkResult VKAPI_CALL vkCreateTensorViewARM(VkDevice device, const VkTensorViewCreateInfoARM* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkTensorViewARM* pView)
{
    static PFN_vkCreateTensorViewARM function;
    if (!function)
        function = (PFN_vkCreateTensorViewARM)PortVulkanProcAddress("vkCreateTensorViewARM");
    return function(device, pCreateInfo, pAllocator, pView);
}
void VKAPI_CALL vkDestroyTensorViewARM(VkDevice device, VkTensorViewARM tensorView, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyTensorViewARM function;
    if (!function)
        function = (PFN_vkDestroyTensorViewARM)PortVulkanProcAddress("vkDestroyTensorViewARM");
    function(device, tensorView, pAllocator);
}
void VKAPI_CALL vkGetTensorMemoryRequirementsARM(VkDevice device, const VkTensorMemoryRequirementsInfoARM* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetTensorMemoryRequirementsARM function;
    if (!function)
        function = (PFN_vkGetTensorMemoryRequirementsARM)PortVulkanProcAddress("vkGetTensorMemoryRequirementsARM");
    function(device, pInfo, pMemoryRequirements);
}
VkResult VKAPI_CALL vkBindTensorMemoryARM(VkDevice device, uint32_t bindInfoCount, const VkBindTensorMemoryInfoARM* pBindInfos)
{
    static PFN_vkBindTensorMemoryARM function;
    if (!function)
        function = (PFN_vkBindTensorMemoryARM)PortVulkanProcAddress("vkBindTensorMemoryARM");
    return function(device, bindInfoCount, pBindInfos);
}
void VKAPI_CALL vkGetDeviceTensorMemoryRequirementsARM(VkDevice device, const VkDeviceTensorMemoryRequirementsARM* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetDeviceTensorMemoryRequirementsARM function;
    if (!function)
        function = (PFN_vkGetDeviceTensorMemoryRequirementsARM)PortVulkanProcAddress("vkGetDeviceTensorMemoryRequirementsARM");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkCmdCopyTensorARM(VkCommandBuffer commandBuffer, const VkCopyTensorInfoARM* pCopyTensorInfo)
{
    static PFN_vkCmdCopyTensorARM function;
    if (!function)
        function = (PFN_vkCmdCopyTensorARM)PortVulkanProcAddress("vkCmdCopyTensorARM");
    function(commandBuffer, pCopyTensorInfo);
}
void VKAPI_CALL vkGetPhysicalDeviceExternalTensorPropertiesARM(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalTensorInfoARM* pExternalTensorInfo, VkExternalTensorPropertiesARM* pExternalTensorProperties)
{
    static PFN_vkGetPhysicalDeviceExternalTensorPropertiesARM function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceExternalTensorPropertiesARM)PortVulkanProcAddress("vkGetPhysicalDeviceExternalTensorPropertiesARM");
    function(physicalDevice, pExternalTensorInfo, pExternalTensorProperties);
}
VkResult VKAPI_CALL vkGetTensorOpaqueCaptureDescriptorDataARM(VkDevice device, const VkTensorCaptureDescriptorDataInfoARM* pInfo, void* pData)
{
    static PFN_vkGetTensorOpaqueCaptureDescriptorDataARM function;
    if (!function)
        function = (PFN_vkGetTensorOpaqueCaptureDescriptorDataARM)PortVulkanProcAddress("vkGetTensorOpaqueCaptureDescriptorDataARM");
    return function(device, pInfo, pData);
}
VkResult VKAPI_CALL vkGetTensorViewOpaqueCaptureDescriptorDataARM(VkDevice device, const VkTensorViewCaptureDescriptorDataInfoARM* pInfo, void* pData)
{
    static PFN_vkGetTensorViewOpaqueCaptureDescriptorDataARM function;
    if (!function)
        function = (PFN_vkGetTensorViewOpaqueCaptureDescriptorDataARM)PortVulkanProcAddress("vkGetTensorViewOpaqueCaptureDescriptorDataARM");
    return function(device, pInfo, pData);
}
void VKAPI_CALL vkGetShaderModuleIdentifierEXT(VkDevice device, VkShaderModule shaderModule, VkShaderModuleIdentifierEXT* pIdentifier)
{
    static PFN_vkGetShaderModuleIdentifierEXT function;
    if (!function)
        function = (PFN_vkGetShaderModuleIdentifierEXT)PortVulkanProcAddress("vkGetShaderModuleIdentifierEXT");
    function(device, shaderModule, pIdentifier);
}
void VKAPI_CALL vkGetShaderModuleCreateInfoIdentifierEXT(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, VkShaderModuleIdentifierEXT* pIdentifier)
{
    static PFN_vkGetShaderModuleCreateInfoIdentifierEXT function;
    if (!function)
        function = (PFN_vkGetShaderModuleCreateInfoIdentifierEXT)PortVulkanProcAddress("vkGetShaderModuleCreateInfoIdentifierEXT");
    function(device, pCreateInfo, pIdentifier);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceOpticalFlowImageFormatsNV(VkPhysicalDevice physicalDevice, const VkOpticalFlowImageFormatInfoNV* pOpticalFlowImageFormatInfo, uint32_t* pFormatCount, VkOpticalFlowImageFormatPropertiesNV* pImageFormatProperties)
{
    static PFN_vkGetPhysicalDeviceOpticalFlowImageFormatsNV function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceOpticalFlowImageFormatsNV)PortVulkanProcAddress("vkGetPhysicalDeviceOpticalFlowImageFormatsNV");
    return function(physicalDevice, pOpticalFlowImageFormatInfo, pFormatCount, pImageFormatProperties);
}
VkResult VKAPI_CALL vkCreateOpticalFlowSessionNV(VkDevice device, const VkOpticalFlowSessionCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkOpticalFlowSessionNV* pSession)
{
    static PFN_vkCreateOpticalFlowSessionNV function;
    if (!function)
        function = (PFN_vkCreateOpticalFlowSessionNV)PortVulkanProcAddress("vkCreateOpticalFlowSessionNV");
    return function(device, pCreateInfo, pAllocator, pSession);
}
void VKAPI_CALL vkDestroyOpticalFlowSessionNV(VkDevice device, VkOpticalFlowSessionNV session, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyOpticalFlowSessionNV function;
    if (!function)
        function = (PFN_vkDestroyOpticalFlowSessionNV)PortVulkanProcAddress("vkDestroyOpticalFlowSessionNV");
    function(device, session, pAllocator);
}
VkResult VKAPI_CALL vkBindOpticalFlowSessionImageNV(VkDevice device, VkOpticalFlowSessionNV session, VkOpticalFlowSessionBindingPointNV bindingPoint, VkImageView view, VkImageLayout layout)
{
    static PFN_vkBindOpticalFlowSessionImageNV function;
    if (!function)
        function = (PFN_vkBindOpticalFlowSessionImageNV)PortVulkanProcAddress("vkBindOpticalFlowSessionImageNV");
    return function(device, session, bindingPoint, view, layout);
}
void VKAPI_CALL vkCmdOpticalFlowExecuteNV(VkCommandBuffer commandBuffer, VkOpticalFlowSessionNV session, const VkOpticalFlowExecuteInfoNV* pExecuteInfo)
{
    static PFN_vkCmdOpticalFlowExecuteNV function;
    if (!function)
        function = (PFN_vkCmdOpticalFlowExecuteNV)PortVulkanProcAddress("vkCmdOpticalFlowExecuteNV");
    function(commandBuffer, session, pExecuteInfo);
}
void VKAPI_CALL vkAntiLagUpdateAMD(VkDevice device, const VkAntiLagDataAMD* pData)
{
    static PFN_vkAntiLagUpdateAMD function;
    if (!function)
        function = (PFN_vkAntiLagUpdateAMD)PortVulkanProcAddress("vkAntiLagUpdateAMD");
    function(device, pData);
}
VkResult VKAPI_CALL vkCreateShadersEXT(VkDevice device, uint32_t createInfoCount, const VkShaderCreateInfoEXT* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkShaderEXT* pShaders)
{
    static PFN_vkCreateShadersEXT function;
    if (!function)
        function = (PFN_vkCreateShadersEXT)PortVulkanProcAddress("vkCreateShadersEXT");
    return function(device, createInfoCount, pCreateInfos, pAllocator, pShaders);
}
void VKAPI_CALL vkDestroyShaderEXT(VkDevice device, VkShaderEXT shader, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyShaderEXT function;
    if (!function)
        function = (PFN_vkDestroyShaderEXT)PortVulkanProcAddress("vkDestroyShaderEXT");
    function(device, shader, pAllocator);
}
VkResult VKAPI_CALL vkGetShaderBinaryDataEXT(VkDevice device, VkShaderEXT shader, size_t* pDataSize, void* pData)
{
    static PFN_vkGetShaderBinaryDataEXT function;
    if (!function)
        function = (PFN_vkGetShaderBinaryDataEXT)PortVulkanProcAddress("vkGetShaderBinaryDataEXT");
    return function(device, shader, pDataSize, pData);
}
void VKAPI_CALL vkCmdBindShadersEXT(VkCommandBuffer commandBuffer, uint32_t stageCount, const VkShaderStageFlagBits* pStages, const VkShaderEXT* pShaders)
{
    static PFN_vkCmdBindShadersEXT function;
    if (!function)
        function = (PFN_vkCmdBindShadersEXT)PortVulkanProcAddress("vkCmdBindShadersEXT");
    function(commandBuffer, stageCount, pStages, pShaders);
}
void VKAPI_CALL vkCmdSetDepthClampRangeEXT(VkCommandBuffer commandBuffer, VkDepthClampModeEXT depthClampMode, const VkDepthClampRangeEXT* pDepthClampRange)
{
    static PFN_vkCmdSetDepthClampRangeEXT function;
    if (!function)
        function = (PFN_vkCmdSetDepthClampRangeEXT)PortVulkanProcAddress("vkCmdSetDepthClampRangeEXT");
    function(commandBuffer, depthClampMode, pDepthClampRange);
}
VkResult VKAPI_CALL vkGetFramebufferTilePropertiesQCOM(VkDevice device, VkFramebuffer framebuffer, uint32_t* pPropertiesCount, VkTilePropertiesQCOM* pProperties)
{
    static PFN_vkGetFramebufferTilePropertiesQCOM function;
    if (!function)
        function = (PFN_vkGetFramebufferTilePropertiesQCOM)PortVulkanProcAddress("vkGetFramebufferTilePropertiesQCOM");
    return function(device, framebuffer, pPropertiesCount, pProperties);
}
VkResult VKAPI_CALL vkGetDynamicRenderingTilePropertiesQCOM(VkDevice device, const VkRenderingInfo* pRenderingInfo, VkTilePropertiesQCOM* pProperties)
{
    static PFN_vkGetDynamicRenderingTilePropertiesQCOM function;
    if (!function)
        function = (PFN_vkGetDynamicRenderingTilePropertiesQCOM)PortVulkanProcAddress("vkGetDynamicRenderingTilePropertiesQCOM");
    return function(device, pRenderingInfo, pProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceCooperativeVectorPropertiesNV(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkCooperativeVectorPropertiesNV* pProperties)
{
    static PFN_vkGetPhysicalDeviceCooperativeVectorPropertiesNV function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceCooperativeVectorPropertiesNV)PortVulkanProcAddress("vkGetPhysicalDeviceCooperativeVectorPropertiesNV");
    return function(physicalDevice, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkConvertCooperativeVectorMatrixNV(VkDevice device, const VkConvertCooperativeVectorMatrixInfoNV* pInfo)
{
    static PFN_vkConvertCooperativeVectorMatrixNV function;
    if (!function)
        function = (PFN_vkConvertCooperativeVectorMatrixNV)PortVulkanProcAddress("vkConvertCooperativeVectorMatrixNV");
    return function(device, pInfo);
}
void VKAPI_CALL vkCmdConvertCooperativeVectorMatrixNV(VkCommandBuffer commandBuffer, uint32_t infoCount, const VkConvertCooperativeVectorMatrixInfoNV* pInfos)
{
    static PFN_vkCmdConvertCooperativeVectorMatrixNV function;
    if (!function)
        function = (PFN_vkCmdConvertCooperativeVectorMatrixNV)PortVulkanProcAddress("vkCmdConvertCooperativeVectorMatrixNV");
    function(commandBuffer, infoCount, pInfos);
}
VkResult VKAPI_CALL vkSetLatencySleepModeNV(VkDevice device, VkSwapchainKHR swapchain, const VkLatencySleepModeInfoNV* pSleepModeInfo)
{
    static PFN_vkSetLatencySleepModeNV function;
    if (!function)
        function = (PFN_vkSetLatencySleepModeNV)PortVulkanProcAddress("vkSetLatencySleepModeNV");
    return function(device, swapchain, pSleepModeInfo);
}
VkResult VKAPI_CALL vkLatencySleepNV(VkDevice device, VkSwapchainKHR swapchain, const VkLatencySleepInfoNV* pSleepInfo)
{
    static PFN_vkLatencySleepNV function;
    if (!function)
        function = (PFN_vkLatencySleepNV)PortVulkanProcAddress("vkLatencySleepNV");
    return function(device, swapchain, pSleepInfo);
}
void VKAPI_CALL vkSetLatencyMarkerNV(VkDevice device, VkSwapchainKHR swapchain, const VkSetLatencyMarkerInfoNV* pLatencyMarkerInfo)
{
    static PFN_vkSetLatencyMarkerNV function;
    if (!function)
        function = (PFN_vkSetLatencyMarkerNV)PortVulkanProcAddress("vkSetLatencyMarkerNV");
    function(device, swapchain, pLatencyMarkerInfo);
}
void VKAPI_CALL vkGetLatencyTimingsNV(VkDevice device, VkSwapchainKHR swapchain, VkGetLatencyMarkerInfoNV* pLatencyMarkerInfo)
{
    static PFN_vkGetLatencyTimingsNV function;
    if (!function)
        function = (PFN_vkGetLatencyTimingsNV)PortVulkanProcAddress("vkGetLatencyTimingsNV");
    function(device, swapchain, pLatencyMarkerInfo);
}
void VKAPI_CALL vkQueueNotifyOutOfBandNV(VkQueue queue, const VkOutOfBandQueueTypeInfoNV* pQueueTypeInfo)
{
    static PFN_vkQueueNotifyOutOfBandNV function;
    if (!function)
        function = (PFN_vkQueueNotifyOutOfBandNV)PortVulkanProcAddress("vkQueueNotifyOutOfBandNV");
    function(queue, pQueueTypeInfo);
}
VkResult VKAPI_CALL vkCreateDataGraphPipelinesARM(VkDevice device, VkDeferredOperationKHR deferredOperation, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkDataGraphPipelineCreateInfoARM* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines)
{
    static PFN_vkCreateDataGraphPipelinesARM function;
    if (!function)
        function = (PFN_vkCreateDataGraphPipelinesARM)PortVulkanProcAddress("vkCreateDataGraphPipelinesARM");
    return function(device, deferredOperation, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VkResult VKAPI_CALL vkCreateDataGraphPipelineSessionARM(VkDevice device, const VkDataGraphPipelineSessionCreateInfoARM* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDataGraphPipelineSessionARM* pSession)
{
    static PFN_vkCreateDataGraphPipelineSessionARM function;
    if (!function)
        function = (PFN_vkCreateDataGraphPipelineSessionARM)PortVulkanProcAddress("vkCreateDataGraphPipelineSessionARM");
    return function(device, pCreateInfo, pAllocator, pSession);
}
VkResult VKAPI_CALL vkGetDataGraphPipelineSessionBindPointRequirementsARM(VkDevice device, const VkDataGraphPipelineSessionBindPointRequirementsInfoARM* pInfo, uint32_t* pBindPointRequirementCount, VkDataGraphPipelineSessionBindPointRequirementARM* pBindPointRequirements)
{
    static PFN_vkGetDataGraphPipelineSessionBindPointRequirementsARM function;
    if (!function)
        function = (PFN_vkGetDataGraphPipelineSessionBindPointRequirementsARM)PortVulkanProcAddress("vkGetDataGraphPipelineSessionBindPointRequirementsARM");
    return function(device, pInfo, pBindPointRequirementCount, pBindPointRequirements);
}
void VKAPI_CALL vkGetDataGraphPipelineSessionMemoryRequirementsARM(VkDevice device, const VkDataGraphPipelineSessionMemoryRequirementsInfoARM* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetDataGraphPipelineSessionMemoryRequirementsARM function;
    if (!function)
        function = (PFN_vkGetDataGraphPipelineSessionMemoryRequirementsARM)PortVulkanProcAddress("vkGetDataGraphPipelineSessionMemoryRequirementsARM");
    function(device, pInfo, pMemoryRequirements);
}
VkResult VKAPI_CALL vkBindDataGraphPipelineSessionMemoryARM(VkDevice device, uint32_t bindInfoCount, const VkBindDataGraphPipelineSessionMemoryInfoARM* pBindInfos)
{
    static PFN_vkBindDataGraphPipelineSessionMemoryARM function;
    if (!function)
        function = (PFN_vkBindDataGraphPipelineSessionMemoryARM)PortVulkanProcAddress("vkBindDataGraphPipelineSessionMemoryARM");
    return function(device, bindInfoCount, pBindInfos);
}
void VKAPI_CALL vkDestroyDataGraphPipelineSessionARM(VkDevice device, VkDataGraphPipelineSessionARM session, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyDataGraphPipelineSessionARM function;
    if (!function)
        function = (PFN_vkDestroyDataGraphPipelineSessionARM)PortVulkanProcAddress("vkDestroyDataGraphPipelineSessionARM");
    function(device, session, pAllocator);
}
void VKAPI_CALL vkCmdDispatchDataGraphARM(VkCommandBuffer commandBuffer, VkDataGraphPipelineSessionARM session, const VkDataGraphPipelineDispatchInfoARM* pInfo)
{
    static PFN_vkCmdDispatchDataGraphARM function;
    if (!function)
        function = (PFN_vkCmdDispatchDataGraphARM)PortVulkanProcAddress("vkCmdDispatchDataGraphARM");
    function(commandBuffer, session, pInfo);
}
VkResult VKAPI_CALL vkGetDataGraphPipelineAvailablePropertiesARM(VkDevice device, const VkDataGraphPipelineInfoARM* pPipelineInfo, uint32_t* pPropertiesCount, VkDataGraphPipelinePropertyARM* pProperties)
{
    static PFN_vkGetDataGraphPipelineAvailablePropertiesARM function;
    if (!function)
        function = (PFN_vkGetDataGraphPipelineAvailablePropertiesARM)PortVulkanProcAddress("vkGetDataGraphPipelineAvailablePropertiesARM");
    return function(device, pPipelineInfo, pPropertiesCount, pProperties);
}
VkResult VKAPI_CALL vkGetDataGraphPipelinePropertiesARM(VkDevice device, const VkDataGraphPipelineInfoARM* pPipelineInfo, uint32_t propertiesCount, VkDataGraphPipelinePropertyQueryResultARM* pProperties)
{
    static PFN_vkGetDataGraphPipelinePropertiesARM function;
    if (!function)
        function = (PFN_vkGetDataGraphPipelinePropertiesARM)PortVulkanProcAddress("vkGetDataGraphPipelinePropertiesARM");
    return function(device, pPipelineInfo, propertiesCount, pProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, uint32_t* pQueueFamilyDataGraphPropertyCount, VkQueueFamilyDataGraphPropertiesARM* pQueueFamilyDataGraphProperties)
{
    static PFN_vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM)PortVulkanProcAddress("vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM");
    return function(physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphPropertyCount, pQueueFamilyDataGraphProperties);
}
void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM* pQueueFamilyDataGraphProcessingEngineInfo, VkQueueFamilyDataGraphProcessingEnginePropertiesARM* pQueueFamilyDataGraphProcessingEngineProperties)
{
    static PFN_vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM)PortVulkanProcAddress("vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM");
    function(physicalDevice, pQueueFamilyDataGraphProcessingEngineInfo, pQueueFamilyDataGraphProcessingEngineProperties);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, const VkQueueFamilyDataGraphPropertiesARM* pQueueFamilyDataGraphProperties, VkBaseOutStructure* pProperties)
{
    static PFN_vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM)PortVulkanProcAddress("vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM");
    return function(physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphProperties, pProperties);
}
void VKAPI_CALL vkCmdSetAttachmentFeedbackLoopEnableEXT(VkCommandBuffer commandBuffer, VkImageAspectFlags aspectMask)
{
    static PFN_vkCmdSetAttachmentFeedbackLoopEnableEXT function;
    if (!function)
        function = (PFN_vkCmdSetAttachmentFeedbackLoopEnableEXT)PortVulkanProcAddress("vkCmdSetAttachmentFeedbackLoopEnableEXT");
    function(commandBuffer, aspectMask);
}
void VKAPI_CALL vkCmdBindTileMemoryQCOM(VkCommandBuffer commandBuffer, const VkTileMemoryBindInfoQCOM* pTileMemoryBindInfo)
{
    static PFN_vkCmdBindTileMemoryQCOM function;
    if (!function)
        function = (PFN_vkCmdBindTileMemoryQCOM)PortVulkanProcAddress("vkCmdBindTileMemoryQCOM");
    function(commandBuffer, pTileMemoryBindInfo);
}
void VKAPI_CALL vkCmdDecompressMemoryEXT(VkCommandBuffer commandBuffer, const VkDecompressMemoryInfoEXT* pDecompressMemoryInfoEXT)
{
    static PFN_vkCmdDecompressMemoryEXT function;
    if (!function)
        function = (PFN_vkCmdDecompressMemoryEXT)PortVulkanProcAddress("vkCmdDecompressMemoryEXT");
    function(commandBuffer, pDecompressMemoryInfoEXT);
}
void VKAPI_CALL vkCmdDecompressMemoryIndirectCountEXT(VkCommandBuffer commandBuffer, VkMemoryDecompressionMethodFlagsEXT decompressionMethod, VkDeviceAddress indirectCommandsAddress, VkDeviceAddress indirectCommandsCountAddress, uint32_t maxDecompressionCount, uint32_t stride)
{
    static PFN_vkCmdDecompressMemoryIndirectCountEXT function;
    if (!function)
        function = (PFN_vkCmdDecompressMemoryIndirectCountEXT)PortVulkanProcAddress("vkCmdDecompressMemoryIndirectCountEXT");
    function(commandBuffer, decompressionMethod, indirectCommandsAddress, indirectCommandsCountAddress, maxDecompressionCount, stride);
}
VkResult VKAPI_CALL vkCreateExternalComputeQueueNV(VkDevice device, const VkExternalComputeQueueCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkExternalComputeQueueNV* pExternalQueue)
{
    static PFN_vkCreateExternalComputeQueueNV function;
    if (!function)
        function = (PFN_vkCreateExternalComputeQueueNV)PortVulkanProcAddress("vkCreateExternalComputeQueueNV");
    return function(device, pCreateInfo, pAllocator, pExternalQueue);
}
void VKAPI_CALL vkDestroyExternalComputeQueueNV(VkDevice device, VkExternalComputeQueueNV externalQueue, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyExternalComputeQueueNV function;
    if (!function)
        function = (PFN_vkDestroyExternalComputeQueueNV)PortVulkanProcAddress("vkDestroyExternalComputeQueueNV");
    function(device, externalQueue, pAllocator);
}
void VKAPI_CALL vkGetExternalComputeQueueDataNV(VkExternalComputeQueueNV externalQueue, VkExternalComputeQueueDataParamsNV* params, void* pData)
{
    static PFN_vkGetExternalComputeQueueDataNV function;
    if (!function)
        function = (PFN_vkGetExternalComputeQueueDataNV)PortVulkanProcAddress("vkGetExternalComputeQueueDataNV");
    function(externalQueue, params, pData);
}
void VKAPI_CALL vkGetClusterAccelerationStructureBuildSizesNV(VkDevice device, const VkClusterAccelerationStructureInputInfoNV* pInfo, VkAccelerationStructureBuildSizesInfoKHR* pSizeInfo)
{
    static PFN_vkGetClusterAccelerationStructureBuildSizesNV function;
    if (!function)
        function = (PFN_vkGetClusterAccelerationStructureBuildSizesNV)PortVulkanProcAddress("vkGetClusterAccelerationStructureBuildSizesNV");
    function(device, pInfo, pSizeInfo);
}
void VKAPI_CALL vkCmdBuildClusterAccelerationStructureIndirectNV(VkCommandBuffer commandBuffer, const VkClusterAccelerationStructureCommandsInfoNV* pCommandInfos)
{
    static PFN_vkCmdBuildClusterAccelerationStructureIndirectNV function;
    if (!function)
        function = (PFN_vkCmdBuildClusterAccelerationStructureIndirectNV)PortVulkanProcAddress("vkCmdBuildClusterAccelerationStructureIndirectNV");
    function(commandBuffer, pCommandInfos);
}
void VKAPI_CALL vkGetPartitionedAccelerationStructuresBuildSizesNV(VkDevice device, const VkPartitionedAccelerationStructureInstancesInputNV* pInfo, VkAccelerationStructureBuildSizesInfoKHR* pSizeInfo)
{
    static PFN_vkGetPartitionedAccelerationStructuresBuildSizesNV function;
    if (!function)
        function = (PFN_vkGetPartitionedAccelerationStructuresBuildSizesNV)PortVulkanProcAddress("vkGetPartitionedAccelerationStructuresBuildSizesNV");
    function(device, pInfo, pSizeInfo);
}
void VKAPI_CALL vkCmdBuildPartitionedAccelerationStructuresNV(VkCommandBuffer commandBuffer, const VkBuildPartitionedAccelerationStructureInfoNV* pBuildInfo)
{
    static PFN_vkCmdBuildPartitionedAccelerationStructuresNV function;
    if (!function)
        function = (PFN_vkCmdBuildPartitionedAccelerationStructuresNV)PortVulkanProcAddress("vkCmdBuildPartitionedAccelerationStructuresNV");
    function(commandBuffer, pBuildInfo);
}
void VKAPI_CALL vkGetGeneratedCommandsMemoryRequirementsEXT(VkDevice device, const VkGeneratedCommandsMemoryRequirementsInfoEXT* pInfo, VkMemoryRequirements2* pMemoryRequirements)
{
    static PFN_vkGetGeneratedCommandsMemoryRequirementsEXT function;
    if (!function)
        function = (PFN_vkGetGeneratedCommandsMemoryRequirementsEXT)PortVulkanProcAddress("vkGetGeneratedCommandsMemoryRequirementsEXT");
    function(device, pInfo, pMemoryRequirements);
}
void VKAPI_CALL vkCmdPreprocessGeneratedCommandsEXT(VkCommandBuffer commandBuffer, const VkGeneratedCommandsInfoEXT* pGeneratedCommandsInfo, VkCommandBuffer stateCommandBuffer)
{
    static PFN_vkCmdPreprocessGeneratedCommandsEXT function;
    if (!function)
        function = (PFN_vkCmdPreprocessGeneratedCommandsEXT)PortVulkanProcAddress("vkCmdPreprocessGeneratedCommandsEXT");
    function(commandBuffer, pGeneratedCommandsInfo, stateCommandBuffer);
}
void VKAPI_CALL vkCmdExecuteGeneratedCommandsEXT(VkCommandBuffer commandBuffer, VkBool32 isPreprocessed, const VkGeneratedCommandsInfoEXT* pGeneratedCommandsInfo)
{
    static PFN_vkCmdExecuteGeneratedCommandsEXT function;
    if (!function)
        function = (PFN_vkCmdExecuteGeneratedCommandsEXT)PortVulkanProcAddress("vkCmdExecuteGeneratedCommandsEXT");
    function(commandBuffer, isPreprocessed, pGeneratedCommandsInfo);
}
VkResult VKAPI_CALL vkCreateIndirectCommandsLayoutEXT(VkDevice device, const VkIndirectCommandsLayoutCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkIndirectCommandsLayoutEXT* pIndirectCommandsLayout)
{
    static PFN_vkCreateIndirectCommandsLayoutEXT function;
    if (!function)
        function = (PFN_vkCreateIndirectCommandsLayoutEXT)PortVulkanProcAddress("vkCreateIndirectCommandsLayoutEXT");
    return function(device, pCreateInfo, pAllocator, pIndirectCommandsLayout);
}
void VKAPI_CALL vkDestroyIndirectCommandsLayoutEXT(VkDevice device, VkIndirectCommandsLayoutEXT indirectCommandsLayout, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyIndirectCommandsLayoutEXT function;
    if (!function)
        function = (PFN_vkDestroyIndirectCommandsLayoutEXT)PortVulkanProcAddress("vkDestroyIndirectCommandsLayoutEXT");
    function(device, indirectCommandsLayout, pAllocator);
}
VkResult VKAPI_CALL vkCreateIndirectExecutionSetEXT(VkDevice device, const VkIndirectExecutionSetCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkIndirectExecutionSetEXT* pIndirectExecutionSet)
{
    static PFN_vkCreateIndirectExecutionSetEXT function;
    if (!function)
        function = (PFN_vkCreateIndirectExecutionSetEXT)PortVulkanProcAddress("vkCreateIndirectExecutionSetEXT");
    return function(device, pCreateInfo, pAllocator, pIndirectExecutionSet);
}
void VKAPI_CALL vkDestroyIndirectExecutionSetEXT(VkDevice device, VkIndirectExecutionSetEXT indirectExecutionSet, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyIndirectExecutionSetEXT function;
    if (!function)
        function = (PFN_vkDestroyIndirectExecutionSetEXT)PortVulkanProcAddress("vkDestroyIndirectExecutionSetEXT");
    function(device, indirectExecutionSet, pAllocator);
}
void VKAPI_CALL vkUpdateIndirectExecutionSetPipelineEXT(VkDevice device, VkIndirectExecutionSetEXT indirectExecutionSet, uint32_t executionSetWriteCount, const VkWriteIndirectExecutionSetPipelineEXT* pExecutionSetWrites)
{
    static PFN_vkUpdateIndirectExecutionSetPipelineEXT function;
    if (!function)
        function = (PFN_vkUpdateIndirectExecutionSetPipelineEXT)PortVulkanProcAddress("vkUpdateIndirectExecutionSetPipelineEXT");
    function(device, indirectExecutionSet, executionSetWriteCount, pExecutionSetWrites);
}
void VKAPI_CALL vkUpdateIndirectExecutionSetShaderEXT(VkDevice device, VkIndirectExecutionSetEXT indirectExecutionSet, uint32_t executionSetWriteCount, const VkWriteIndirectExecutionSetShaderEXT* pExecutionSetWrites)
{
    static PFN_vkUpdateIndirectExecutionSetShaderEXT function;
    if (!function)
        function = (PFN_vkUpdateIndirectExecutionSetShaderEXT)PortVulkanProcAddress("vkUpdateIndirectExecutionSetShaderEXT");
    function(device, indirectExecutionSet, executionSetWriteCount, pExecutionSetWrites);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkCooperativeMatrixFlexibleDimensionsPropertiesNV* pProperties)
{
    static PFN_vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV)PortVulkanProcAddress("vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV");
    return function(physicalDevice, pPropertyCount, pProperties);
}
VkResult VKAPI_CALL vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, uint32_t* pCounterCount, VkPerformanceCounterARM* pCounters, VkPerformanceCounterDescriptionARM* pCounterDescriptions)
{
    static PFN_vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM function;
    if (!function)
        function = (PFN_vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM)PortVulkanProcAddress("vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM");
    return function(physicalDevice, queueFamilyIndex, pCounterCount, pCounters, pCounterDescriptions);
}
VkResult VKAPI_CALL vkEnumeratePhysicalDeviceShaderInstrumentationMetricsARM(VkPhysicalDevice physicalDevice, uint32_t* pDescriptionCount, VkShaderInstrumentationMetricDescriptionARM* pDescriptions)
{
    static PFN_vkEnumeratePhysicalDeviceShaderInstrumentationMetricsARM function;
    if (!function)
        function = (PFN_vkEnumeratePhysicalDeviceShaderInstrumentationMetricsARM)PortVulkanProcAddress("vkEnumeratePhysicalDeviceShaderInstrumentationMetricsARM");
    return function(physicalDevice, pDescriptionCount, pDescriptions);
}
VkResult VKAPI_CALL vkCreateShaderInstrumentationARM(VkDevice device, const VkShaderInstrumentationCreateInfoARM* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderInstrumentationARM* pInstrumentation)
{
    static PFN_vkCreateShaderInstrumentationARM function;
    if (!function)
        function = (PFN_vkCreateShaderInstrumentationARM)PortVulkanProcAddress("vkCreateShaderInstrumentationARM");
    return function(device, pCreateInfo, pAllocator, pInstrumentation);
}
void VKAPI_CALL vkDestroyShaderInstrumentationARM(VkDevice device, VkShaderInstrumentationARM instrumentation, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyShaderInstrumentationARM function;
    if (!function)
        function = (PFN_vkDestroyShaderInstrumentationARM)PortVulkanProcAddress("vkDestroyShaderInstrumentationARM");
    function(device, instrumentation, pAllocator);
}
void VKAPI_CALL vkCmdBeginShaderInstrumentationARM(VkCommandBuffer commandBuffer, VkShaderInstrumentationARM instrumentation)
{
    static PFN_vkCmdBeginShaderInstrumentationARM function;
    if (!function)
        function = (PFN_vkCmdBeginShaderInstrumentationARM)PortVulkanProcAddress("vkCmdBeginShaderInstrumentationARM");
    function(commandBuffer, instrumentation);
}
void VKAPI_CALL vkCmdEndShaderInstrumentationARM(VkCommandBuffer commandBuffer)
{
    static PFN_vkCmdEndShaderInstrumentationARM function;
    if (!function)
        function = (PFN_vkCmdEndShaderInstrumentationARM)PortVulkanProcAddress("vkCmdEndShaderInstrumentationARM");
    function(commandBuffer);
}
VkResult VKAPI_CALL vkGetShaderInstrumentationValuesARM(VkDevice device, VkShaderInstrumentationARM instrumentation, uint32_t* pMetricBlockCount, void* pMetricValues, VkShaderInstrumentationValuesFlagsARM flags)
{
    static PFN_vkGetShaderInstrumentationValuesARM function;
    if (!function)
        function = (PFN_vkGetShaderInstrumentationValuesARM)PortVulkanProcAddress("vkGetShaderInstrumentationValuesARM");
    return function(device, instrumentation, pMetricBlockCount, pMetricValues, flags);
}
void VKAPI_CALL vkClearShaderInstrumentationMetricsARM(VkDevice device, VkShaderInstrumentationARM instrumentation)
{
    static PFN_vkClearShaderInstrumentationMetricsARM function;
    if (!function)
        function = (PFN_vkClearShaderInstrumentationMetricsARM)PortVulkanProcAddress("vkClearShaderInstrumentationMetricsARM");
    function(device, instrumentation);
}
void VKAPI_CALL vkCmdEndRendering2EXT(VkCommandBuffer commandBuffer, const VkRenderingEndInfoKHR* pRenderingEndInfo)
{
    static PFN_vkCmdEndRendering2EXT function;
    if (!function)
        function = (PFN_vkCmdEndRendering2EXT)PortVulkanProcAddress("vkCmdEndRendering2EXT");
    function(commandBuffer, pRenderingEndInfo);
}
void VKAPI_CALL vkCmdBeginCustomResolveEXT(VkCommandBuffer commandBuffer, const VkBeginCustomResolveInfoEXT* pBeginCustomResolveInfo)
{
    static PFN_vkCmdBeginCustomResolveEXT function;
    if (!function)
        function = (PFN_vkCmdBeginCustomResolveEXT)PortVulkanProcAddress("vkCmdBeginCustomResolveEXT");
    function(commandBuffer, pBeginCustomResolveInfo);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, const VkQueueFamilyDataGraphPropertiesARM* pQueueFamilyDataGraphProperties, const VkDataGraphOpticalFlowImageFormatInfoARM* pOpticalFlowImageFormatInfo, uint32_t* pFormatCount, VkDataGraphOpticalFlowImageFormatPropertiesARM* pImageFormatProperties)
{
    static PFN_vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM)PortVulkanProcAddress("vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM");
    return function(physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphProperties, pOpticalFlowImageFormatInfo, pFormatCount, pImageFormatProperties);
}
void VKAPI_CALL vkCmdSetComputeOccupancyPriorityNV(VkCommandBuffer commandBuffer, const VkComputeOccupancyPriorityParametersNV* pParameters)
{
    static PFN_vkCmdSetComputeOccupancyPriorityNV function;
    if (!function)
        function = (PFN_vkCmdSetComputeOccupancyPriorityNV)PortVulkanProcAddress("vkCmdSetComputeOccupancyPriorityNV");
    function(commandBuffer, pParameters);
}
void VKAPI_CALL vkCmdSetPrimitiveRestartIndexEXT(VkCommandBuffer commandBuffer, uint32_t primitiveRestartIndex)
{
    static PFN_vkCmdSetPrimitiveRestartIndexEXT function;
    if (!function)
        function = (PFN_vkCmdSetPrimitiveRestartIndexEXT)PortVulkanProcAddress("vkCmdSetPrimitiveRestartIndexEXT");
    function(commandBuffer, primitiveRestartIndex);
}
VkResult VKAPI_CALL vkCreateAccelerationStructureKHR(VkDevice device, const VkAccelerationStructureCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkAccelerationStructureKHR* pAccelerationStructure)
{
    static PFN_vkCreateAccelerationStructureKHR function;
    if (!function)
        function = (PFN_vkCreateAccelerationStructureKHR)PortVulkanProcAddress("vkCreateAccelerationStructureKHR");
    return function(device, pCreateInfo, pAllocator, pAccelerationStructure);
}
void VKAPI_CALL vkDestroyAccelerationStructureKHR(VkDevice device, VkAccelerationStructureKHR accelerationStructure, const VkAllocationCallbacks* pAllocator)
{
    static PFN_vkDestroyAccelerationStructureKHR function;
    if (!function)
        function = (PFN_vkDestroyAccelerationStructureKHR)PortVulkanProcAddress("vkDestroyAccelerationStructureKHR");
    function(device, accelerationStructure, pAllocator);
}
void VKAPI_CALL vkCmdBuildAccelerationStructuresKHR(VkCommandBuffer commandBuffer, uint32_t infoCount, const VkAccelerationStructureBuildGeometryInfoKHR* pInfos, const VkAccelerationStructureBuildRangeInfoKHR* const* ppBuildRangeInfos)
{
    static PFN_vkCmdBuildAccelerationStructuresKHR function;
    if (!function)
        function = (PFN_vkCmdBuildAccelerationStructuresKHR)PortVulkanProcAddress("vkCmdBuildAccelerationStructuresKHR");
    function(commandBuffer, infoCount, pInfos, ppBuildRangeInfos);
}
void VKAPI_CALL vkCmdBuildAccelerationStructuresIndirectKHR(VkCommandBuffer commandBuffer, uint32_t infoCount, const VkAccelerationStructureBuildGeometryInfoKHR* pInfos, const VkDeviceAddress* pIndirectDeviceAddresses, const uint32_t* pIndirectStrides, const uint32_t* const* ppMaxPrimitiveCounts)
{
    static PFN_vkCmdBuildAccelerationStructuresIndirectKHR function;
    if (!function)
        function = (PFN_vkCmdBuildAccelerationStructuresIndirectKHR)PortVulkanProcAddress("vkCmdBuildAccelerationStructuresIndirectKHR");
    function(commandBuffer, infoCount, pInfos, pIndirectDeviceAddresses, pIndirectStrides, ppMaxPrimitiveCounts);
}
VkResult VKAPI_CALL vkBuildAccelerationStructuresKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, uint32_t infoCount, const VkAccelerationStructureBuildGeometryInfoKHR* pInfos, const VkAccelerationStructureBuildRangeInfoKHR* const* ppBuildRangeInfos)
{
    static PFN_vkBuildAccelerationStructuresKHR function;
    if (!function)
        function = (PFN_vkBuildAccelerationStructuresKHR)PortVulkanProcAddress("vkBuildAccelerationStructuresKHR");
    return function(device, deferredOperation, infoCount, pInfos, ppBuildRangeInfos);
}
VkResult VKAPI_CALL vkCopyAccelerationStructureKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyAccelerationStructureInfoKHR* pInfo)
{
    static PFN_vkCopyAccelerationStructureKHR function;
    if (!function)
        function = (PFN_vkCopyAccelerationStructureKHR)PortVulkanProcAddress("vkCopyAccelerationStructureKHR");
    return function(device, deferredOperation, pInfo);
}
VkResult VKAPI_CALL vkCopyAccelerationStructureToMemoryKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyAccelerationStructureToMemoryInfoKHR* pInfo)
{
    static PFN_vkCopyAccelerationStructureToMemoryKHR function;
    if (!function)
        function = (PFN_vkCopyAccelerationStructureToMemoryKHR)PortVulkanProcAddress("vkCopyAccelerationStructureToMemoryKHR");
    return function(device, deferredOperation, pInfo);
}
VkResult VKAPI_CALL vkCopyMemoryToAccelerationStructureKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyMemoryToAccelerationStructureInfoKHR* pInfo)
{
    static PFN_vkCopyMemoryToAccelerationStructureKHR function;
    if (!function)
        function = (PFN_vkCopyMemoryToAccelerationStructureKHR)PortVulkanProcAddress("vkCopyMemoryToAccelerationStructureKHR");
    return function(device, deferredOperation, pInfo);
}
VkResult VKAPI_CALL vkWriteAccelerationStructuresPropertiesKHR(VkDevice device, uint32_t accelerationStructureCount, const VkAccelerationStructureKHR* pAccelerationStructures, VkQueryType queryType, size_t dataSize, void* pData, size_t stride)
{
    static PFN_vkWriteAccelerationStructuresPropertiesKHR function;
    if (!function)
        function = (PFN_vkWriteAccelerationStructuresPropertiesKHR)PortVulkanProcAddress("vkWriteAccelerationStructuresPropertiesKHR");
    return function(device, accelerationStructureCount, pAccelerationStructures, queryType, dataSize, pData, stride);
}
void VKAPI_CALL vkCmdCopyAccelerationStructureKHR(VkCommandBuffer commandBuffer, const VkCopyAccelerationStructureInfoKHR* pInfo)
{
    static PFN_vkCmdCopyAccelerationStructureKHR function;
    if (!function)
        function = (PFN_vkCmdCopyAccelerationStructureKHR)PortVulkanProcAddress("vkCmdCopyAccelerationStructureKHR");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdCopyAccelerationStructureToMemoryKHR(VkCommandBuffer commandBuffer, const VkCopyAccelerationStructureToMemoryInfoKHR* pInfo)
{
    static PFN_vkCmdCopyAccelerationStructureToMemoryKHR function;
    if (!function)
        function = (PFN_vkCmdCopyAccelerationStructureToMemoryKHR)PortVulkanProcAddress("vkCmdCopyAccelerationStructureToMemoryKHR");
    function(commandBuffer, pInfo);
}
void VKAPI_CALL vkCmdCopyMemoryToAccelerationStructureKHR(VkCommandBuffer commandBuffer, const VkCopyMemoryToAccelerationStructureInfoKHR* pInfo)
{
    static PFN_vkCmdCopyMemoryToAccelerationStructureKHR function;
    if (!function)
        function = (PFN_vkCmdCopyMemoryToAccelerationStructureKHR)PortVulkanProcAddress("vkCmdCopyMemoryToAccelerationStructureKHR");
    function(commandBuffer, pInfo);
}
VkDeviceAddress VKAPI_CALL vkGetAccelerationStructureDeviceAddressKHR(VkDevice device, const VkAccelerationStructureDeviceAddressInfoKHR* pInfo)
{
    static PFN_vkGetAccelerationStructureDeviceAddressKHR function;
    if (!function)
        function = (PFN_vkGetAccelerationStructureDeviceAddressKHR)PortVulkanProcAddress("vkGetAccelerationStructureDeviceAddressKHR");
    return function(device, pInfo);
}
void VKAPI_CALL vkCmdWriteAccelerationStructuresPropertiesKHR(VkCommandBuffer commandBuffer, uint32_t accelerationStructureCount, const VkAccelerationStructureKHR* pAccelerationStructures, VkQueryType queryType, VkQueryPool queryPool, uint32_t firstQuery)
{
    static PFN_vkCmdWriteAccelerationStructuresPropertiesKHR function;
    if (!function)
        function = (PFN_vkCmdWriteAccelerationStructuresPropertiesKHR)PortVulkanProcAddress("vkCmdWriteAccelerationStructuresPropertiesKHR");
    function(commandBuffer, accelerationStructureCount, pAccelerationStructures, queryType, queryPool, firstQuery);
}
void VKAPI_CALL vkGetDeviceAccelerationStructureCompatibilityKHR(VkDevice device, const VkAccelerationStructureVersionInfoKHR* pVersionInfo, VkAccelerationStructureCompatibilityKHR* pCompatibility)
{
    static PFN_vkGetDeviceAccelerationStructureCompatibilityKHR function;
    if (!function)
        function = (PFN_vkGetDeviceAccelerationStructureCompatibilityKHR)PortVulkanProcAddress("vkGetDeviceAccelerationStructureCompatibilityKHR");
    function(device, pVersionInfo, pCompatibility);
}
void VKAPI_CALL vkGetAccelerationStructureBuildSizesKHR(VkDevice device, VkAccelerationStructureBuildTypeKHR buildType, const VkAccelerationStructureBuildGeometryInfoKHR* pBuildInfo, const uint32_t* pMaxPrimitiveCounts, VkAccelerationStructureBuildSizesInfoKHR* pSizeInfo)
{
    static PFN_vkGetAccelerationStructureBuildSizesKHR function;
    if (!function)
        function = (PFN_vkGetAccelerationStructureBuildSizesKHR)PortVulkanProcAddress("vkGetAccelerationStructureBuildSizesKHR");
    function(device, buildType, pBuildInfo, pMaxPrimitiveCounts, pSizeInfo);
}
void VKAPI_CALL vkCmdTraceRaysKHR(VkCommandBuffer commandBuffer, const VkStridedDeviceAddressRegionKHR* pRaygenShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pMissShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pHitShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pCallableShaderBindingTable, uint32_t width, uint32_t height, uint32_t depth)
{
    static PFN_vkCmdTraceRaysKHR function;
    if (!function)
        function = (PFN_vkCmdTraceRaysKHR)PortVulkanProcAddress("vkCmdTraceRaysKHR");
    function(commandBuffer, pRaygenShaderBindingTable, pMissShaderBindingTable, pHitShaderBindingTable, pCallableShaderBindingTable, width, height, depth);
}
VkResult VKAPI_CALL vkCreateRayTracingPipelinesKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkRayTracingPipelineCreateInfoKHR* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines)
{
    static PFN_vkCreateRayTracingPipelinesKHR function;
    if (!function)
        function = (PFN_vkCreateRayTracingPipelinesKHR)PortVulkanProcAddress("vkCreateRayTracingPipelinesKHR");
    return function(device, deferredOperation, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VkResult VKAPI_CALL vkGetRayTracingCaptureReplayShaderGroupHandlesKHR(VkDevice device, VkPipeline pipeline, uint32_t firstGroup, uint32_t groupCount, size_t dataSize, void* pData)
{
    static PFN_vkGetRayTracingCaptureReplayShaderGroupHandlesKHR function;
    if (!function)
        function = (PFN_vkGetRayTracingCaptureReplayShaderGroupHandlesKHR)PortVulkanProcAddress("vkGetRayTracingCaptureReplayShaderGroupHandlesKHR");
    return function(device, pipeline, firstGroup, groupCount, dataSize, pData);
}
void VKAPI_CALL vkCmdTraceRaysIndirectKHR(VkCommandBuffer commandBuffer, const VkStridedDeviceAddressRegionKHR* pRaygenShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pMissShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pHitShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pCallableShaderBindingTable, VkDeviceAddress indirectDeviceAddress)
{
    static PFN_vkCmdTraceRaysIndirectKHR function;
    if (!function)
        function = (PFN_vkCmdTraceRaysIndirectKHR)PortVulkanProcAddress("vkCmdTraceRaysIndirectKHR");
    function(commandBuffer, pRaygenShaderBindingTable, pMissShaderBindingTable, pHitShaderBindingTable, pCallableShaderBindingTable, indirectDeviceAddress);
}
VkDeviceSize VKAPI_CALL vkGetRayTracingShaderGroupStackSizeKHR(VkDevice device, VkPipeline pipeline, uint32_t group, VkShaderGroupShaderKHR groupShader)
{
    static PFN_vkGetRayTracingShaderGroupStackSizeKHR function;
    if (!function)
        function = (PFN_vkGetRayTracingShaderGroupStackSizeKHR)PortVulkanProcAddress("vkGetRayTracingShaderGroupStackSizeKHR");
    return function(device, pipeline, group, groupShader);
}
void VKAPI_CALL vkCmdSetRayTracingPipelineStackSizeKHR(VkCommandBuffer commandBuffer, uint32_t pipelineStackSize)
{
    static PFN_vkCmdSetRayTracingPipelineStackSizeKHR function;
    if (!function)
        function = (PFN_vkCmdSetRayTracingPipelineStackSizeKHR)PortVulkanProcAddress("vkCmdSetRayTracingPipelineStackSizeKHR");
    function(commandBuffer, pipelineStackSize);
}
void VKAPI_CALL vkCmdDrawMeshTasksEXT(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ)
{
    static PFN_vkCmdDrawMeshTasksEXT function;
    if (!function)
        function = (PFN_vkCmdDrawMeshTasksEXT)PortVulkanProcAddress("vkCmdDrawMeshTasksEXT");
    function(commandBuffer, groupCountX, groupCountY, groupCountZ);
}
void VKAPI_CALL vkCmdDrawMeshTasksIndirectEXT(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride)
{
    static PFN_vkCmdDrawMeshTasksIndirectEXT function;
    if (!function)
        function = (PFN_vkCmdDrawMeshTasksIndirectEXT)PortVulkanProcAddress("vkCmdDrawMeshTasksIndirectEXT");
    function(commandBuffer, buffer, offset, drawCount, stride);
}
void VKAPI_CALL vkCmdDrawMeshTasksIndirectCountEXT(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride)
{
    static PFN_vkCmdDrawMeshTasksIndirectCountEXT function;
    if (!function)
        function = (PFN_vkCmdDrawMeshTasksIndirectCountEXT)PortVulkanProcAddress("vkCmdDrawMeshTasksIndirectCountEXT");
    function(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VkResult VKAPI_CALL vkCreateWin32SurfaceKHR(VkInstance instance, const VkWin32SurfaceCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface)
{
    static PFN_vkCreateWin32SurfaceKHR function;
    if (!function)
        function = (PFN_vkCreateWin32SurfaceKHR)PortVulkanProcAddress("vkCreateWin32SurfaceKHR");
    return function(instance, pCreateInfo, pAllocator, pSurface);
}
VkBool32 VKAPI_CALL vkGetPhysicalDeviceWin32PresentationSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex)
{
    static PFN_vkGetPhysicalDeviceWin32PresentationSupportKHR function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceWin32PresentationSupportKHR)PortVulkanProcAddress("vkGetPhysicalDeviceWin32PresentationSupportKHR");
    return function(physicalDevice, queueFamilyIndex);
}
VkResult VKAPI_CALL vkGetMemoryWin32HandleKHR(VkDevice device, const VkMemoryGetWin32HandleInfoKHR* pGetWin32HandleInfo, HANDLE* pHandle)
{
    static PFN_vkGetMemoryWin32HandleKHR function;
    if (!function)
        function = (PFN_vkGetMemoryWin32HandleKHR)PortVulkanProcAddress("vkGetMemoryWin32HandleKHR");
    return function(device, pGetWin32HandleInfo, pHandle);
}
VkResult VKAPI_CALL vkGetMemoryWin32HandlePropertiesKHR(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, HANDLE handle, VkMemoryWin32HandlePropertiesKHR* pMemoryWin32HandleProperties)
{
    static PFN_vkGetMemoryWin32HandlePropertiesKHR function;
    if (!function)
        function = (PFN_vkGetMemoryWin32HandlePropertiesKHR)PortVulkanProcAddress("vkGetMemoryWin32HandlePropertiesKHR");
    return function(device, handleType, handle, pMemoryWin32HandleProperties);
}
VkResult VKAPI_CALL vkImportSemaphoreWin32HandleKHR(VkDevice device, const VkImportSemaphoreWin32HandleInfoKHR* pImportSemaphoreWin32HandleInfo)
{
    static PFN_vkImportSemaphoreWin32HandleKHR function;
    if (!function)
        function = (PFN_vkImportSemaphoreWin32HandleKHR)PortVulkanProcAddress("vkImportSemaphoreWin32HandleKHR");
    return function(device, pImportSemaphoreWin32HandleInfo);
}
VkResult VKAPI_CALL vkGetSemaphoreWin32HandleKHR(VkDevice device, const VkSemaphoreGetWin32HandleInfoKHR* pGetWin32HandleInfo, HANDLE* pHandle)
{
    static PFN_vkGetSemaphoreWin32HandleKHR function;
    if (!function)
        function = (PFN_vkGetSemaphoreWin32HandleKHR)PortVulkanProcAddress("vkGetSemaphoreWin32HandleKHR");
    return function(device, pGetWin32HandleInfo, pHandle);
}
VkResult VKAPI_CALL vkImportFenceWin32HandleKHR(VkDevice device, const VkImportFenceWin32HandleInfoKHR* pImportFenceWin32HandleInfo)
{
    static PFN_vkImportFenceWin32HandleKHR function;
    if (!function)
        function = (PFN_vkImportFenceWin32HandleKHR)PortVulkanProcAddress("vkImportFenceWin32HandleKHR");
    return function(device, pImportFenceWin32HandleInfo);
}
VkResult VKAPI_CALL vkGetFenceWin32HandleKHR(VkDevice device, const VkFenceGetWin32HandleInfoKHR* pGetWin32HandleInfo, HANDLE* pHandle)
{
    static PFN_vkGetFenceWin32HandleKHR function;
    if (!function)
        function = (PFN_vkGetFenceWin32HandleKHR)PortVulkanProcAddress("vkGetFenceWin32HandleKHR");
    return function(device, pGetWin32HandleInfo, pHandle);
}
VkResult VKAPI_CALL vkGetMemoryWin32HandleNV(VkDevice device, VkDeviceMemory memory, VkExternalMemoryHandleTypeFlagsNV handleType, HANDLE* pHandle)
{
    static PFN_vkGetMemoryWin32HandleNV function;
    if (!function)
        function = (PFN_vkGetMemoryWin32HandleNV)PortVulkanProcAddress("vkGetMemoryWin32HandleNV");
    return function(device, memory, handleType, pHandle);
}
VkResult VKAPI_CALL vkGetPhysicalDeviceSurfacePresentModes2EXT(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, uint32_t* pPresentModeCount, VkPresentModeKHR* pPresentModes)
{
    static PFN_vkGetPhysicalDeviceSurfacePresentModes2EXT function;
    if (!function)
        function = (PFN_vkGetPhysicalDeviceSurfacePresentModes2EXT)PortVulkanProcAddress("vkGetPhysicalDeviceSurfacePresentModes2EXT");
    return function(physicalDevice, pSurfaceInfo, pPresentModeCount, pPresentModes);
}
VkResult VKAPI_CALL vkAcquireFullScreenExclusiveModeEXT(VkDevice device, VkSwapchainKHR swapchain)
{
    static PFN_vkAcquireFullScreenExclusiveModeEXT function;
    if (!function)
        function = (PFN_vkAcquireFullScreenExclusiveModeEXT)PortVulkanProcAddress("vkAcquireFullScreenExclusiveModeEXT");
    return function(device, swapchain);
}
VkResult VKAPI_CALL vkReleaseFullScreenExclusiveModeEXT(VkDevice device, VkSwapchainKHR swapchain)
{
    static PFN_vkReleaseFullScreenExclusiveModeEXT function;
    if (!function)
        function = (PFN_vkReleaseFullScreenExclusiveModeEXT)PortVulkanProcAddress("vkReleaseFullScreenExclusiveModeEXT");
    return function(device, swapchain);
}
VkResult VKAPI_CALL vkGetDeviceGroupSurfacePresentModes2EXT(VkDevice device, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, VkDeviceGroupPresentModeFlagsKHR* pModes)
{
    static PFN_vkGetDeviceGroupSurfacePresentModes2EXT function;
    if (!function)
        function = (PFN_vkGetDeviceGroupSurfacePresentModes2EXT)PortVulkanProcAddress("vkGetDeviceGroupSurfacePresentModes2EXT");
    return function(device, pSurfaceInfo, pModes);
}
VkResult VKAPI_CALL vkAcquireWinrtDisplayNV(VkPhysicalDevice physicalDevice, VkDisplayKHR display)
{
    static PFN_vkAcquireWinrtDisplayNV function;
    if (!function)
        function = (PFN_vkAcquireWinrtDisplayNV)PortVulkanProcAddress("vkAcquireWinrtDisplayNV");
    return function(physicalDevice, display);
}
VkResult VKAPI_CALL vkGetWinrtDisplayNV(VkPhysicalDevice physicalDevice, uint32_t deviceRelativeId, VkDisplayKHR* pDisplay)
{
    static PFN_vkGetWinrtDisplayNV function;
    if (!function)
        function = (PFN_vkGetWinrtDisplayNV)PortVulkanProcAddress("vkGetWinrtDisplayNV");
    return function(physicalDevice, deviceRelativeId, pDisplay);
}
}
