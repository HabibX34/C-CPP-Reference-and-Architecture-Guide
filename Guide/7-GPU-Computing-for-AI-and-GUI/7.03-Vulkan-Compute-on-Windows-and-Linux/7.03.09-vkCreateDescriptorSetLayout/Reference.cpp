//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.09] vkCreateDescriptorSetLayout
//! ============================================================================
/// Index category: Compute Setup
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorSetLayout(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorSetLayout* pSetLayout);

//! Definition and cost
/// Declares descriptor bindings, types and stage visibility. The pipeline layout must match
/// shader declarations.

//! Parameters, return value and failure states
/// Pass compatible binding descriptions and flags. Update concrete resources through a descriptor
/// set.
/// Returns VkResult and the layout handle.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_09
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.09-vkCreateDescriptorSetLayout/Example.cpp
