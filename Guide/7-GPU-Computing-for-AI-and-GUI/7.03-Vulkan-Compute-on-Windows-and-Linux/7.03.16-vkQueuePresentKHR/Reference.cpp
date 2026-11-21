//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.16] vkQueuePresentKHR
//! ============================================================================
/// Index category: Presentation and Portability
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR* pPresentInfo);

//! Definition and cost
/// Queues presentation of an acquired swapchain image, waiting on the specified binary semaphore.

//! Parameters, return value and failure states
/// Pass a presentation-capable queue and matching image indices, swapchains and wait semaphores.
/// Returns VkResult. Queue submit fences alone do not establish that presentation consumed a
/// semaphore.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_16
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.16-vkQueuePresentKHR/Example.cpp
