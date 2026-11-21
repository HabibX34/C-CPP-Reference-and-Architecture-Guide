//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.08] vkCreateShaderModule
//! ============================================================================
/// Index category: Compute Setup
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateShaderModule(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderModule* pShaderModule);

//! Definition and cost
/// Creates a module from SPIR-V words. Pipeline creation then selects its stage and entry point.

//! Parameters, return value and failure states
/// Pass valid SPIR-V and byte size divisible by four. Compile and validate against the intended
/// Vulkan environment.
/// Returns VkResult and a module handle on success.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_08
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.08-vkCreateShaderModule/Example.cpp
