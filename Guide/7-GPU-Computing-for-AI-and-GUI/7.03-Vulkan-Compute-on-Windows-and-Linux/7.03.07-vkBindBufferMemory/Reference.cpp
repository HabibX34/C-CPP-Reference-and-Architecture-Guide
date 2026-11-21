//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.07] vkBindBufferMemory
//! ============================================================================
/// Index category: Buffers and Memory
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory(VkDevice device, VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset);

//! Definition and cost
/// Binds a buffer's backing range within a memory allocation.

//! Parameters, return value and failure states
/// Use compatible allocation, aligned offset and sufficient size. Preserve memory until the
/// buffer is released.
/// Returns VkResult.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_07
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.07-vkBindBufferMemory/Example.cpp
