//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.04] vkCreateBuffer
//! ============================================================================
/// Index category: Buffers and Memory
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateBuffer(VkDevice device, const VkBufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBuffer* pBuffer);

//! Definition and cost
/// Creates a buffer object describing size, usage and sharing. Its memory is supplied separately.

//! Parameters, return value and failure states
/// Pass valid usage flags and size. Choose storage-buffer usage for the compute shader.
/// Returns VkResult and an unbound buffer.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_04
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.04-vkCreateBuffer/Example.cpp
