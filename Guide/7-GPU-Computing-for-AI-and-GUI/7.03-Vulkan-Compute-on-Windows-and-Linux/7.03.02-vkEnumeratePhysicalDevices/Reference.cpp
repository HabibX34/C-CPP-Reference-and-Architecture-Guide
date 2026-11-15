//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.02] vkEnumeratePhysicalDevices
//! ============================================================================
/// Index category: Instance and Device
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDevices(VkInstance instance, uint32_t* pPhysicalDeviceCount, VkPhysicalDevice* pPhysicalDevices);

//! Definition and cost
/// Enumerates devices exposed through the instance and enabled portability policy.

//! Parameters, return value and failure states
/// Use a count query followed by a fill call. Requery if enumeration returns VK_INCOMPLETE.
/// Returns VkResult. A successful zero count means no exposed device.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_02
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.02-vkEnumeratePhysicalDevices/Example.cpp
