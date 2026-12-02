// Vulkan ray tracing: VK_KHR_acceleration_structure + VK_KHR_ray_query (inline queries from
// compute). Contract: engine/gfx/RayTracing.h.
//
// Enabled at device creation only when every extension and feature is present (instance API is
// 1.1, so buffer_device_address / descriptor_indexing / spirv_1_4 / shader_float_controls are
// enabled as extensions). AIVERSE_VK_RAYTRACING=0 keeps it off. Without ray tracing nothing in
// the backend changes: buffer usage and memory flags stay as before.
//
// Synchronization (single graphics queue, frame command buffer, outside render passes):
//   BLAS build:  TRANSFER/HOST writes + earlier AS builds (shared scratch) -> AS_BUILD,
//                then AS_BUILD write -> AS_BUILD read (TLAS, compaction query) + shader read.
//   TLAS build:  HOST (instance ring) + AS_BUILD + COMPUTE/FRAGMENT reads of the previous
//                contents (refit = write-after-read) -> AS_BUILD,
//                then AS_BUILD write -> COMPUTE/FRAGMENT/AS_BUILD read.
//   Compaction:  vkCmdWriteAccelerationStructuresPropertiesKHR after the build; the size is
//                read without waiting once the frame fence completed, then COMPACT copy.
// Destruction always goes through deferDestroy (frame serial fence).
#include "VkDevice.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace aiverse::gfx::vk {
namespace {

bool hasExt(const std::vector<VkExtensionProperties>& list, const char* name) {
    for (const auto& e : list) if (std::strcmp(e.extensionName, name) == 0) return true;
    return false;
}
bool envDisabled(const char* name) {
    const char* v = std::getenv(name);
    return v && v[0] == '0';
}
VkDeviceSize alignUp(VkDeviceSize v, VkDeviceSize a) { return a ? (v + a - 1) / a * a : v; }

VkBuildAccelerationStructureFlagsKHR buildFlags(uint32_t flags) {
    VkBuildAccelerationStructureFlagsKHR f = 0;
    if (flags & kAccelPreferFastTrace) f |= VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;
    if (flags & kAccelPreferFastBuild) f |= VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR;
    if (flags & kAccelAllowUpdate) f |= VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR;
    if (flags & kAccelAllowCompaction) f |= VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_COMPACTION_BIT_KHR;
    return f;
}

// Required for VK_KHR_acceleration_structure + VK_KHR_ray_query on a Vulkan 1.1 instance.
constexpr const char* kRayTracingExtensions[] = {
    VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME,
    VK_KHR_RAY_QUERY_EXTENSION_NAME,
    VK_KHR_DEFERRED_HOST_OPERATIONS_EXTENSION_NAME,
    VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME,
    VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME,
    VK_KHR_SPIRV_1_4_EXTENSION_NAME,
    VK_KHR_SHADER_FLOAT_CONTROLS_EXTENSION_NAME,
};

} // namespace

const void* VulkanDevice::prepareRayTracing(const std::vector<VkExtensionProperties>& available,
                                            std::vector<const char*>& extensions) {
    rayTracing_ = false;
    rayTracingFirstExtension_ = extensions.size();
    if (envDisabled("AIVERSE_VK_RAYTRACING")) {
        std::fprintf(stderr, "[gfx] Vulkan ray tracing: disabled by AIVERSE_VK_RAYTRACING=0\n");
        return nullptr;
    }
    for (const char* name : kRayTracingExtensions)
        if (!hasExt(available, name)) return nullptr;
    auto features2 = reinterpret_cast<PFN_vkGetPhysicalDeviceFeatures2>(
        vkGetInstanceProcAddr(instance_, "vkGetPhysicalDeviceFeatures2"));
    if (!features2) return nullptr;
    rtQueryFeatures_ = vkStruct<VkPhysicalDeviceRayQueryFeaturesKHR>(
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR);
    rtAccelFeatures_ = vkStruct<VkPhysicalDeviceAccelerationStructureFeaturesKHR>(
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR);
    rtAddressFeatures_ = vkStruct<VkPhysicalDeviceBufferDeviceAddressFeatures>(
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES);
    rtAccelFeatures_.pNext = &rtQueryFeatures_;
    rtAddressFeatures_.pNext = &rtAccelFeatures_;
    auto query = vkStruct<VkPhysicalDeviceFeatures2>(VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2);
    query.pNext = &rtAddressFeatures_;
    features2(gpu_, &query);
    if (!rtQueryFeatures_.rayQuery || !rtAccelFeatures_.accelerationStructure ||
        !rtAddressFeatures_.bufferDeviceAddress) return nullptr;
    // Enable exactly what is used: no capture/replay, no indirect builds, no host commands.
    const VkBool32 rayQuery = VK_TRUE;
    rtQueryFeatures_ = vkStruct<VkPhysicalDeviceRayQueryFeaturesKHR>(
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR);
    rtQueryFeatures_.rayQuery = rayQuery;
    rtAccelFeatures_ = vkStruct<VkPhysicalDeviceAccelerationStructureFeaturesKHR>(
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR);
    rtAccelFeatures_.accelerationStructure = VK_TRUE;
    rtAddressFeatures_ = vkStruct<VkPhysicalDeviceBufferDeviceAddressFeatures>(
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES);
    rtAddressFeatures_.bufferDeviceAddress = VK_TRUE;
    rtAccelFeatures_.pNext = &rtQueryFeatures_;
    rtAddressFeatures_.pNext = &rtAccelFeatures_;
    for (const char* name : kRayTracingExtensions) {
        bool present = false;
        for (const char* e : extensions) if (std::strcmp(e, name) == 0) { present = true; break; }
        if (!present) extensions.push_back(name);   // vendor requests may already list some
    }
    rayTracing_ = true;
    return &rtAddressFeatures_;
}

