// Metal ray tracing for GfxMetal.mm (Objective-C++, ARC): primitive (BLAS) and instance (TLAS)
// acceleration structures, compaction, refit and the compute binding. Contract:
// engine/gfx/RayTracing.h. Included only by GfxMetal.mm (inside namespace aiverse::gfx).
//
// NOT COMPILED ON LINUX: verify on a Mac (see docs/handoffs/rt-accel-2026-11-29.md).
//
// Capability: [MTLDevice supportsRaytracing] (macOS 11 / iOS 14). Hardware traversal:
// MTLGPUFamilyApple9 (M3 / A17 Pro and later); M1/M2/AMD Macs trace in software (still usable).
// TLAS instances use MTLAccelerationStructureInstanceDescriptorTypeUserID (macOS 12 / iOS 15):
// userID = AccelInstance::userId (RtInstanceTable row), mask = AccelInstance::mask.
//
// Encoding: every build / compaction / refit gets its own MTLAccelerationStructureCommandEncoder
// on the frame command buffer, ended immediately. Encoders of one command buffer run in order
// and all resources here are hazard-tracked (device-created, default tracking), so a BLAS build
// is visible to the TLAS build and a TLAS build to the compute encoder that reads it.
// Scratch: one private buffer per BLAS build (kept until its frame completed); TLAS keep their
// own scratch. Released objects are retained until the GPU completed the frame that used them.
#pragma once

struct MTAccel {
    id<MTLAccelerationStructure> as = nil;
    bool topLevel = false;
    AccelState state = AccelState::Empty;
    uint32_t flags = 0;
    size_t bytes = 0, uncompactedBytes = 0, scratchBytes = 0;
    uint64_t primitives = 0;
    uint64_t buildFrame = 0;
    uint64_t initialBuildByteLimit = 0, initialBuildBytes = 0;
    bool initialBuildAttempted = false;
    id<MTLBuffer> compactedSize = nil;     // shared uint32 written after the build
    // TLAS
    uint32_t capacity = 0;
    id<MTLBuffer> scratch = nil;
    struct InstanceBuffer { id<MTLBuffer> buffer = nil; uint64_t frame = 0; };
    std::vector<InstanceBuffer> instanceRing;
    NSArray<id<MTLAccelerationStructure>>* lastBlas = nil;   // refit only with the identical list
    std::vector<uint32_t> lastBlasIds;
    MTLInstanceAccelerationStructureDescriptor* lastDescriptor = nil;
    bool built = false;
};

class MetalRayTracing {
public:
    using BufferResolver = std::function<id<MTLBuffer>(BufferHandle, size_t& size, bool& immutable)>;

    void init(id<MTLDevice> device, DeviceInfo& info) {
        device_ = device;
        info.rayTracing = false;
        info.rayTracingHardware = false;
        info.rayTracingLimits = {};
        if (@available(macOS 12.0, iOS 15.0, *)) {
            if (![device supportsRaytracing]) return;
            supported_ = true;
            // MTLGPUFamilyApple9 == 1009 (SDK macOS 14 / iOS 17); numeric so older SDKs build.
            hardware_ = [device supportsFamily:(MTLGPUFamily)1009];
            info.rayTracing = true;
            info.rayTracingHardware = hardware_;
            info.rayTracingLimits.maxInstances = uint64_t(1) << 24;   // userID / instance index budget
            info.rayTracingLimits.compaction = true;
            info.rayTracingLimits.refit = true;
            std::fprintf(stderr, "[gfx] Metal ray tracing: %s (%s)\n", device.name.UTF8String,
                         hardware_ ? "hardware, Apple9+" : "software traversal");
        }
    }
    bool supported() const { return supported_; }
    const RayTracingStats& stats() const { return stats_; }

    // Drop retained objects whose frame completed.
    void collect(uint64_t completedFrame) {
        size_t keep = 0;
        for (size_t i = 0; i < retired_.size(); ++i) {
            if (retired_[i].frame <= completedFrame) continue;
            if (keep != i) retired_[keep] = std::move(retired_[i]);
            ++keep;
        }
        retired_.resize(keep);
    }
    void shutdown() { retired_.clear(); accels_ = Pool<MTAccel>{}; }

