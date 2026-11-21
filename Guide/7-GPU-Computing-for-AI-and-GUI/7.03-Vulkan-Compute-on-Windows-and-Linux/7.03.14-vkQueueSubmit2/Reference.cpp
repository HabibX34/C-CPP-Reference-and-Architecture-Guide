//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.14] vkQueueSubmit2
//! ============================================================================
/// Index category: Dispatch and Synchronization
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit2(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2* pSubmits, VkFence fence);

//! Definition and cost
/// Submits command buffers with synchronization2 semaphore metadata and an optional completion
/// fence.

//! Parameters, return value and failure states
/// Provide valid submission arrays and an unsignaled fence or null. Externally synchronize queue
/// access.
/// Returns VkResult. Success queues work. Wait before consuming host-visible output.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_14
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.14-vkQueueSubmit2/Example.cpp