void VulkanDevice::finishRayTracing() {
    info_.rayTracing = false;
    info_.rayTracingHardware = false;
    info_.rayTracingLimits = {};
    if (!rayTracing_) return;
    auto load = [&](const char* name) { return vkGetDeviceProcAddr(device_, name); };
    rt_.getBufferDeviceAddress = reinterpret_cast<PFN_vkGetBufferDeviceAddressKHR>(load("vkGetBufferDeviceAddressKHR"));
    rt_.createAccelerationStructure = reinterpret_cast<PFN_vkCreateAccelerationStructureKHR>(load("vkCreateAccelerationStructureKHR"));
    rt_.destroyAccelerationStructure = reinterpret_cast<PFN_vkDestroyAccelerationStructureKHR>(load("vkDestroyAccelerationStructureKHR"));
    rt_.getBuildSizes = reinterpret_cast<PFN_vkGetAccelerationStructureBuildSizesKHR>(load("vkGetAccelerationStructureBuildSizesKHR"));
    rt_.cmdBuild = reinterpret_cast<PFN_vkCmdBuildAccelerationStructuresKHR>(load("vkCmdBuildAccelerationStructuresKHR"));
    rt_.getAccelerationStructureAddress = reinterpret_cast<PFN_vkGetAccelerationStructureDeviceAddressKHR>(load("vkGetAccelerationStructureDeviceAddressKHR"));
    rt_.cmdWriteProperties = reinterpret_cast<PFN_vkCmdWriteAccelerationStructuresPropertiesKHR>(load("vkCmdWriteAccelerationStructuresPropertiesKHR"));
    rt_.cmdCopy = reinterpret_cast<PFN_vkCmdCopyAccelerationStructureKHR>(load("vkCmdCopyAccelerationStructureKHR"));
    if (!rt_.getBufferDeviceAddress || !rt_.createAccelerationStructure || !rt_.destroyAccelerationStructure ||
        !rt_.getBuildSizes || !rt_.cmdBuild || !rt_.getAccelerationStructureAddress ||
        !rt_.cmdWriteProperties || !rt_.cmdCopy) {
        // Extensions are enabled but unusable: report no ray tracing. Buffer usage stays
        // compatible because memory still carries DEVICE_ADDRESS.
        std::fprintf(stderr, "[gfx] Vulkan ray tracing: entry points missing, disabled\n");
        rayTracing_ = false;
        memory_.setBufferDeviceAddress(true);
        return;
    }
    memory_.setBufferDeviceAddress(true);
    rtAccelProps_ = vkStruct<VkPhysicalDeviceAccelerationStructurePropertiesKHR>(
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR);
    if (auto props2 = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties2>(
            vkGetInstanceProcAddr(instance_, "vkGetPhysicalDeviceProperties2"))) {
        auto p = vkStruct<VkPhysicalDeviceProperties2>(VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2);
        p.pNext = &rtAccelProps_;
        props2(gpu_, &p);
    }
    rayTracingHardware_ = gpuProps_.deviceType != VK_PHYSICAL_DEVICE_TYPE_CPU;
    info_.rayTracing = true;
    info_.rayTracingHardware = rayTracingHardware_;
    info_.rayTracingLimits.maxInstances = rtAccelProps_.maxInstanceCount;
    info_.rayTracingLimits.maxPrimitivesPerBlas = rtAccelProps_.maxPrimitiveCount;
    info_.rayTracingLimits.maxGeometriesPerBlas = rtAccelProps_.maxGeometryCount;
    info_.rayTracingLimits.scratchAlignment = rtAccelProps_.minAccelerationStructureScratchOffsetAlignment;
    info_.rayTracingLimits.compaction = true;
    info_.rayTracingLimits.refit = true;
    std::fprintf(stderr, "[gfx] Vulkan ray tracing: VK_KHR_ray_query on %s (%s), max instances %llu, max triangles/BLAS %llu\n",
                 gpuProps_.deviceName, rayTracingHardware_ ? "hardware" : "software",
                 static_cast<unsigned long long>(rtAccelProps_.maxInstanceCount),
                 static_cast<unsigned long long>(rtAccelProps_.maxPrimitiveCount));
}