    // Primitive descriptor for a build or refit (nil + error when a geometry is unusable).
    MTLPrimitiveAccelerationStructureDescriptor* primitiveDescriptor(const BottomLevelAccelDesc& desc,
            const BufferResolver& resolve, uint64_t& triangles, std::string& error) {
            NSMutableArray<MTLAccelerationStructureGeometryDescriptor*>* geometries = [NSMutableArray array];
            triangles = 0;
            for (uint32_t i = 0; i < desc.geometryCount; ++i) {
                const auto& g = desc.geometries[i];
                size_t vSize = 0, iSize = 0; bool vImm = false, iImm = false;
                id<MTLBuffer> vb = resolve(g.vertexBuffer, vSize, vImm);
                id<MTLBuffer> ib = resolve(g.indexBuffer, iSize, iImm);
                const uint64_t indexSize = g.indexType == IndexType::UInt16 ? 2 : 4;
                if (!vb || !ib || !vImm || !iImm ||
                    g.vertexOffset + uint64_t(g.vertexCount - 1) * g.vertexStride + 12 > vSize ||
                    g.indexOffset + uint64_t(g.indexCount) * indexSize > iSize) {
                    error = "Metal: BLAS geometry needs in-range vertex/index buffers";
                    return nil;
                }
                MTLAccelerationStructureTriangleGeometryDescriptor* tri =
                    [MTLAccelerationStructureTriangleGeometryDescriptor descriptor];
                tri.vertexBuffer = vb;
                tri.vertexBufferOffset = NSUInteger(g.vertexOffset);
                tri.vertexStride = g.vertexStride;                      // packed float3 positions
                tri.indexBuffer = ib;
                tri.indexBufferOffset = NSUInteger(g.indexOffset);
                tri.indexType = g.indexType == IndexType::UInt16 ? MTLIndexTypeUInt16 : MTLIndexTypeUInt32;
                tri.triangleCount = g.indexCount / 3;
                tri.opaque = g.opaque;
                tri.allowDuplicateIntersectionFunctionInvocation = g.opaque;
                [geometries addObject:tri];
                triangles += g.indexCount / 3;
            }
            MTLPrimitiveAccelerationStructureDescriptor* d = [MTLPrimitiveAccelerationStructureDescriptor descriptor];
            d.geometryDescriptors = geometries;
            d.usage = usage(desc.flags);
            return d;
    }

