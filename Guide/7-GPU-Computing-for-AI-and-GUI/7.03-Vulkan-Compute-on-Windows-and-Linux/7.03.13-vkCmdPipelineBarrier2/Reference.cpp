//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.13] vkCmdPipelineBarrier2
//! ============================================================================
/// Index category: Dispatch and Synchronization
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier2(VkCommandBuffer commandBuffer, const VkDependencyInfo* pDependencyInfo);

//! Definition and cost
/// Records synchronization2 barriers for execution and memory dependencies and applicable layout
/// changes.

//! Parameters, return value and failure states
/// Specify producer and consumer stage/access scopes and resource ranges. Use explicit ownership
/// transfers when queue families differ.
/// Returns void. A barrier and a fence solve different parts of the dependency.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_13
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.13-vkCmdPipelineBarrier2/Example.cpp