void VulkanDevice::releaseAccelNative(VAccel& a) {
    if (a.handle && rt_.destroyAccelerationStructure) rt_.destroyAccelerationStructure(device_, a.handle, nullptr);
    if (a.buffer) vkDestroyBuffer(device_, a.buffer, nullptr);
    memory_.release(a.alloc);
    if (a.scratch) vkDestroyBuffer(device_, a.scratch, nullptr);
    memory_.release(a.scratchAlloc);
    for (auto& ib : a.instanceRing) {
        if (ib.buffer) vkDestroyBuffer(device_, ib.buffer, nullptr);
        memory_.release(ib.alloc);
    }
    if (a.compactQuery) vkDestroyQueryPool(device_, a.compactQuery, nullptr);
    a = VAccel{};
}

void VulkanDevice::shutdownRayTracing() {
    accels_.each([&](VAccel& a) { releaseAccelNative(a); });
    accels_ = Pool<VAccel>{};
    if (blasScratch_) vkDestroyBuffer(device_, blasScratch_, nullptr);
    memory_.release(blasScratchAlloc_);
    blasScratch_ = VK_NULL_HANDLE;
    blasScratchBytes_ = 0;
}

bool VulkanDevice::rayTracingReady(const char* what) {
    if (!rayTracing_) { error_ = std::string("Vulkan: ") + what + ": device has no ray tracing"; return false; }
    if (!healthy_ || !recording_ || inPass_ || activeComputeId_) {
        error_ = std::string("Vulkan: ") + what + " must be encoded inside a frame, outside passes and compute";
        return false;
    }
    return true;
}

VkDeviceAddress VulkanDevice::bufferAddress(VkBuffer buffer) const {
    auto info = vkStruct<VkBufferDeviceAddressInfo>(VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO);
    info.buffer = buffer;
    return rt_.getBufferDeviceAddress(device_, &info);
}

void VulkanDevice::accelBarrier(VkCommandBuffer cb, VkPipelineStageFlags src, VkAccessFlags srcAccess,
                                VkPipelineStageFlags dst, VkAccessFlags dstAccess) {
    auto b = vkStruct<VkMemoryBarrier>(VK_STRUCTURE_TYPE_MEMORY_BARRIER);
    b.srcAccessMask = srcAccess;
    b.dstAccessMask = dstAccess;
    vkCmdPipelineBarrier(cb, src, dst, 0, 1, &b, 0, nullptr, 0, nullptr);
}

bool VulkanDevice::ensureBlasScratch(size_t bytes) {
    const size_t align = std::max<size_t>(rtAccelProps_.minAccelerationStructureScratchOffsetAlignment, 1);
    const size_t need = bytes + align;
    if (blasScratch_ && blasScratchBytes_ >= need) return true;
    // The old scratch may still be read by in-flight builds: retire it with the frame fence.
    if (blasScratch_) {
        VkBuffer old = blasScratch_;
        Allocation oldAlloc = blasScratchAlloc_;
        deferDestroy([this, old, oldAlloc]() mutable { vkDestroyBuffer(device_, old, nullptr); memory_.release(oldAlloc); });
        rtStats_.scratchBytes -= std::min(rtStats_.scratchBytes, blasScratchBytes_);
        blasScratch_ = VK_NULL_HANDLE; blasScratchAlloc_ = {}; blasScratchBytes_ = 0;
    }
    const size_t size = std::max<size_t>(need, size_t(1) << 20);   // grow in >= 1 MB steps
    size_t rounded = size_t(1) << 20;
    while (rounded < size) rounded <<= 1;
    if (!createBufferObject(rounded, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                            false, blasScratch_, blasScratchAlloc_)) return false;
    blasScratchBytes_ = rounded;
    rtStats_.scratchBytes += rounded;
    return true;
}