    AccelerationStructureHandle createBottomLevel(id<MTLCommandBuffer> cmd, uint64_t frame,
                                                  const BottomLevelAccelDesc& desc, const BufferResolver& resolve,
                                                  std::string& error) {
        if (@available(macOS 12.0, iOS 15.0, *)) {
            if (!supported_ || !cmd || !validateBottomLevelAccelDesc(desc)) {
                error = "Metal: invalid BLAS description or no frame"; ++stats_.refusedBuilds; return {};
            }
            uint64_t triangles = 0;
            MTLPrimitiveAccelerationStructureDescriptor* d = primitiveDescriptor(desc, resolve, triangles, error);
            if (!d) { ++stats_.refusedBuilds; return {}; }
            const MTLAccelerationStructureSizes sizes = [device_ accelerationStructureSizesWithDescriptor:d];
            const uint64_t scratchCharge=std::max<NSUInteger>(sizes.buildScratchBufferSize,16);
            if(desc.initialBuildByteLimit&&!accelInitialBuildFits(desc.initialBuildByteLimit,sizes.accelerationStructureSize,scratchCharge)){
                error="Metal: BLAS initial build budget";++stats_.refusedBuilds;return {};
            }
            id<MTLAccelerationStructure> as = [device_ newAccelerationStructureWithSize:sizes.accelerationStructureSize];
            id<MTLBuffer> scratch = [device_ newBufferWithLength:std::max<NSUInteger>(sizes.buildScratchBufferSize, 16)
                                                         options:MTLResourceStorageModePrivate];
            if (!as || !scratch) { error = "Metal: BLAS allocation failed"; ++stats_.refusedBuilds; return {}; }
            if (desc.label) as.label = [NSString stringWithUTF8String:desc.label];
            id<MTLAccelerationStructureCommandEncoder> enc = [cmd accelerationStructureCommandEncoder];
            [enc buildAccelerationStructure:as descriptor:d scratchBuffer:scratch scratchBufferOffset:0];
            [enc endEncoding];
            MTAccel a;
            a.as = as;
            a.flags = desc.flags;
            if (desc.flags & kAccelAllowCompaction) {
                a.compactedSize = [device_ newBufferWithLength:sizeof(uint32_t) options:MTLResourceStorageModeShared];
                if (a.compactedSize) {
                    *static_cast<uint32_t*>(a.compactedSize.contents) = 0;
                    id<MTLAccelerationStructureCommandEncoder> q = [cmd accelerationStructureCommandEncoder];
                    [q writeCompactedAccelerationStructureSize:as toBuffer:a.compactedSize offset:0];
                    [q endEncoding];
                }
            }
            retire(scratch, frame);
            a.state = AccelState::Encoded;
            a.bytes = a.uncompactedBytes = size_t(as.size);
            a.scratchBytes = size_t(sizes.buildScratchBufferSize);
            a.primitives = triangles;
            a.buildFrame = frame;
            if(desc.initialBuildByteLimit)a.initialBuildBytes=uint64_t(sizes.accelerationStructureSize)+scratchCharge;
            ++stats_.bottomLevelBuilds; ++stats_.liveBottomLevel;
            stats_.accelBytes += a.bytes;
            return {accels_.add(std::move(a))};
        }
        error = "Metal: ray tracing needs macOS 12 / iOS 15"; return {};
    }

    bool refitBottomLevel(id<MTLCommandBuffer> cmd, uint64_t frame, AccelerationStructureHandle h,
                          const BottomLevelAccelDesc& desc, const BufferResolver& resolve, std::string& error) {
        MTAccel* a = accels_.get(h.id);
        if (!supported_ || !cmd || !a || a->topLevel || !a->as || !(a->flags & kAccelAllowUpdate) ||
            !validateBottomLevelAccelDesc(desc)) {
            error = "Metal: BLAS refit needs an updatable BLAS"; ++stats_.refusedBuilds; return false;
        }
        uint64_t triangles = 0;
        MTLPrimitiveAccelerationStructureDescriptor* d = primitiveDescriptor(desc, resolve, triangles, error);
        if (!d || triangles != a->primitives) {
            if (d) error = "Metal: BLAS refit triangle count differs from the build";
            ++stats_.refusedBuilds; return false;
        }
        const MTLAccelerationStructureSizes sizes = [device_ accelerationStructureSizesWithDescriptor:d];
        id<MTLBuffer> scratch = [device_ newBufferWithLength:std::max<NSUInteger>(sizes.refitScratchBufferSize, 16)
                                                     options:MTLResourceStorageModePrivate];
        if (!scratch) { error = "Metal: BLAS refit scratch allocation failed"; ++stats_.refusedBuilds; return false; }
        id<MTLAccelerationStructureCommandEncoder> enc = [cmd accelerationStructureCommandEncoder];
        [enc refitAccelerationStructure:a->as descriptor:d destination:nil scratchBuffer:scratch scratchBufferOffset:0];
        [enc endEncoding];
        retire(scratch, frame);
        a->state = AccelState::Encoded;
        a->buildFrame = frame;
        ++stats_.bottomLevelRefits;
        return true;
    }

    AccelerationStructureHandle createTopLevel(const TopLevelAccelDesc& desc, std::string& error) {
        if (!supported_ || !desc.maxInstances ||
            (desc.initialBuildByteLimit&&(desc.flags&(kAccelAllowUpdate|kAccelAllowCompaction)))||
            ((desc.flags & kAccelPreferFastTrace) && (desc.flags & kAccelPreferFastBuild))) {
            error = "Metal: invalid TLAS description"; return {};
        }
        MTAccel a;   // storage is allocated at the first build (sizes depend on the BLAS list)
        a.topLevel = true;
        a.flags = desc.flags & ~kAccelAllowCompaction;
        a.capacity = desc.maxInstances;
        a.initialBuildByteLimit=desc.initialBuildByteLimit;
        ++stats_.liveTopLevel;
        return {accels_.add(std::move(a))};
    }

