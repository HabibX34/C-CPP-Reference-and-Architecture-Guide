//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.05] vkGetBufferMemoryRequirements
//! ============================================================================
/// Index category: Buffers and Memory
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements(VkDevice device, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements);

//! Definition and cost
/// Obtains required allocation size, alignment and compatible memory-type bitmask.

//! Parameters, return value and failure states
/// Pass a created buffer and writable requirements. Select a type using both the mask and
/// requested properties.
/// Fills the requirements. Buffer size alone can be smaller than required allocation size.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_05
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.05-vkGetBufferMemoryRequirements/Example.cpp