bool VulkanDevice::blasGeometry(const BottomLevelAccelDesc& desc, std::vector<VkAccelerationStructureGeometryKHR>& geometries,
                                std::vector<VkAccelerationStructureBuildRangeInfoKHR>& ranges,
                                std::vector<uint32_t>& counts, uint64_t& triangles) {
    geometries.assign(desc.geometryCount, {});
    ranges.assign(desc.geometryCount, {});
    counts.assign(desc.geometryCount, 0);
    triangles = 0;
    for (uint32_t i = 0; i < desc.geometryCount; ++i) {
        const auto& g = desc.geometries[i];
        VBuffer* vb = buffers_.get(g.vertexBuffer.id);
        VBuffer* ib = buffers_.get(g.indexBuffer.id);
        const uint64_t indexSize = g.indexType == IndexType::UInt16 ? 2 : 4;
        const auto geometryBuffer = [](const VBuffer* b) {
            return b && !b->versions.empty() &&
                   (b->type == BufferType::Vertex || b->type == BufferType::Index || b->type == BufferType::Storage);
        };
        if (!geometryBuffer(vb) || !geometryBuffer(ib) ||
            g.vertexOffset + uint64_t(g.vertexCount - 1) * g.vertexStride + 12 > vb->size ||
            g.indexOffset + uint64_t(g.indexCount) * indexSize > ib->size) {
            error_ = "Vulkan: BLAS geometry needs in-range Vertex/Index/Storage buffers";
            return false;
        }
        const VkDeviceAddress vAddr = bufferAddress(resolveBuffer(g.vertexBuffer.id, serial_));
        const VkDeviceAddress iAddr = bufferAddress(resolveBuffer(g.indexBuffer.id, serial_));
        if (!vAddr || !iAddr) { error_ = "Vulkan: BLAS geometry buffer has no device address"; return false; }
        auto& geo = geometries[i];
        geo = vkStruct<VkAccelerationStructureGeometryKHR>(VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR);
        geo.geometryType = VK_GEOMETRY_TYPE_TRIANGLES_KHR;
        geo.flags = g.opaque ? VK_GEOMETRY_OPAQUE_BIT_KHR : VK_GEOMETRY_NO_DUPLICATE_ANY_HIT_INVOCATION_BIT_KHR;
        auto& tri = geo.geometry.triangles;
        tri = vkStruct<VkAccelerationStructureGeometryTrianglesDataKHR>(
            VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR);
        tri.vertexFormat = VK_FORMAT_R32G32B32_SFLOAT;
        tri.vertexData.deviceAddress = vAddr + g.vertexOffset;
        tri.vertexStride = g.vertexStride;
        tri.maxVertex = g.vertexCount - 1;
        tri.indexType = g.indexType == IndexType::UInt16 ? VK_INDEX_TYPE_UINT16 : VK_INDEX_TYPE_UINT32;
        tri.indexData.deviceAddress = iAddr + g.indexOffset;
        counts[i] = g.indexCount / 3;
        ranges[i] = {counts[i], 0, 0, 0};
        triangles += counts[i];
    }
    return true;
}

AccelerationStructureHandle VulkanDevice::createBottomLevelAccel(const BottomLevelAccelDesc& desc) {
    if (!rayTracingReady("createBottomLevelAccel")) { ++rtStats_.refusedBuilds; return {}; }
    if (!validateBottomLevelAccelDesc(desc) ||
        (info_.rayTracingLimits.maxGeometriesPerBlas && desc.geometryCount > info_.rayTracingLimits.maxGeometriesPerBlas)) {
        error_ = "Vulkan: invalid bottom-level acceleration structure description";
        ++rtStats_.refusedBuilds; return {};
    }
    std::vector<VkAccelerationStructureGeometryKHR> geometries;
    std::vector<VkAccelerationStructureBuildRangeInfoKHR> ranges;
    std::vector<uint32_t> counts;
    uint64_t triangles = 0;
    if (!blasGeometry(desc, geometries, ranges, counts, triangles)) { ++rtStats_.refusedBuilds; return {}; }
    if (info_.rayTracingLimits.maxPrimitivesPerBlas && triangles > info_.rayTracingLimits.maxPrimitivesPerBlas) {
        error_ = "Vulkan: BLAS exceeds maxPrimitiveCount"; ++rtStats_.refusedBuilds; return {};
    }
    auto build = vkStruct<VkAccelerationStructureBuildGeometryInfoKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR);
    build.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
    build.flags = buildFlags(desc.flags);
    build.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
    build.geometryCount = desc.geometryCount;
    build.pGeometries = geometries.data();
    auto sizes = vkStruct<VkAccelerationStructureBuildSizesInfoKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR);
    rt_.getBuildSizes(device_, VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &build, counts.data(), &sizes);
    const uint64_t scratchAlign=std::max<uint64_t>(rtAccelProps_.minAccelerationStructureScratchOffsetAlignment,1);
    const uint64_t scratchCharge=sizes.buildScratchSize<=UINT64_MAX-scratchAlign?
        accelRoundedBytes(sizes.buildScratchSize+scratchAlign,1ull<<20):0;
    if(desc.initialBuildByteLimit&&(!scratchCharge||!accelInitialBuildFits(desc.initialBuildByteLimit,sizes.accelerationStructureSize,scratchCharge))){
        error_="Vulkan: BLAS initial build budget";++rtStats_.refusedBuilds;return {};
    }
    if (!sizes.accelerationStructureSize || !ensureBlasScratch(size_t(sizes.buildScratchSize))) {
        error_ = "Vulkan: BLAS storage/scratch allocation failed"; ++rtStats_.refusedBuilds; return {};
    }
    VAccel a;
    a.flags = desc.flags;
    if (!createBufferObject(size_t(sizes.accelerationStructureSize),
                            VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                            false, a.buffer, a.alloc)) {
        ++rtStats_.refusedBuilds; return {};
    }
    auto ci = vkStruct<VkAccelerationStructureCreateInfoKHR>(VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR);
    ci.buffer = a.buffer;
    ci.size = sizes.accelerationStructureSize;
    ci.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
    if (rt_.createAccelerationStructure(device_, &ci, nullptr, &a.handle) != VK_SUCCESS) {
        releaseAccelNative(a);
        error_ = "Vulkan: vkCreateAccelerationStructureKHR failed"; ++rtStats_.refusedBuilds; return {};
    }
    if (desc.flags & kAccelAllowCompaction) {
        auto qi = vkStruct<VkQueryPoolCreateInfo>(VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO);
        qi.queryType = VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_KHR;
        qi.queryCount = 1;
        if (vkCreateQueryPool(device_, &qi, nullptr, &a.compactQuery) != VK_SUCCESS) a.compactQuery = VK_NULL_HANDLE;
    }
    auto addr = vkStruct<VkAccelerationStructureDeviceAddressInfoKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR);
    addr.accelerationStructure = a.handle;
    a.address = rt_.getAccelerationStructureAddress(device_, &addr);

    VkCommandBuffer cb = slots_[size_t(slot_)].main;
    const VkDeviceSize align = std::max<VkDeviceSize>(rtAccelProps_.minAccelerationStructureScratchOffsetAlignment, 1);
    build.dstAccelerationStructure = a.handle;
    build.scratchData.deviceAddress = alignUp(bufferAddress(blasScratch_), align);
    if (a.compactQuery) vkCmdResetQueryPool(cb, a.compactQuery, 0, 1);
    // Geometry written by transfers, the host or compute (RT pose buffers: skinning / morphs) -> build.
    accelBarrier(cb, VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_HOST_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT |
                     VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
                 VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_HOST_WRITE_BIT | VK_ACCESS_SHADER_WRITE_BIT |
                     VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                 VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
                 VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR | VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR | VK_ACCESS_SHADER_READ_BIT);
    const VkAccelerationStructureBuildRangeInfoKHR* rangePtr = ranges.data();
    rt_.cmdBuild(cb, 1, &build, &rangePtr);
    accelBarrier(cb, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                 VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                 VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR);
    if (a.compactQuery)
        rt_.cmdWriteProperties(cb, 1, &a.handle, VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_KHR, a.compactQuery, 0);
    a.state = AccelState::Encoded;
    a.bytes = a.uncompactedBytes = size_t(sizes.accelerationStructureSize);
    a.scratchBytes = size_t(sizes.buildScratchSize);
    a.updateScratchBytes = size_t(sizes.updateScratchSize);
    a.primitiveCounts = counts;
    a.primitives = triangles;
    a.buildSerial = serial_;
    if(desc.initialBuildByteLimit)a.initialBuildBytes=sizes.accelerationStructureSize+scratchCharge;
    ++rtStats_.bottomLevelBuilds;
    ++rtStats_.liveBottomLevel;
    rtStats_.accelBytes += a.bytes;
    error_.clear();
    return {accels_.add(std::move(a))};
}