    bool buildTopLevel(id<MTLCommandBuffer> cmd, uint64_t frame, uint64_t completedFrame,
                       AccelerationStructureHandle h, const AccelInstance* instances, uint32_t count,
                       bool refit, std::string& error) {
        if (@available(macOS 12.0, iOS 15.0, *)) {
            MTAccel* t = accels_.get(h.id);
            if (!supported_ || !cmd || !t || !t->topLevel || count > t->capacity || (count && !instances)) {
                error = "Metal: TLAS build exceeds capacity or handle is not a TLAS";
                ++stats_.refusedBuilds; return false;
            }
            if(t->initialBuildByteLimit){
                if(t->initialBuildAttempted||refit||count!=t->capacity){
                    error="Metal: capped TLAS is single-build";++stats_.refusedBuilds;return false;
                }
                t->initialBuildAttempted=true;
            }
            // Distinct BLAS in first-use order; instances index into this array.
            NSMutableArray<id<MTLAccelerationStructure>>* blasList = [NSMutableArray array];
            std::vector<uint32_t> blasIds, slotOf(count);
            for (uint32_t i = 0; i < count; ++i) {
                const MTAccel* b = validateAccelInstance(instances[i]) ? accels_.get(instances[i].blas.id) : nullptr;
                if (!b || b->topLevel || !b->as || b->state == AccelState::Empty || b->state == AccelState::Failed) {
                    error = "Metal: TLAS instance references an invalid or unbuilt BLAS";
                    ++stats_.refusedBuilds; return false;
                }
                const uint32_t id = instances[i].blas.id;
                uint32_t slot = 0;
                while (slot < blasIds.size() && blasIds[slot] != id) ++slot;
                if (slot == blasIds.size()) { blasIds.push_back(id); [blasList addObject:b->as]; }
                slotOf[i] = slot;
            }
            bool sameBlas = t->built && t->lastBlas && blasIds == t->lastBlasIds &&
                            [t->lastBlas isEqualToArray:blasList];
            if (refit && (!(t->flags & kAccelAllowUpdate) || !sameBlas || t->primitives != count)) refit = false;
            // Instance descriptors: ring of shared buffers not referenced by an in-flight frame.
            const size_t bytes = std::max<size_t>(size_t(count) * sizeof(PackedMetalAccelInstance), 68);
            const uint64_t ringCharge=accelRoundedBytes(bytes,4096);
            if(t->initialBuildByteLimit&&(!ringCharge||ringCharge>=t->initialBuildByteLimit)){
                error="Metal: TLAS instance budget";++stats_.refusedBuilds;return false;
            }
            MTAccel::InstanceBuffer* ring = nullptr;
            for (auto& r : t->instanceRing)
                if (r.frame <= completedFrame && r.frame != frame) { ring = &r; break; }
            if (ring && ring->buffer && ring->buffer.length < bytes) {
                stats_.instanceBytes -= std::min<size_t>(stats_.instanceBytes, ring->buffer.length);
                ring->buffer = nil;
            }
            if (!ring) { t->instanceRing.emplace_back(); ring = &t->instanceRing.back(); }
            if (!ring->buffer) {
                size_t size = 4096;
                while (size < bytes) size <<= 1;
                ring->buffer = [device_ newBufferWithLength:size options:MTLResourceStorageModeShared];
                if (!ring->buffer) { error = "Metal: TLAS instance buffer allocation failed"; ++stats_.refusedBuilds; return false; }
                stats_.instanceBytes += size;
            }
            ring->frame = frame;
            auto* packed = static_cast<PackedMetalAccelInstance*>(ring->buffer.contents);
            for (uint32_t i = 0; i < count; ++i) packed[i] = packMetalInstance(instances[i], slotOf[i]);

            MTLInstanceAccelerationStructureDescriptor* d = [MTLInstanceAccelerationStructureDescriptor descriptor];
            d.instancedAccelerationStructures = blasList;
            d.instanceCount = count;
            d.instanceDescriptorBuffer = ring->buffer;
            d.instanceDescriptorBufferOffset = 0;
            d.instanceDescriptorStride = sizeof(PackedMetalAccelInstance);
            d.instanceDescriptorType = MTLAccelerationStructureInstanceDescriptorTypeUserID;
            d.usage = usage(t->flags);
            const MTLAccelerationStructureSizes sizes = [device_ accelerationStructureSizesWithDescriptor:d];
            const uint64_t scratchCharge=std::max<NSUInteger>(std::max(sizes.buildScratchBufferSize,sizes.refitScratchBufferSize),16);
            if(t->initialBuildByteLimit&&!accelInitialBuildFits(t->initialBuildByteLimit,sizes.accelerationStructureSize,scratchCharge,ringCharge)){
                error="Metal: TLAS initial build budget";++stats_.refusedBuilds;return false;
            }
            if (!t->as || t->as.size < sizes.accelerationStructureSize) {
                refit = false;
                if (t->as) { retire(t->as, frame); stats_.accelBytes -= std::min(stats_.accelBytes, t->bytes); }
                t->as = [device_ newAccelerationStructureWithSize:sizes.accelerationStructureSize];
                if (!t->as) { error = "Metal: TLAS allocation failed"; ++stats_.refusedBuilds; t->built = false; return false; }
                t->bytes = t->uncompactedBytes = size_t(t->as.size);
                stats_.accelBytes += t->bytes;
            }
            const NSUInteger scratchNeed = std::max<NSUInteger>(std::max(sizes.buildScratchBufferSize, sizes.refitScratchBufferSize), 16);
            if (!t->scratch || t->scratch.length < scratchNeed) {
                if (t->scratch) { retire(t->scratch, frame); stats_.scratchBytes -= std::min<size_t>(stats_.scratchBytes, t->scratch.length); }
                t->scratch = [device_ newBufferWithLength:scratchNeed options:MTLResourceStorageModePrivate];
                if (!t->scratch) { error = "Metal: TLAS scratch allocation failed"; ++stats_.refusedBuilds; return false; }
                t->scratchBytes = scratchNeed;
                stats_.scratchBytes += scratchNeed;
            }
            id<MTLAccelerationStructureCommandEncoder> enc = [cmd accelerationStructureCommandEncoder];
            if (refit)
                [enc refitAccelerationStructure:t->as descriptor:d destination:nil scratchBuffer:t->scratch scratchBufferOffset:0];
            else
                [enc buildAccelerationStructure:t->as descriptor:d scratchBuffer:t->scratch scratchBufferOffset:0];
            [enc endEncoding];
            t->lastBlas = blasList;
            t->lastBlasIds = std::move(blasIds);
            t->lastDescriptor = d;
            t->built = true;
            t->state = AccelState::Encoded;
            t->primitives = count;
            t->buildFrame = frame;
            if(t->initialBuildByteLimit)t->initialBuildBytes=uint64_t(sizes.accelerationStructureSize)+scratchCharge+ringCharge;
            if (refit) ++stats_.topLevelRefits; else ++stats_.topLevelBuilds;
            return true;
        }
        error = "Metal: ray tracing needs macOS 12 / iOS 15"; return false;
    }

