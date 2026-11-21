//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.05] vkGetBufferMemoryRequirements — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Choose a compute queue and supported memory type, bind buffers, create descriptors
/// and a compute pipeline, then record dispatch and synchronization. Host visibility and
/// execution order are distinct. The optional presentation path also needs a compatible surface
/// and swapchain.
/// Expected result: The compute fixture compares a 5×3 by 3×7 product. The WSI component is
/// compiled in the project and needs a host-created swapchain to exercise presentation.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/vulkan_gemm/main.cpp
/// Platform: Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// Build target: guide_7_03_05

#include "present.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Vulkan {
    VkInstance instance{};
    VkDevice device{};
    VkBuffer buffer{};
    VkDeviceMemory memory{};
    void *mapped{};
    VkShaderModule shader{};
    VkDescriptorSetLayout descriptors{};
    VkPipelineLayout layout{};
    VkPipeline pipeline{};
    VkDescriptorPool pool{};
    VkCommandPool commands{};
    VkFence fence{};
    ~Vulkan() {
        if (device) {
            vkDeviceWaitIdle(device);
            if (fence)
                vkDestroyFence(device, fence, nullptr);
            if (commands)
                vkDestroyCommandPool(device, commands, nullptr);
            if (pool)
                vkDestroyDescriptorPool(device, pool, nullptr);
            if (pipeline)
                vkDestroyPipeline(device, pipeline, nullptr);
            if (layout)
                vkDestroyPipelineLayout(device, layout, nullptr);
            if (descriptors)
                vkDestroyDescriptorSetLayout(device, descriptors, nullptr);
            if (shader)
                vkDestroyShaderModule(device, shader, nullptr);
            if (mapped)
                vkUnmapMemory(device, memory);
            if (buffer)
                vkDestroyBuffer(device, buffer, nullptr);
            if (memory)
                vkFreeMemory(device, memory, nullptr);
            vkDestroyDevice(device, nullptr);
        }
        if (instance)
            vkDestroyInstance(instance, nullptr);
    }
};
void ok(VkResult r) {
    if (r != VK_SUCCESS)
        throw std::runtime_error("VkResult " + std::to_string(r));
}
std::vector<uint32_t> spirv(const char *file) {
    std::ifstream in(file, std::ios::binary | std::ios::ate);
    const auto bytes = static_cast<std::streamoff>(in.tellg());
    if (bytes <= 0 || bytes > (1 << 20) || bytes % 4 != 0)
        throw std::runtime_error("shader size");
    std::vector<uint32_t> out(static_cast<std::size_t>(bytes) / 4);
    in.seekg(0);
    if (!in.read(reinterpret_cast<char *>(out.data()), bytes) || out[0] != 0x07230203u)
        throw std::runtime_error("SPIR-V");
    return out;
}
bool has(const std::vector<VkExtensionProperties> &extensions, const char *name) {
    return std::any_of(extensions.begin(), extensions.end(),
                       [&](const auto &x) { return std::strcmp(name, x.extensionName) == 0; });
}
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) try {
    if (argc != 2)
        return 2;
    Vulkan v;
    uint32_t n{};
    ok(vkEnumerateInstanceExtensionProperties(nullptr, &n, nullptr));
    std::vector<VkExtensionProperties> ext(n);
    ok(vkEnumerateInstanceExtensionProperties(nullptr, &n, ext.data()));
    const char *enumerate = "VK_KHR_portability_enumeration";
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.apiVersion = VK_API_VERSION_1_3;
    VkInstanceCreateInfo instance{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    instance.pApplicationInfo = &app;
    if (has(ext, enumerate)) {
        instance.enabledExtensionCount = 1;
        instance.ppEnabledExtensionNames = &enumerate;
        /// [7.03.17] MoltenVK Portability Profile: Exposes a Vulkan portability implementation over Metal
        /// with an advertised feature subset.
        instance.flags = VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
    }
    /// [7.03.01] vkCreateInstance: Creates an instance with chosen API version, extensions and
    /// layers.
    ok(vkCreateInstance(&instance, nullptr, &v.instance));
    /// [7.03.02] vkEnumeratePhysicalDevices: Enumerates devices exposed through the instance and
    /// enabled portability policy.
    ok(vkEnumeratePhysicalDevices(v.instance, &n, nullptr));
    std::vector<VkPhysicalDevice> physical(n);
    ok(vkEnumeratePhysicalDevices(v.instance, &n, physical.data()));
    VkPhysicalDevice chosen{};
    uint32_t family{};
    for (auto device : physical) {
        VkPhysicalDeviceProperties p{};
        vkGetPhysicalDeviceProperties(device, &p);
        if (p.apiVersion < VK_API_VERSION_1_3)
            continue;
        VkPhysicalDeviceVulkan13Features supported{
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
        VkPhysicalDeviceFeatures2 probe{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
        probe.pNext = &supported;
        vkGetPhysicalDeviceFeatures2(device, &probe);
        if (!supported.synchronization2)
            continue;
        uint32_t count{};
        vkGetPhysicalDeviceQueueFamilyProperties(device, &count, nullptr);
        std::vector<VkQueueFamilyProperties> families(count);
        vkGetPhysicalDeviceQueueFamilyProperties(device, &count, families.data());
        for (uint32_t i = 0; i < count; ++i)
            if (families[i].queueCount && (families[i].queueFlags & VK_QUEUE_COMPUTE_BIT)) {
                chosen = device;
                family = i;
                break;
            }
        if (chosen)
            break;
    }
    if (!chosen)
        throw std::runtime_error("Vulkan 1.3 compute unavailable");
    ok(vkEnumerateDeviceExtensionProperties(chosen, nullptr, &n, nullptr));
    ext.resize(n);
    ok(vkEnumerateDeviceExtensionProperties(chosen, nullptr, &n, ext.data()));
    const char *subset = "VK_KHR_portability_subset";
    float priority = 1.f;
    VkDeviceQueueCreateInfo queue_info{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
    queue_info.queueFamilyIndex = family;
    queue_info.queueCount = 1;
    queue_info.pQueuePriorities = &priority;
    VkPhysicalDeviceVulkan13Features features{
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
    features.synchronization2 = VK_TRUE;
    VkDeviceCreateInfo device_info{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    device_info.pNext = &features;
    device_info.queueCreateInfoCount = 1;
    device_info.pQueueCreateInfos = &queue_info;
    if (has(ext, subset)) {
        device_info.enabledExtensionCount = 1;
        device_info.ppEnabledExtensionNames = &subset;
    }
    /// [7.03.03] vkCreateDevice: Creates a logical device with selected queues, extensions and
    /// enabled features.
    ok(vkCreateDevice(chosen, &device_info, nullptr, &v.device));
    VkQueue queue{};
    vkGetDeviceQueue(v.device, family, 0, &queue);

    constexpr uint32_t m = 5, k = 3, ncols = 7;
    constexpr std::array<uint32_t, 3> shape{m, k, ncols};
    std::array<float, m * k + k * ncols + m * ncols> data{};
    constexpr auto inputs = m * k + k * ncols;
    for (uint32_t i = 0; i < inputs; ++i)
        data[i] = static_cast<float>(int(i % 9) - 4) / 8;
    VkBufferCreateInfo b{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    b.size = sizeof data;
    b.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    b.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    /// [7.03.04] vkCreateBuffer: Creates a buffer object describing size, usage and sharing. Its
    /// memory is supplied separately.
    ok(vkCreateBuffer(v.device, &b, nullptr, &v.buffer));
    VkMemoryRequirements need{};
    //# [7.03.05] vkGetBufferMemoryRequirements: Obtains required allocation size, alignment and
    //# compatible memory-type bitmask.
    vkGetBufferMemoryRequirements(v.device, v.buffer, &need);
    VkPhysicalDeviceMemoryProperties properties{};
    vkGetPhysicalDeviceMemoryProperties(chosen, &properties);
    constexpr auto desired =
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    uint32_t type = 0;
    for (; type < properties.memoryTypeCount; ++type)
        if ((need.memoryTypeBits & (1u << type)) &&
            (properties.memoryTypes[type].propertyFlags & desired) == desired)
            break;
    if (type == properties.memoryTypeCount)
        throw std::runtime_error("coherent memory unavailable");
    VkMemoryAllocateInfo mem{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    mem.allocationSize = need.size;
    mem.memoryTypeIndex = type;
    /// [7.03.06] vkAllocateMemory: Allocates a Vulkan memory object from a selected type. Real
    /// applications commonly suballocate blocks.
    ok(vkAllocateMemory(v.device, &mem, nullptr, &v.memory));
    /// [7.03.07] vkBindBufferMemory: Binds a buffer's backing range within a memory allocation.
    ok(vkBindBufferMemory(v.device, v.buffer, v.memory, 0));
    ok(vkMapMemory(v.device, v.memory, 0, sizeof data, 0, &v.mapped));
    std::memcpy(v.mapped, data.data(), sizeof data);

    const auto code = spirv(argv[1]);
    VkShaderModuleCreateInfo shader{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
    shader.codeSize = code.size() * sizeof(uint32_t);
    shader.pCode = code.data();
    /// [7.03.08] vkCreateShaderModule: Creates a module from SPIR-V words. Pipeline creation then
    /// selects its stage and entry point.
    ok(vkCreateShaderModule(v.device, &shader, nullptr, &v.shader));
    VkDescriptorSetLayoutBinding binding{0, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1,
                                         VK_SHADER_STAGE_COMPUTE_BIT, nullptr};
    VkDescriptorSetLayoutCreateInfo descriptors{
        VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    descriptors.bindingCount = 1;
    descriptors.pBindings = &binding;
    /// [7.03.09] vkCreateDescriptorSetLayout: Declares descriptor bindings, types and stage
    /// visibility. The pipeline layout must match shader declarations.
    ok(vkCreateDescriptorSetLayout(v.device, &descriptors, nullptr, &v.descriptors));
    VkPushConstantRange push{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof shape};
    VkPipelineLayoutCreateInfo layout{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    layout.setLayoutCount = 1;
    layout.pSetLayouts = &v.descriptors;
    layout.pushConstantRangeCount = 1;
    layout.pPushConstantRanges = &push;
    ok(vkCreatePipelineLayout(v.device, &layout, nullptr, &v.layout));
    VkComputePipelineCreateInfo pipeline{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
    pipeline.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    pipeline.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    pipeline.stage.module = v.shader;
    pipeline.stage.pName = "main";
    pipeline.layout = v.layout;
    /// [7.03.10] vkCreateComputePipelines: Builds compute pipeline state from stage and pipeline
    /// layout. Driver compilation can incur startup latency.
    ok(vkCreateComputePipelines(v.device, VK_NULL_HANDLE, 1, &pipeline, nullptr, &v.pipeline));
    VkDescriptorPoolSize slots{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1};
    VkDescriptorPoolCreateInfo pool{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
    pool.maxSets = 1;
    pool.poolSizeCount = 1;
    pool.pPoolSizes = &slots;
    ok(vkCreateDescriptorPool(v.device, &pool, nullptr, &v.pool));
    VkDescriptorSetAllocateInfo allocation{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
    allocation.descriptorPool = v.pool;
    allocation.descriptorSetCount = 1;
    allocation.pSetLayouts = &v.descriptors;
    VkDescriptorSet set{};
    ok(vkAllocateDescriptorSets(v.device, &allocation, &set));
    VkDescriptorBufferInfo info{v.buffer, 0, sizeof data};
    VkWriteDescriptorSet write{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    write.dstSet = set;
    write.descriptorCount = 1;
    write.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    write.pBufferInfo = &info;
    vkUpdateDescriptorSets(v.device, 1, &write, 0, nullptr);

    VkCommandPoolCreateInfo cp{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    cp.queueFamilyIndex = family;
    ok(vkCreateCommandPool(v.device, &cp, nullptr, &v.commands));
    VkCommandBufferAllocateInfo cb{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    cb.commandPool = v.commands;
    cb.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cb.commandBufferCount = 1;
    VkCommandBuffer command{};
    ok(vkAllocateCommandBuffers(v.device, &cb, &command));
    VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    ok(vkBeginCommandBuffer(command, &begin));
    /// [7.03.11] vkCmdBindPipeline: Records a pipeline binding in an active command buffer. It
    /// selects state for later dispatches at the bind point.
    vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_COMPUTE, v.pipeline);
    vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_COMPUTE, v.layout, 0, 1, &set, 0,
                            nullptr);
    vkCmdPushConstants(command, v.layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof shape,
                       shape.data());
    /// [7.03.12] vkCmdDispatch: Records execution of workgroups. Shader local size determines
    /// invocations per group.
    vkCmdDispatch(command, (ncols + 7) / 8, (m + 7) / 8, 1);
    VkMemoryBarrier2 barrier{VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    barrier.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    barrier.srcAccessMask = VK_ACCESS_2_SHADER_WRITE_BIT;
    barrier.dstStageMask = VK_PIPELINE_STAGE_2_HOST_BIT;
    barrier.dstAccessMask = VK_ACCESS_2_HOST_READ_BIT;
    VkDependencyInfo dependency{VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    dependency.memoryBarrierCount = 1;
    dependency.pMemoryBarriers = &barrier;
    /// [7.03.13] vkCmdPipelineBarrier2: Records synchronization2 barriers for execution and memory
    /// dependencies and applicable layout changes.
    vkCmdPipelineBarrier2(command, &dependency);
    ok(vkEndCommandBuffer(command));
    VkFenceCreateInfo fence{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    ok(vkCreateFence(v.device, &fence, nullptr, &v.fence));
    VkCommandBufferSubmitInfo item{VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO};
    item.commandBuffer = command;
    VkSubmitInfo2 submit{VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
    submit.commandBufferInfoCount = 1;
    submit.pCommandBufferInfos = &item;
    /// [7.03.14] vkQueueSubmit2: Submits command buffers with synchronization2 semaphore metadata and
    /// an optional completion fence.
    ok(vkQueueSubmit2(queue, 1, &submit, v.fence));
    ok(vkWaitForFences(v.device, 1, &v.fence, VK_TRUE, UINT64_MAX));
    std::memcpy(data.data(), v.mapped, sizeof data);
    for (uint32_t i = 0; i < m; ++i)
        for (uint32_t j = 0; j < ncols; ++j) {
            double expected = 0;
            for (uint32_t q = 0; q < k; ++q)
                expected += double(data[i * k + q]) * data[m * k + q * ncols + j];
            const float result = data[inputs + i * ncols + j];
            if (!std::isfinite(result) || std::abs(result - expected) > 1e-5)
                return 1;
        }
    return 0;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
