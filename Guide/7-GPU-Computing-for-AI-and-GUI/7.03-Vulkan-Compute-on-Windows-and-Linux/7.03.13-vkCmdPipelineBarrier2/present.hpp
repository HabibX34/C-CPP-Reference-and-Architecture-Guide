//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Vulkan synchronization2 GEMM and WSI frame component
//! ============================================================================
/// Target  Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The compute fixture compares a 5×3 by 3×7 product. The WSI component is compiled in the project
/// and needs a host-created swapchain to exercise presentation.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#pragma once
#include <cstdint>
#include <span>
#include <vulkan/vulkan.h>

/// One graphics/present queue. The host creates the swapchain, records a command
/// per image with correct layouts, and supplies semaphores indexed by image.
inline VkResult present_frame(VkDevice device, VkQueue queue, VkSwapchainKHR chain, VkFence frame,
                              VkSemaphore available, std::span<const VkSemaphore> rendered,
                              std::span<const VkCommandBuffer> commands) {
    if (rendered.empty() || rendered.size() != commands.size())
        return VK_ERROR_INITIALIZATION_FAILED;
    auto status = vkWaitForFences(device, 1, &frame, VK_TRUE, UINT64_MAX);
    if (status != VK_SUCCESS)
        return status;
    uint32_t index{};
    /// [7.03.15] vkAcquireNextImageKHR: Acquires a swapchain image and schedules the supplied
    /// availability synchronization.
    status = vkAcquireNextImageKHR(device, chain, 100000000, available, VK_NULL_HANDLE, &index);
    const bool suboptimal = status == VK_SUBOPTIMAL_KHR;
    if (status != VK_SUCCESS && !suboptimal)
        return status;
    /// Array sizes are the swapchain image count. A violation is fatal to this frame.
    if (index >= rendered.size())
        return VK_ERROR_INITIALIZATION_FAILED;
    status = vkResetFences(device, 1, &frame);
    if (status != VK_SUCCESS)
        return status;
    VkSemaphoreSubmitInfo wait{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};
    wait.semaphore = available;
    wait.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    VkSemaphoreSubmitInfo signal{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};
    signal.semaphore = rendered[index];
    signal.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    VkCommandBufferSubmitInfo command{VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO};
    command.commandBuffer = commands[index];
    VkSubmitInfo2 submit{VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
    submit.waitSemaphoreInfoCount = 1;
    submit.pWaitSemaphoreInfos = &wait;
    submit.commandBufferInfoCount = 1;
    submit.pCommandBufferInfos = &command;
    submit.signalSemaphoreInfoCount = 1;
    submit.pSignalSemaphoreInfos = &signal;
    /// [7.03.14] vkQueueSubmit2: Submits command buffers with synchronization2 semaphore metadata and
    /// an optional completion fence.
    status = vkQueueSubmit2(queue, 1, &submit, frame);
    if (status != VK_SUCCESS)
        return status;
    VkPresentInfoKHR present{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    present.waitSemaphoreCount = 1;
    present.pWaitSemaphores = &rendered[index];
    present.swapchainCount = 1;
    present.pSwapchains = &chain;
    present.pImageIndices = &index;
    /// [7.03.16] vkQueuePresentKHR: Queues presentation of an acquired swapchain image, waiting on
    /// the specified binary semaphore.
    status = vkQueuePresentKHR(queue, &present);
    return status == VK_SUCCESS && suboptimal ? VK_SUBOPTIMAL_KHR : status;
}