AccelerationStructureHandle VulkanDevice::createTopLevelAccel(const TopLevelAccelDesc& desc) {
    if (!rayTracing_ || !healthy_) { error_ = "Vulkan: device has no ray tracing"; return {}; }
    if (!desc.maxInstances || (info_.rayTracingLimits.maxInstances && desc.maxInstances > info_.rayTracingLimits.maxInstances) ||
        (desc.initialBuildByteLimit&&(desc.flags&(kAccelAllowUpdate|kAccelAllowCompaction)))||
        ((desc.flags & kAccelPreferFastTrace) && (desc.flags & kAccelPreferFastBuild))) {
        error_ = "Vulkan: invalid top-level acceleration structure description"; return {};
    }
    auto geo = vkStruct<VkAccelerationStructureGeometryKHR>(VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR);
    geo.geometryType = VK_GEOMETRY_TYPE_INSTANCES_KHR;
    geo.geometry.instances = vkStruct<VkAccelerationStructureGeometryInstancesDataKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR);
    auto build = vkStruct<VkAccelerationStructureBuildGeometryInfoKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR);
    build.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
    build.flags = buildFlags(desc.flags & ~kAccelAllowCompaction);
    build.geometryCount = 1;
    build.pGeometries = &geo;
    auto sizes = vkStruct<VkAccelerationStructureBuildSizesInfoKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR);
    const uint32_t capacity = desc.maxInstances;
    rt_.getBuildSizes(device_, VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &build, &capacity, &sizes);
    VAccel a;
    a.topLevel = true;
    a.flags = desc.flags & ~kAccelAllowCompaction;
    a.capacity = capacity;
    const VkDeviceSize align = std::max<VkDeviceSize>(rtAccelProps_.minAccelerationStructureScratchOffsetAlignment, 1);
    const VkDeviceSize scratchRaw=std::max(sizes.buildScratchSize,sizes.updateScratchSize);
    if(scratchRaw>UINT64_MAX-align)return {};
    const VkDeviceSize scratch = scratchRaw + align;
    const uint64_t ringCharge=accelRoundedBytes(uint64_t(capacity)*sizeof(PackedVkAccelInstance),4096);
    if(desc.initialBuildByteLimit&&(!ringCharge||!accelInitialBuildFits(desc.initialBuildByteLimit,sizes.accelerationStructureSize,scratch,ringCharge))){
        error_="Vulkan: TLAS initial build budget";++rtStats_.refusedBuilds;return {};
    }
    a.initialBuildByteLimit=desc.initialBuildByteLimit;
    if(desc.initialBuildByteLimit)a.initialBuildBytes=sizes.accelerationStructureSize+scratch+ringCharge;
    if (!createBufferObject(size_t(sizes.accelerationStructureSize),
                            VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                            false, a.buffer, a.alloc) ||
        !createBufferObject(size_t(scratch), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                            false, a.scratch, a.scratchAlloc)) {
        releaseAccelNative(a);
        error_ = "Vulkan: TLAS allocation failed"; return {};
    }
    auto ci = vkStruct<VkAccelerationStructureCreateInfoKHR>(VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR);
    ci.buffer = a.buffer;
    ci.size = sizes.accelerationStructureSize;
    ci.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
    if (rt_.createAccelerationStructure(device_, &ci, nullptr, &a.handle) != VK_SUCCESS) {
        releaseAccelNative(a);
        error_ = "Vulkan: vkCreateAccelerationStructureKHR (TLAS) failed"; return {};
    }
    a.bytes = a.uncompactedBytes = size_t(sizes.accelerationStructureSize);
    a.scratchBytes = size_t(scratch);
    ++rtStats_.liveTopLevel;
    rtStats_.accelBytes += a.bytes;
    rtStats_.scratchBytes += a.scratchBytes;
    error_.clear();
    return {accels_.add(std::move(a))};
}

