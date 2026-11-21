//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.15] vkAcquireNextImageKHR
//! ============================================================================
/// Index category: Presentation and Portability
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore semaphore, VkFence fence, uint32_t* pImageIndex);

//! Definition and cost
/// Acquires a swapchain image and schedules the supplied availability synchronization.

//! Parameters, return value and failure states
/// Provide a valid swapchain, timeout, unsignaled semaphore or fence, and image-index output.
/// Handles success, VK_SUBOPTIMAL_KHR, VK_ERROR_OUT_OF_DATE_KHR and timeout distinctly.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_15
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.15-vkAcquireNextImageKHR/Example.cpp
