//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.12] vkCmdDispatch
//! ============================================================================
/// Index category: Dispatch and Synchronization
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR void VKAPI_CALL vkCmdDispatch(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ);

//! Definition and cost
/// Records execution of workgroups. Shader local size determines invocations per group.

//! Parameters, return value and failure states
/// Pass group counts within device limits. Round up safely and bounds-check inside the kernel.
/// Returns void. Execution occurs after queue submission.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_12
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.12-vkCmdDispatch/Example.cpp