bool VulkanDevice::buildTopLevelAccel(AccelerationStructureHandle tlas, const AccelInstance* instances,
                                      uint32_t count, bool refit) {
    if (!rayTracingReady("buildTopLevelAccel")) { ++rtStats_.refusedBuilds; return false; }
    VAccel* t = accels_.get(tlas.id);
    if (!t || !t->topLevel || count > t->capacity || (count && !instances)) {
        error_ = "Vulkan: TLAS build exceeds capacity or handle is not a TLAS";
        ++rtStats_.refusedBuilds; return false;
    }
    if(t->initialBuildByteLimit){
        if(t->initialBuildAttempted||refit||count!=t->capacity){
            error_="Vulkan: capped TLAS is single-build";++rtStats_.refusedBuilds;return false;
        }
        t->initialBuildAttempted=true;
    }
    std::vector<VkDeviceAddress> addresses(count);
    for (uint32_t i = 0; i < count; ++i) {
        const VAccel* b = validateAccelInstance(instances[i]) ? accels_.get(instances[i].blas.id) : nullptr;
        if (!b || b->topLevel || b->state == AccelState::Empty || b->state == AccelState::Failed || !b->address) {
            error_ = "Vulkan: TLAS instance references an invalid or unbuilt BLAS";
            ++rtStats_.refusedBuilds; return false;
        }
        addresses[i] = b->address;
    }
    // Refit only when legal: same instance count and BLAS storage as the previous build.
    if (refit && (!(t->flags & kAccelAllowUpdate) || !t->built || addresses != t->lastBlasAddresses)) refit = false;
    // Instance ring entry not referenced by an in-flight frame.
    const size_t bytes = std::max<size_t>(size_t(count) * sizeof(PackedVkAccelInstance), 64);
    VAccel::InstanceBuffer* ring = nullptr;
    for (auto& r : t->instanceRing)
        if (r.serial <= completed_ && r.serial != serial_) { ring = &r; break; }
    if (ring && ring->bytes < bytes) {
        VkBuffer old = ring->buffer; Allocation oldAlloc = ring->alloc;   // completed: safe now
        rtStats_.instanceBytes -= std::min(rtStats_.instanceBytes, ring->bytes);
        vkDestroyBuffer(device_, old, nullptr); memory_.release(oldAlloc);
        *ring = {};
    }
    if (!ring || !ring->buffer) {
        if (!ring) { t->instanceRing.emplace_back(); ring = &t->instanceRing.back(); }
        size_t size = 4096;
        while (size < bytes) size <<= 1;
        if (!createBufferObject(size, VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR |
                                VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT, true, ring->buffer, ring->alloc) || !ring->alloc.mapped) {
            error_ = "Vulkan: TLAS instance buffer allocation failed"; ++rtStats_.refusedBuilds; return false;
        }
        ring->bytes = size;
        rtStats_.instanceBytes += size;
    }
    ring->serial = serial_;
    auto* packed = static_cast<PackedVkAccelInstance*>(ring->alloc.mapped);
    for (uint32_t i = 0; i < count; ++i) packed[i] = packVulkanInstance(instances[i], addresses[i]);

    auto geo = vkStruct<VkAccelerationStructureGeometryKHR>(VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR);
    geo.geometryType = VK_GEOMETRY_TYPE_INSTANCES_KHR;
    geo.geometry.instances = vkStruct<VkAccelerationStructureGeometryInstancesDataKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR);
    geo.geometry.instances.arrayOfPointers = VK_FALSE;
    geo.geometry.instances.data.deviceAddress = bufferAddress(ring->buffer);
    auto build = vkStruct<VkAccelerationStructureBuildGeometryInfoKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR);
    build.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
    build.flags = buildFlags(t->flags);
    build.mode = refit ? VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR : VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
    build.srcAccelerationStructure = refit ? t->handle : VK_NULL_HANDLE;
    build.dstAccelerationStructure = t->handle;
    build.geometryCount = 1;
    build.pGeometries = &geo;
    const VkDeviceSize align = std::max<VkDeviceSize>(rtAccelProps_.minAccelerationStructureScratchOffsetAlignment, 1);
    build.scratchData.deviceAddress = alignUp(bufferAddress(t->scratch), align);
    VkAccelerationStructureBuildRangeInfoKHR range{count, 0, 0, 0};
    const VkAccelerationStructureBuildRangeInfoKHR* rangePtr = &range;
    VkCommandBuffer cb = slots_[size_t(slot_)].main;
    accelBarrier(cb, VK_PIPELINE_STAGE_HOST_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR |
                     VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                 VK_ACCESS_HOST_WRITE_BIT | VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                 VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
                 VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR | VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR | VK_ACCESS_SHADER_READ_BIT);
    rt_.cmdBuild(cb, 1, &build, &rangePtr);
    accelBarrier(cb, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                 VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                 VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR | VK_ACCESS_SHADER_READ_BIT);
    t->lastBlasAddresses = std::move(addresses);
    t->built = true;
    t->state = AccelState::Encoded;
    t->primitives = count;
    t->buildSerial = serial_;
    if (refit) ++rtStats_.topLevelRefits; else ++rtStats_.topLevelBuilds;
    error_.clear();
    return true;
}

