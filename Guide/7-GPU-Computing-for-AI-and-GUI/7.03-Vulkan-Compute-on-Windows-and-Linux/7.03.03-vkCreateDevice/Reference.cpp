//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.03] vkCreateDevice
//! ============================================================================
/// Index category: Instance and Device
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkCreateDevice(VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDevice* pDevice);

//! Definition and cost
/// Creates a logical device with selected queues, extensions and enabled features.

//! Parameters, return value and failure states
/// Pass supported queue families and feature structs. Query synchronization2 support before
/// enabling it.
/// Returns VkResult. Queue handles are retrieved from the created device.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_03
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.03-vkCreateDevice/Example.cpp
