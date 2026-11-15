//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.11] vkCmdBindPipeline
//! ============================================================================
/// Index category: Dispatch and Synchronization
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR void VKAPI_CALL vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline);

//! Definition and cost
/// Records a pipeline binding in an active command buffer. It selects state for later dispatches
/// at the bind point.

//! Parameters, return value and failure states
/// Use VK_PIPELINE_BIND_POINT_COMPUTE for this example. Bind matching descriptor sets before
/// dispatch.
/// Returns void. Validation layers diagnose many invalid recording states.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_11
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.11-vkCmdBindPipeline/Example.cpp