bool VulkanDevice::refitBottomLevelAccel(AccelerationStructureHandle h, const BottomLevelAccelDesc& desc) {
    if (!rayTracingReady("refitBottomLevelAccel")) { ++rtStats_.refusedBuilds; return false; }
    VAccel* a = accels_.get(h.id);
    if (!a || a->topLevel || !(a->flags & kAccelAllowUpdate) || a->state == AccelState::Failed ||
        !validateBottomLevelAccelDesc(desc) || desc.geometryCount != a->primitiveCounts.size()) {
        error_ = "Vulkan: BLAS refit needs an updatable BLAS and a description of the same shape";
        ++rtStats_.refusedBuilds; return false;
    }
    std::vector<VkAccelerationStructureGeometryKHR> geometries;
    std::vector<VkAccelerationStructureBuildRangeInfoKHR> ranges;
    std::vector<uint32_t> counts;
    uint64_t triangles = 0;
    if (!blasGeometry(desc, geometries, ranges, counts, triangles) || counts != a->primitiveCounts) {
        if (error_.empty()) error_ = "Vulkan: BLAS refit primitive counts differ from the build";
        ++rtStats_.refusedBuilds; return false;
    }
    if (!ensureBlasScratch(std::max<size_t>(a->updateScratchBytes, 1))) { ++rtStats_.refusedBuilds; return false; }
    auto build = vkStruct<VkAccelerationStructureBuildGeometryInfoKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR);
    build.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
    build.flags = buildFlags(a->flags);
    build.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR;
    build.srcAccelerationStructure = a->handle;
    build.dstAccelerationStructure = a->handle;
    build.geometryCount = desc.geometryCount;
    build.pGeometries = geometries.data();
    const VkDeviceSize align = std::max<VkDeviceSize>(rtAccelProps_.minAccelerationStructureScratchOffsetAlignment, 1);
    build.scratchData.deviceAddress = alignUp(bufferAddress(blasScratch_), align);
    VkCommandBuffer cb = slots_[size_t(slot_)].main;
    // Vertex writes (transfer/host/compute skinning) and earlier reads of this BLAS (TLAS builds,
    // ray queries) -> in-place update.
    accelBarrier(cb, VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_HOST_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT |
                     VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
                 VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_HOST_WRITE_BIT | VK_ACCESS_SHADER_WRITE_BIT |
                     VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                 VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
                 VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR | VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR | VK_ACCESS_SHADER_READ_BIT);
    const VkAccelerationStructureBuildRangeInfoKHR* rangePtr = ranges.data();
    rt_.cmdBuild(cb, 1, &build, &rangePtr);
    accelBarrier(cb, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                 VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                 VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR);
    a->state = AccelState::Encoded;
    a->buildSerial = serial_;
    ++rtStats_.bottomLevelRefits;
    error_.clear();
    return true;
}

