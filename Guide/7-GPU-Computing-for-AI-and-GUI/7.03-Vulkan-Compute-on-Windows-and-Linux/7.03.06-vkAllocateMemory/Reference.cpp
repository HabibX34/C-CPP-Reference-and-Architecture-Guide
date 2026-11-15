//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.06] vkAllocateMemory
//! ============================================================================
/// Index category: Buffers and Memory
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkAllocateMemory(VkDevice device, const VkMemoryAllocateInfo* pAllocateInfo, const VkAllocationCallbacks* pAllocator, VkDeviceMemory* pMemory);

//! Definition and cost
/// Allocates a Vulkan memory object from a selected type. Real applications commonly suballocate
/// blocks.

//! Parameters, return value and failure states
/// Choose a compatible memory type and size. Account for heap pressure and allocation-count
/// limits.
/// Returns VkResult and allocation on success.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_06
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.06-vkAllocateMemory/Example.cpp