    bool compact(id<MTLCommandBuffer> cmd, uint64_t frame, uint64_t completedFrame, AccelerationStructureHandle h) {
        if (@available(macOS 12.0, iOS 15.0, *)) {
            MTAccel* a = accels_.get(h.id);
            if (!supported_ || !cmd || !a || a->topLevel || !a->compactedSize || (a->flags & kAccelAllowUpdate) ||
                a->state == AccelState::Compacted ||
                a->state == AccelState::Failed || a->buildFrame > completedFrame) return false;
            const uint32_t compacted = *static_cast<const uint32_t*>(a->compactedSize.contents);
            if (!compacted) return false;
            if (compacted >= a->bytes) { a->state = AccelState::Compacted; a->compactedSize = nil; return false; }
            id<MTLAccelerationStructure> dst = [device_ newAccelerationStructureWithSize:compacted];
            if (!dst) return false;
            id<MTLAccelerationStructureCommandEncoder> enc = [cmd accelerationStructureCommandEncoder];
            [enc copyAndCompactAccelerationStructure:a->as toAccelerationStructure:dst];
            [enc endEncoding];
            retire(a->as, frame);   // in-flight TLAS builds/queries may still read the original
            stats_.accelBytes -= std::min(stats_.accelBytes, a->bytes);
            a->as = dst;
            a->bytes = size_t(dst.size);
            a->compactedSize = nil;
            a->state = AccelState::Compacted;
            a->buildFrame = frame;
            stats_.accelBytes += a->bytes;
            ++stats_.compactions;
            return true;
        }
        return false;
    }

