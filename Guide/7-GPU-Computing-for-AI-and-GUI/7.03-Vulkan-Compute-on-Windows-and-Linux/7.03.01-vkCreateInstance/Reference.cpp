//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.01] vkCreateInstance
//! ============================================================================
/// Index category: Instance and Device
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateInstance(const VkInstanceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkInstance* pInstance);

//! Definition and cost
/// Creates an instance with chosen API version, extensions and layers.

//! Parameters, return value and failure states
/// Pass complete creation info, optional callbacks and output handle. Query extensions before
/// enabling them.
/// Returns VkResult and an instance on success.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_01
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.01-vkCreateInstance/Example.cpp