bool VulkanDevice::compactBottomLevelAccel(AccelerationStructureHandle h) {
    VAccel* a = accels_.get(h.id);
    if (!rayTracing_ || !a || a->topLevel || !a->compactQuery || (a->flags & kAccelAllowUpdate) ||
        a->state == AccelState::Compacted ||
        a->state == AccelState::Failed || a->buildSerial > completed_ || !recording_ || inPass_ || activeComputeId_)
        return false;
    uint64_t compacted = 0;
    if (vkGetQueryPoolResults(device_, a->compactQuery, 0, 1, sizeof compacted, &compacted, sizeof compacted,
                              VK_QUERY_RESULT_64_BIT) != VK_SUCCESS || !compacted)
        return false;
    if (compacted >= a->bytes) {   // nothing to gain: keep the original
        a->state = AccelState::Compacted;
        vkDestroyQueryPool(device_, a->compactQuery, nullptr);
        a->compactQuery = VK_NULL_HANDLE;
        return false;
    }
    VkBuffer buffer = VK_NULL_HANDLE; Allocation alloc{};
    if (!createBufferObject(size_t(compacted),
                            VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
                            false, buffer, alloc)) return false;
    auto ci = vkStruct<VkAccelerationStructureCreateInfoKHR>(VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR);
    ci.buffer = buffer;
    ci.size = compacted;
    ci.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
    VkAccelerationStructureKHR handle = VK_NULL_HANDLE;
    if (rt_.createAccelerationStructure(device_, &ci, nullptr, &handle) != VK_SUCCESS) {
        vkDestroyBuffer(device_, buffer, nullptr); memory_.release(alloc); return false;
    }
    VkCommandBuffer cb = slots_[size_t(slot_)].main;
    auto copy = vkStruct<VkCopyAccelerationStructureInfoKHR>(VK_STRUCTURE_TYPE_COPY_ACCELERATION_STRUCTURE_INFO_KHR);
    copy.src = a->handle;
    copy.dst = handle;
    copy.mode = VK_COPY_ACCELERATION_STRUCTURE_MODE_COMPACT_KHR;
    accelBarrier(cb, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                 VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR);
    rt_.cmdCopy(cb, &copy);
    accelBarrier(cb, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                 VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                 VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR);
    // The uncompacted copy may still be read by TLAS builds/queries of in-flight frames.
    VAccel old;
    old.handle = a->handle; old.buffer = a->buffer; old.alloc = a->alloc; old.compactQuery = a->compactQuery;
    deferDestroy([this, old]() mutable { releaseAccelNative(old); });
    rtStats_.accelBytes -= std::min(rtStats_.accelBytes, a->bytes);
    a->handle = handle; a->buffer = buffer; a->alloc = alloc; a->compactQuery = VK_NULL_HANDLE;
    auto addr = vkStruct<VkAccelerationStructureDeviceAddressInfoKHR>(
        VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR);
    addr.accelerationStructure = handle;
    a->address = rt_.getAccelerationStructureAddress(device_, &addr);
    a->bytes = size_t(compacted);
    a->state = AccelState::Compacted;
    a->buildSerial = serial_;
    rtStats_.accelBytes += a->bytes;
    ++rtStats_.compactions;
    return true;
}

void VulkanDevice::destroyAccel(AccelerationStructureHandle h) {
    VAccel* a = accels_.get(h.id);
    if (!a) return;
    if (computeAccel_ == h) computeAccel_ = {};
    if (a->topLevel) { if (rtStats_.liveTopLevel) --rtStats_.liveTopLevel; }
    else if (rtStats_.liveBottomLevel) --rtStats_.liveBottomLevel;
    rtStats_.accelBytes -= std::min(rtStats_.accelBytes, a->bytes);
    if (a->topLevel) {
        rtStats_.scratchBytes -= std::min(rtStats_.scratchBytes, a->scratchBytes);
        for (const auto& r : a->instanceRing) rtStats_.instanceBytes -= std::min(rtStats_.instanceBytes, r.bytes);
    }
    VAccel disposed = std::move(*a);
    accels_.remove(h.id);
    deferDestroy([this, disposed]() mutable { releaseAccelNative(disposed); });
}

bool VulkanDevice::accelInfo(AccelerationStructureHandle h, AccelStructureInfo& out) const {
    const VAccel* a = accels_.get(h.id);
    if (!a) return false;
    out.topLevel = a->topLevel;
    // Encoded work whose frame fence completed is Built (compaction keeps Compacted).
    out.state = a->state == AccelState::Encoded && a->buildSerial <= completed_ ? AccelState::Built : a->state;
    out.bytes = a->bytes;
    out.scratchBytes = a->scratchBytes;
    out.uncompactedBytes = a->uncompactedBytes;
    out.primitives = a->primitives;
    out.buildFence = a->buildSerial;
    out.initialBuildBytes=a->initialBuildBytes;
    return true;
}

uint64_t VulkanDevice::bufferDeviceAddress(BufferHandle buffer) {
    // Only ray tracing devices create buffers with SHADER_DEVICE_ADDRESS usage.
    if (!rayTracing_ || !rt_.getBufferDeviceAddress) return 0;
    const VBuffer* b = buffers_.get(buffer.id);
    if (!b || b->versions.empty() ||
        !(b->type == BufferType::Vertex || b->type == BufferType::Index || b->type == BufferType::Storage)) return 0;
    const VkBuffer native = resolveBuffer(buffer.id, serial_);
    return native ? uint64_t(bufferAddress(native)) : 0;
}

bool VulkanDevice::bindComputeAccel(int slot, AccelerationStructureHandle tlas) {
    const VCompute* compute = computes_.get(activeComputeId_);
    const VAccel* a = accels_.get(tlas.id);
    if (!compute || !compute->rayQuery || slot != 0 || !a || !a->topLevel || !a->built) {
        computeStateValid_ = false;
        error_ = "Vulkan: bindComputeAccel needs an active ray-query compute and a built TLAS (slot 0)";
        return false;
    }
    computeAccel_ = tlas;
    return true;
}

} // namespace aiverse::gfx::vk