    void destroy(AccelerationStructureHandle h, uint64_t frame) {
        MTAccel* a = accels_.get(h.id);
        if (!a) return;
        if (a->topLevel) { if (stats_.liveTopLevel) --stats_.liveTopLevel; }
        else if (stats_.liveBottomLevel) --stats_.liveBottomLevel;
        stats_.accelBytes -= std::min(stats_.accelBytes, a->bytes);
        if (a->as) retire(a->as, frame);
        if (a->scratch) { retire(a->scratch, frame); stats_.scratchBytes -= std::min<size_t>(stats_.scratchBytes, a->scratch.length); }
        for (auto& r : a->instanceRing)
            if (r.buffer) { retire(r.buffer, frame); stats_.instanceBytes -= std::min<size_t>(stats_.instanceBytes, r.buffer.length); }
        accels_.remove(h.id);
    }

    bool info(AccelerationStructureHandle h, uint64_t completedFrame, AccelStructureInfo& out) const {
        const MTAccel* a = accels_.get(h.id);
        if (!a) return false;
        out.topLevel = a->topLevel;
        out.state = a->state == AccelState::Encoded && a->buildFrame <= completedFrame ? AccelState::Built : a->state;
        out.bytes = a->bytes;
        out.scratchBytes = a->scratchBytes;
        out.uncompactedBytes = a->uncompactedBytes;
        out.primitives = a->primitives;
        out.buildFence = a->buildFrame;
        out.initialBuildBytes=a->initialBuildBytes;
        return true;
    }

    // [[buffer(10 + slot)]] = TLAS; every BLAS it instances is made resident for the dispatch.
    bool bind(id<MTLComputeCommandEncoder> compute, int slot, AccelerationStructureHandle h) {
        if (@available(macOS 12.0, iOS 15.0, *)) {
            const MTAccel* t = accels_.get(h.id);
            if (!supported_ || !compute || slot < 0 || slot > 3 || !t || !t->topLevel || !t->built || !t->as) return false;
            [compute setAccelerationStructure:t->as atBufferIndex:NSUInteger(10 + slot)];
            for (id<MTLAccelerationStructure> blas in t->lastBlas) [compute useResource:blas usage:MTLResourceUsageRead];
            return true;
        }
        return false;
    }

private:
    static MTLAccelerationStructureUsage usage(uint32_t flags) {   // macOS 11 / iOS 14 (deployment floor)
        MTLAccelerationStructureUsage u = MTLAccelerationStructureUsageNone;
        if (flags & kAccelAllowUpdate) u |= MTLAccelerationStructureUsageRefit;
        if (flags & kAccelPreferFastBuild) u |= MTLAccelerationStructureUsagePreferFastBuild;
        return u;
    }
    void retire(id<MTLResource> object, uint64_t frame) { if (object) retired_.push_back({object, frame}); }
    struct Retired { id<MTLResource> object; uint64_t frame; };
    id<MTLDevice> device_ = nil;
    bool supported_ = false, hardware_ = false;
    Pool<MTAccel> accels_;
    std::vector<Retired> retired_;
    RayTracingStats stats_{};
};
