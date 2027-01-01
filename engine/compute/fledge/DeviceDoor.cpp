#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/Pipeline.h"
#include <bit>
#include <cstring>

namespace nemi::gfx {

struct DeviceDoor::More {
    const int64_t* row;
    const void* data;
    int64_t bytes;
    const char* text[6];
};

// What a read of the GPU gave; the callback that brings it may come after the door is gone.
struct DeviceDoor::Reading {
    bool here = false;
    int width = 0, height = 0, format = 0;
    int64_t frame = 0;
    std::vector<uint8_t> bytes;

    void set(std::vector<uint8_t> b, int w = 0, int h = 0, int f = 0, uint64_t n = 0) {
        bytes = std::move(b);
        width = w;
        height = h;
        format = f;
        frame = int64_t(n);
        here = true;
    }
};

struct DeviceDoor::Asked {
    Device::ShaderJob shader;
    Device::PipelineJob pipeline;
};

namespace {

// The constants of the .fdg files, in their order.
enum Op {
    CREATE_BUFFER, UPDATE_BUFFER, UPDATE_SHARED, UPDATE_STORAGE, COPY_STORAGE, DESTROY_BUFFER, BUFFER_INFO, BUFFER_STATS, BUFFER_ADDRESS,
    CREATE_KERNEL, CREATE_COMPUTE, DESTROY_COMPUTE, BEGIN_COMPUTE, COMPUTE_BUFFER, COMPUTE_GEOMETRY, COMPUTE_TEXTURE, COMPUTE_IMAGE,
    COMPUTE_UNIFORMS, DISPATCH, DISPATCH_INDIRECT, END_COMPUTE, READABLE, USE_BUFFERS, READ_NOW, READ_BUFFER, READ_TEXTURE, READ_COLOR,
    READ_DEPTH, READ_PIXEL, READ_DEPTH_PIXEL, READ_CAPTURE, CAPTURE_FRAME, READ_SIZE, READ_TAKE, BEGIN_FRAME, BEGIN_OFFSCREEN, END_FRAME,
    STATE, CAN, FACT, NAME, LAST_ERROR, WAIT, BEGIN_RETIREMENT, RETIREMENT, END_RETIREMENT, TIME_FRAME, BEGIN_SCOPE, END_SCOPE,
    TAKE_TIMES, SWITCH,
    CREATE_TEXTURE = 64, UPDATE_TEXTURE, DESTROY_TEXTURE, TEXTURE_INFO, COPY_TO_TEXTURE, COPY_COLOR, COPY_BOTH, CREATE_VIEW, DESTROY_VIEW,
    CREATE_SAMPLER, DESTROY_SAMPLER, CREATE_SHADER, SHADER_LATER, DESTROY_SHADER, CREATE_PIPELINE, PIPELINE_LATER, POLL, DESTROY_PIPELINE,
    WARM, BUILD_STATS, PRELUDE, BEGIN_PASS, BEGIN_TARGETS, END_PASS, VIEWPORT, SCISSOR, SET_PIPELINE, SET_VERTICES, SET_INDICES,
    SET_TEXTURE, SET_VIEW, SET_UNIFORMS, DRAW, DRAW_INDEXED, DRAW_CHECKED, DRAW_INDIRECT, DRAW_GPU, DRAW_MESH, DRAW_COUNTS, PUSH_GROUP,
    POP_GROUP, ICB_PREPARE, ICB_FINISH, ICB_RUN, ICB_BYTES,
    CREATE_BOTTOM = 128, CREATE_TOP, BUILD_TOP, REFIT_BOTTOM, COMPACT_BOTTOM, DESTROY_ACCEL, ACCEL_INFO, RAY_STATS, BIND_ACCEL,
    CREATE_TABLE, WRITE_TABLE, DESTROY_TABLE, BIND_TABLE,
    TIMELINE = 160, PASS_LABEL, TAKE_FRAME, TAKE_PASS, PASS_NAME, MODEL_COUNTERS, SAMPLE_MODEL, TAKE_MODEL, TEXTURES, NATIVE, NATIVE_IMAGE,
    NATIVE_BARRIER
};

int low(int64_t v) { return int(uint32_t(v)); }
int high(int64_t v) { return int(v >> 32); }
float number(int64_t bits) { return std::bit_cast<float>(uint32_t(bits)); }
int64_t nanoseconds(double ms) { return int64_t(ms * 1e6 + 0.5); }
int64_t address(const void* p) { return reinterpret_cast<intptr_t>(p); }
const void* pointer(int64_t v) { return reinterpret_cast<const void*>(intptr_t(v)); }
const char* or_null(const char* s) { return s && *s ? s : nullptr; }
template<class H> H handle(int64_t id) { return H{uint32_t(id)}; }
BufferHandle buffer(int64_t id) { return handle<BufferHandle>(id); }
TextureHandle texture(int64_t id) { return handle<TextureHandle>(id); }

// An answer of numbers.
template<class... T> int64_t give(const void* to, T... values) {
    const int64_t row[] = {int64_t(values)...};
    std::memcpy(const_cast<void*>(to), row, sizeof row);
    return 1;
}
template<class T> bool pop(std::vector<T>& from, T& out) {
    if (from.empty()) return false;
    out = std::move(from.front());
    from.erase(from.begin());
    return true;
}

ShaderDesc shaderDesc(const int64_t* r, const char* const* text) {
    ShaderDesc d;
    d.label = text[0];
    d.glslVertex = or_null(text[1]);
    d.glslFragment = or_null(text[2]);
    d.msl = or_null(text[3]);
    d.hlsl9 = or_null(text[4]);
    d.hlsl11 = or_null(text[5]);
    d.textureSlots = int(r[0]);
    d.uniformSlots = int(r[1]);
    d.linearTarget = r[2];
    d.requireLinkedProgram = r[3];
    d.cpu = CpuShader(r[4]);
    return d;
}

PipelineDesc pipelineDesc(const int64_t* r, const char* label) {
    PipelineDesc d;
    d.shader = handle<ShaderHandle>(r[0]);
    d.stride = uint32_t(r[1]);
    d.primitive = Primitive(r[2]);
    d.indexType = IndexType(r[3]);
    d.cull = CullMode(r[4]);
    d.blend = BlendMode(r[5]);
    d.depthTest = r[6];
    d.depthWrite = r[7];
    d.colorWrite = r[8];
    d.depthOnly = r[9];
    d.depthEqualOnly = r[10];
    d.depthAlwaysWrite = r[11];
    d.vertexPerInstance = r[12];
    d.depthBiasConstant = number(r[13]);
    d.depthBiasSlope = number(r[14]);
    d.sampleCount = int(r[15]);
    d.colorAttachmentCount = int(r[16]);
    d.attrCount = int(r[17]);
    d.label = label;
    const int64_t* at = r + 18;
    for (int i = 0; i < d.colorAttachmentCount; ++i) (i ? d.additionalColorFormats[i - 1] : d.colorFormat) = PixelFormat(*at++);
    for (int i = 0; i < d.attrCount; ++i, at += 3) d.attrs[i] = {uint32_t(at[0]), VertexFormat(at[1]), uint32_t(at[2])};
    return d;
}

RenderTargetAttachment attachment(const int64_t* r) {
    RenderTargetAttachment a;
    a.texture = texture(r[0]);
    a.mipLevel = low(r[1]);
    a.arrayLayer = high(r[1]);
    a.clear = r[2];
    a.clearColor[0] = number(r[3]);
    a.clearColor[1] = number(r[3] >> 32);
    a.clearColor[2] = number(r[4]);
    a.clearColor[3] = number(r[4] >> 32);
    a.resolveTexture = texture(r[5]);
    a.resolveMipLevel = low(r[6]);
    a.resolveArrayLayer = high(r[6]);
    return a;
}

struct Bottom {
    std::vector<AccelTriangleGeometry> list;
    BottomLevelAccelDesc desc;

    explicit Bottom(const int64_t* r, const char* label = nullptr) : list(size_t(r[0])) {
        desc.geometries = list.data();
        desc.geometryCount = uint32_t(r[0]);
        desc.flags = uint32_t(r[1]);
        desc.initialBuildByteLimit = uint64_t(r[2]);
        desc.label = label;
        r += 3;
        for (auto& g : list) {
            g.vertexBuffer = buffer(uint32_t(low(r[0])));
            g.indexBuffer = buffer(uint32_t(high(r[0])));
            g.vertexOffset = uint64_t(r[1]);
            g.vertexCount = uint32_t(r[2]);
            g.indexOffset = uint64_t(r[3]);
            g.indexCount = uint32_t(r[4]);
            g.vertexStride = uint32_t(low(r[5]));
            g.indexType = IndexType(high(r[5]));
            g.opaque = r[6];
            r += 7;
        }
    }
};

// Words of gpu_rays.MATERIAL_WORDS for each draw.
struct Materials {
    static constexpr size_t kWords = 56;
    const uint32_t* w;
    template<size_t N> void textures(std::array<TextureHandle, N>& to, size_t at) const {
        for (size_t i = 0; i < N; ++i) to[i] = {w[at + i]};
    }
    template<class M> void rest(M& m, std::array<TextureHandle, 6>& pictures, std::array<float, 36>& numbers) const {
        textures(pictures, 9);
        std::memcpy(numbers.data(), w + 15, sizeof numbers);
        m.graphTextureCount = w[51];
        textures(m.graphTextures, 52);
    }
};

uint32_t prepareIcb(Device& d, const int64_t* r, const uint32_t* words, const void* instances, size_t bytes) {
    const BufferHandle arguments = buffer(r[0]), vertices = buffer(r[1]), indices = buffer(r[2]);
    const auto count = uint32_t(r[3]);
    const uint32_t* material = words + count;
    if (r[4] == 0) return d.prepareGpuEncodedIndexedIcb(arguments, vertices, indices, words, count, instances, bytes);
    if (r[4] == 1) {
        std::vector<GpuIcbVirtualMaterial> list(count);
        for (auto& m : list) {
            m.physicalAtlas = {material[0]};
            m.pageTable = {material[1]};
            m.alphaCoverage = {material[2]};
            std::memcpy(m.params, material + 3, sizeof m.params);
            m.hasVirtualTexture = material[7];
            m.hasPbr = material[8];
            Materials{material}.rest(m, m.pbrTextures, m.pbrU2);
            material += Materials::kWords;
        }
        return d.prepareGpuEncodedIndexedIcbWithVirtualMaterials(arguments, vertices, indices, words, count, instances, bytes, list.data());
    }
    std::vector<GpuIcbPbrMaterial> list(count);
    for (auto& m : list) {
        Materials{material}.rest(m, m.textures, m.u2);
        material += Materials::kWords;
    }
    return d.prepareGpuEncodedIndexedIcbWithPbrMaterials(arguments, vertices, indices, words, count, instances, bytes, list.data());
}

} // namespace

DeviceDoor::DeviceDoor(Device& device) : c_{&enter, device.commandList(), this}, device_(device) {
    static int64_t none[8 + 3 * 256 + 128];   // for a device without a list: it takes no command
    if (!c_.list) c_.list = none;
}
DeviceDoor::~DeviceDoor() = default;

// What a frame asks for most is here, the rest in functions of its own: this one keeps next to nothing on the stack. Nothing may be thrown
// into the Fledge code that called.
int64_t DeviceDoor::enter(C* c, int32_t op, int64_t a, int64_t b, const More* m) {
    Device& d = c->self->device_;
    try {
        switch (Op(op)) {
            case SET_UNIFORMS: return d.setUniforms(low(a), pointer(b), uint32_t(high(a))), 1;
            case SET_TEXTURE: return d.setTexture(int(a), texture(b)), 1;
            case SET_VERTICES: return d.setVertexBuffer(buffer(a), size_t(b)), 1;
            case SET_INDICES: return d.setIndexBuffer(buffer(a), size_t(b)), 1;
            case SET_PIPELINE:
                if (b) return d.setPipelineChecked(handle<PipelineHandle>(a));
                return d.setPipeline(handle<PipelineHandle>(a)), 1;
            case SET_VIEW: return d.bindTextureView(int(a), handle<TextureViewHandle>(uint32_t(low(b))), handle<SamplerHandle>(uint32_t(high(b))));
            case DRAW: return d.draw(uint32_t(a), uint32_t(b)), 1;
            case DRAW_INDEXED:
                if (m) d.drawIndexedCanonical(uint32_t(low(a)), uint32_t(low(m->row[0])), high(m->row[0]), uint32_t(high(a)));
                else d.drawIndexed(uint32_t(low(a)), uint32_t(low(b)), high(b), uint32_t(high(a)));
                return 1;
            case DRAW_CHECKED: return d.drawIndexedChecked(uint32_t(low(a)), uint32_t(low(b)), high(b), uint32_t(high(a)), m->row[0] != 0);
            case UPDATE_BUFFER: return d.updateBuffer(buffer(a), m->data, size_t(m->bytes), size_t(b)), 1;
            case BEGIN_COMPUTE: return d.beginCompute(handle<ComputeHandle>(a));
            case COMPUTE_BUFFER: return d.setComputeBuffer(int(a), buffer(b)), 1;
            case COMPUTE_TEXTURE: return d.setComputeTexture(int(a), texture(b)), 1;
            case COMPUTE_UNIFORMS: return d.setComputeUniforms(pointer(b), uint32_t(high(a))), 1;
            case DISPATCH: return d.dispatchChecked(uint32_t(a), uint32_t(b));
            case END_COMPUTE: return d.endCompute(), 1;
            default: return c->self->rest(op, a, b, m);
        }
    } catch (...) {
        return 0;
    }
}

int64_t DeviceDoor::rest(int op, int64_t a, int64_t b, const More* more) {
    const More none{};
    const More& m = more ? *more : none;
    return op < CREATE_TEXTURE ? call(op, a, b, m) : op < CREATE_BOTTOM ? draw(op, a, b, m) : op < TIMELINE ? rays(op, a, b, m) : trace(op, a, b, m);
}

template<class Ask> int64_t DeviceDoor::read(Ask&& ask) {
    auto r = std::make_shared<Reading>();
    if (!ask(r)) return 0;
    reads_.emplace(++tickets_, std::move(r));
    return tickets_;
}

// `part` 0: the first bytes, and the ticket is over; else those from part-1 on.
int64_t DeviceDoor::took(int64_t ticket, int64_t part, const More& m) {
    const auto it = reads_.find(ticket);
    if (it == reads_.end()) return 0;
    const auto& bytes = it->second->bytes;
    const size_t from = part ? size_t(part - 1) : 0;
    if (m.data && m.bytes && from <= bytes.size() && size_t(m.bytes) <= bytes.size() - from)
        std::memcpy(const_cast<void*>(m.data), bytes.data() + from, size_t(m.bytes));
    if (!part) reads_.erase(it);
    return 1;
}

int64_t DeviceDoor::can(int what, int a, int b) const {
    const Device& d = device_;
    switch (what) {
        case 0: return d.supportsCompute();
        case 1: return d.supportsResidentCompute();
        case 2: return d.supportsStorageUniformCompute(uint32_t(a));
        case 3: return d.supportsBufferPushConstantCompute(uint32_t(a));
        case 4: return d.supportsGlesComputeResources(uint32_t(a), uint32_t(b));
        case 5: return d.supportsGpuComputeIndirect();
        case 6: return d.supportsComputeGeometryRead();
        case 7: return d.supportsStorageBufferCopy();
        case 8: return d.supportsStorageBufferTextureCopy();
        case 9: return d.supportsHdrTextureMipGeneration(PixelFormat(a));
        case 10: return d.supports(PixelFormat(a));
        case 11: return d.supportsTextureDimension(TextureDimension(a));
        case 12: return d.supportsStorageTexture(PixelFormat(a), TextureDimension(b));
        case 13: return d.supportsTextureViews();
        case 14: return d.supportsOffscreenFrames();
        case 15: return d.supportsRenderTargetPasses();
        case 16: return d.supportsPersistentDepthAtlas();
        case 17: return d.supportsExactDepthReplay();
        case 18: return d.supportsMultiDrawIndirect();
        case 19: return d.supportsGpuAuthoredIndirectDraw();
        case 20: return d.supportsMeshletTables();
        case 21: return d.supportsRayTracing();
        case 22: return d.textureTableCaps().supported;
        case 23: return d.supportsGpuEncodedIcb();
        case 24: return d.needsSlicedLoadingShaderWarmup();
        case 25: return d.deferredShaderBuild();
        default: return 0;
    }
}

int64_t DeviceDoor::fact(int what) const {
    const DeviceInfo& i = device_.info();
    switch (what) {
        case 0: return int(i.backend);
        case 1: return i.clipDepthZeroToOne;
        case 2: return i.renderTargetFlipY;
        case 3: return int(i.executionKind);
        case 4: return device_.maxFragmentTextureSlots();
        case 5: return device_.hardwareFragmentSamplerLimit();
        case 6: return int64_t(device_.maxUniformBytes());
        case 7: return device_.textureTableCaps().maxTextures;
        case 8: return i.rayTracingHardware;
        case 9: return int64_t(i.rayTracingLimits.maxInstances);
        case 10: return int64_t(i.rayTracingLimits.maxPrimitivesPerBlas);
        case 11: return int64_t(i.rayTracingLimits.maxGeometriesPerBlas);
        case 12: return i.rayTracingLimits.scratchAlignment;
        case 13: return i.rayTracingLimits.compaction;
        case 14: return i.rayTracingLimits.refit;
        default: return 0;
    }
}

int64_t DeviceDoor::call(int op, int64_t a, int64_t b, const More& m) {
    Device& d = device_;
    const int64_t* r = m.row;
    const auto bytes = size_t(m.bytes);
    switch (Op(op)) {
        case CREATE_BUFFER: {
            BufferDesc x;
            x.type = BufferType(r[0]);
            x.usage = r[1] & 1 ? Usage::Dynamic : Usage::Immutable;
            x.snapshotUpdates = r[1] & 2;
            x.discardOnUpdate = r[1] & 4;
            x.size = size_t(r[2]);
            x.data = m.data;
            x.label = m.text[0];
            return d.createBuffer(x).id;
        }
        case UPDATE_SHARED: return d.updateSharedBufferChecked(buffer(a), m.data, bytes, size_t(b));
        case UPDATE_STORAGE: return d.updateStorageBufferChecked(buffer(a), m.data, bytes, size_t(b));
        case COPY_STORAGE: return d.copyStorageBufferChecked(buffer(a), buffer(b), size_t(r[0]), size_t(r[1]), size_t(r[2]));
        case DESTROY_BUFFER: return d.destroyBuffer(buffer(a)), 1;
        case BUFFER_INFO: {
            BufferInfo i;
            return d.bufferInfo(buffer(a), i) && give(m.data, i.logicalBytes, i.versions, i.computeStorageBindable);
        }
        case BUFFER_STATS: {
            const BufferUpdateStats s = d.bufferUpdateStats(buffer(a));
            return s.available && give(m.data, s.updateCalls, s.requestedBytes, s.mappedWriteBytes, s.cpuShadowWriteBytes, s.comparedBytes,
                s.skippedWriteBytes, s.preservedBytes, s.allocations, s.reused, s.retainedBufferBytes, s.retainedCpuShadowBytes);
        }
        case BUFFER_ADDRESS: return int64_t(d.bufferDeviceAddress(buffer(a)));

        case CREATE_KERNEL: {
            const auto& kernel = *reinterpret_cast<const compute::Kernel*>(intptr_t(a));
            return (r[0] == 2 ? compute::createPortablePicturePipeline(d, kernel, m.text[0])
                              : compute::createPipeline(d, kernel, m.text[0], r[0] == 1)).id;
        }
        case CREATE_COMPUTE: {
            ComputeDesc x;
            x.label = m.text[0];
            x.msl = m.text[1];
            x.glsl = m.text[2];
            x.vulkanLayout = VulkanComputeLayout(r[0]);
            x.localSizeX = uint32_t(r[1]);
            x.localSizeY = uint32_t(r[2]);
            x.sampledTextureSlots = uint32_t(r[3]);
            x.storageUniformSlots = uint32_t(r[4]);
            x.textureTableCapacity = uint32_t(r[5]);
            x.glesPortable = r[6];
            x.glesBufferMask = uint32_t(r[7]);
            x.glesSampledMask = uint32_t(r[8]);
            x.glesRgba16fOutput = r[9];
            x.writesVertexInput = r[10];
            return d.createCompute(x).id;
        }
        case DESTROY_COMPUTE: return d.destroyCompute(handle<ComputeHandle>(a)), 1;
        case COMPUTE_GEOMETRY: return d.bindComputeGeometryRead(low(a), buffer(b), high(a) != 0);
        case COMPUTE_IMAGE: return d.bindComputeStorageTexture(int(a), texture(b));
        case DISPATCH_INDIRECT: return d.dispatchGpuIndirect(buffer(a), size_t(b));
        case READABLE:
            return b == 0 ? d.computeGeometryReadable(buffer(a)) : b == 1 ? d.computeVertexStreamReadable(buffer(a)) : d.computeIndexStreamReadable(buffer(a));
        case USE_BUFFERS: return d.useComputeBuffers(static_cast<const BufferHandle*>(m.data), uint32_t(a));

        case READ_NOW: return d.readBuffer(buffer(a), const_cast<void*>(m.data), bytes);
        case READ_BUFFER:
            return read([&](auto& to) {
                const auto done = [to](std::vector<uint8_t> got) { to->set(std::move(got)); };
                const size_t n = uint32_t(high(a));
                return d.readBufferRangeAsync(buffer(uint32_t(low(a))), size_t(b), n, done) || (b == 0 && d.readBufferAsync(buffer(uint32_t(low(a))), n, done));
            });
        case READ_TEXTURE:
            return read([&](auto& to) {
                return d.readTextureAsync(texture(a), {low(b), high(b)},
                    [to](TextureReadbackResult got) { to->set(std::move(got.pixels), got.width, got.height, int(got.format)); });
            });
        case READ_COLOR:
            return read([&](auto& to) {
                return d.readColorTextureAsync(texture(a), [to](int w, int h, std::vector<uint8_t> got) { to->set(std::move(got), w, h); });
            });
        case READ_DEPTH:
            return read([&](auto& to) {
                return d.readDepthTextureAsync(texture(a),
                    [to](int w, int h, std::vector<uint8_t> got) { to->set(std::move(got), w, h, int(PixelFormat::Depth)); });
            });
        case READ_PIXEL:
            return read([&](auto& to) {
                return d.readTexturePixelAsync(texture(a), low(b), high(b), [to](std::vector<uint8_t> got) { to->set(std::move(got), 1, 1); });
            });
        case READ_DEPTH_PIXEL:
            return read([&](auto& to) {
                return d.readTextureDepthPixelAsync(texture(a), low(b), high(b), [to](bool valid, float depth) {
                    std::vector<uint8_t> got(valid ? 4 : 0);
                    if (valid) std::memcpy(got.data(), &depth, 4);
                    to->set(std::move(got), 1, 1, int(PixelFormat::Depth));
                });
            });
        case READ_CAPTURE:
            return read([&](auto& to) {
                return d.captureTexture(texture(a), [to](int w, int h, std::vector<uint8_t> got) { to->set(std::move(got), w, h); });
            });
        case CAPTURE_FRAME:
            return read([&](auto& to) {
                d.captureNextFrameTagged([to](uint64_t n, int w, int h, std::vector<uint8_t> got) { to->set(std::move(got), w, h, 0, n); });
                return true;
            });
        case READ_SIZE: {
            const auto it = reads_.find(a);
            if (it == reads_.end()) return 0;
            const Reading& x = *it->second;
            if (m.data) give(m.data, x.width, x.height, x.format, x.frame);
            return x.here ? int64_t(x.bytes.size()) : -1;
        }
        case READ_TAKE: return took(a, b, m);

        case BEGIN_FRAME: return d.beginFrame(int(a), int(b)), 1;
        case BEGIN_OFFSCREEN: return d.beginOffscreenFrame();
        case END_FRAME: return d.endFrame(), 1;
        case STATE:
            switch (a) {
                case 0: return d.gpuHealthy();
                case 1: return int64_t(d.frameSerial());
                case 2: return int64_t(d.completedFrameSerial());
                case 3: return int64_t(d.gpuSubmissionFence());
                case 4: return int64_t(d.gpuCompletedFence());
                case 5: return d.computeDispatchSucceeded();
                case 6: return d.canUpdateSharedBuffers();
                case 7: return std::bit_cast<uint32_t>(float(d.gpuFrameMs()));
                case 8: return d.framebufferWidth();
                case 9: return d.framebufferHeight();
                default: return 0;
            }
        case CAN: return can(int(a), low(b), high(b));
        case FACT: return fact(int(a));
        case NAME: return address(d.info().name.c_str());
        case LAST_ERROR: return address(d.lastError().c_str());
        case WAIT: return a == 0 ? d.waitIdle() : a == 1 ? d.waitForSubmittedGpuWork() : d.waitForResourceIdle();
        case BEGIN_RETIREMENT: return int64_t(d.beginResourceRetirement());
        case RETIREMENT: return int(d.resourceRetirementStatus(uint64_t(a)));
        case END_RETIREMENT: return b ? d.abandonRetirementTokenAfterIdle(uint64_t(a)) : d.endResourceRetirement(uint64_t(a)), 1;
        case TIME_FRAME: return d.timeGpuFrame(uint64_t(a));
        case BEGIN_SCOPE: return d.beginGpuScope(uint64_t(a));
        case END_SCOPE: return d.endGpuScope(), 1;
        case TAKE_TIMES: {
            auto& list = times_[a != 0];
            if (list.empty()) list = a ? d.takeGpuScopeTimings() : d.takeGpuTimings();
            Device::GpuTiming t;
            return pop(list, t) && give(m.data, t.tag, nanoseconds(t.milliseconds), t.valid);
        }
        case SWITCH:
            switch (a) {
                case 0: d.setAsyncPipelineVariants(b != 0); break;
                case 1: d.setScreenReadable(b != 0); break;
                case 2: d.setDeferredShaderBuild(b != 0); break;
                case 3: d.setBindingCacheEnabled(b != 0); break;
                case 4: b < 0 ? d.endLoadingShaderWarmup() : d.beginLoadingShaderWarmup(unsigned(b)); break;
                case 5: d.setGpuIcbUniformBinding(b != 0); break;
                default: return 0;
            }
            return 1;
        default: return 0;
    }
}

int64_t DeviceDoor::draw(int op, int64_t a, int64_t b, const More& m) {
    Device& d = device_;
    const int64_t* r = m.row;
    const auto bytes = size_t(m.bytes);
    switch (Op(op)) {
        case CREATE_TEXTURE: {
            TextureDesc x;
            x.width = int(r[0]);
            x.height = int(r[1]);
            x.format = PixelFormat(r[2]);
            x.filter = r[3] & 1 ? Filter::Linear : Filter::Nearest;
            x.repeat = r[3] & 2;
            x.renderTarget = r[3] & 4;
            x.compare = r[3] & 8;
            x.mipmaps = r[3] & 16;
            x.storage = r[3] & 32;
            x.dimension = TextureDimension(r[4]);
            x.depth = int(r[5]);
            x.arrayLayers = int(r[6]);
            x.mipLevels = int(r[7]);
            x.sampleCount = int(r[8]);
            x.label = m.text[0];
            const auto levels = size_t(std::abs(r[9]));   // below 0: an address follows for each
            std::vector<const void*> data(levels);
            std::vector<size_t> sizes(levels);
            const auto* at = static_cast<const uint8_t*>(m.data);
            for (size_t i = 0; i < levels; ++i) {
                data[i] = r[9] < 0 ? pointer(r[10 + levels + i]) : at;
                sizes[i] = size_t(r[10 + i]);
                if (at) at += sizes[i];
            }
            if (levels) {
                x.levelCount = int(levels);
                x.levelData = data.data();
                x.levelSize = sizes.data();
            } else if (bytes) x.data = m.data;
            return d.createTexture(x).id;
        }
        case UPDATE_TEXTURE: {
            if (!r[0]) return d.updateTexture(texture(a), int(r[1]), int(r[2]), int(r[3]), int(r[4]), m.data, int(r[5])), 1;
            TextureUploadDesc x;
            x.x = int(r[1]);
            x.y = int(r[2]);
            x.width = int(r[3]);
            x.height = int(r[4]);
            x.rowPitchBytes = int(r[5]);
            x.mipLevel = int(r[6]);
            x.arrayLayer = int(r[7]);
            x.z = int(r[8]);
            x.depth = int(r[9]);
            x.slicePitchBytes = int(r[10]);
            x.checkErrors = !r[11];
            x.data = m.data;
            return d.updateTextureRegion(texture(a), x);
        }
        case DESTROY_TEXTURE: return d.destroyTexture(texture(a)), 1;
        case TEXTURE_INFO: {
            TextureInfo i;
            return d.textureInfo(texture(a), i) && give(m.data, i.width, i.height, int(i.format), i.sampleCount, i.depthReplay);
        }
        case COPY_TO_TEXTURE:
            return d.copyStorageBufferToTexture2D(buffer(a), texture(b), {int(r[0]), int(r[1]), size_t(r[2]), size_t(r[3]), r[4] != 0, size_t(r[5])});
        case COPY_COLOR: return d.copyColor(texture(a), texture(b));
        case COPY_BOTH:
            return d.copyColorDepth(texture(uint32_t(low(a))), texture(uint32_t(high(a))), texture(uint32_t(low(b))), texture(uint32_t(high(b))));
        case CREATE_VIEW:
            return d.createTextureView(texture(a), {TextureDimension(r[0]), TextureAspect(r[1]), int(r[2]), int(r[3]), int(r[4]), int(r[5])}).id;
        case DESTROY_VIEW: return d.destroyTextureView(handle<TextureViewHandle>(a)), 1;
        case CREATE_SAMPLER: {
            SamplerDesc x;
            x.minFilter = Filter(r[0]);
            x.magFilter = Filter(r[1]);
            x.mipFilter = SamplerMipFilter(r[2]);
            x.addressU = SamplerAddressMode(r[3]);
            x.addressV = SamplerAddressMode(r[4]);
            x.addressW = SamplerAddressMode(r[5]);
            x.minLod = number(r[6]);
            x.maxLod = number(r[7]);
            x.lodBias = number(r[8]);
            x.maxAnisotropy = number(r[9]);
            x.compare = r[10];
            x.comparison = CompareFunction(r[11]);
            return d.createSampler(x).id;
        }
        case DESTROY_SAMPLER: return d.destroySampler(handle<SamplerHandle>(a)), 1;

        case CREATE_SHADER: return d.createShader(shaderDesc(r, m.text)).id;
        case SHADER_LATER: return asked_.emplace(++tickets_, Asked{d.createShaderAsync(shaderDesc(r, m.text)), {}}), tickets_;
        case DESTROY_SHADER: return d.destroyShader(handle<ShaderHandle>(a)), 1;
        case CREATE_PIPELINE: return d.createPipeline(pipelineDesc(r, m.text[0])).id;
        case PIPELINE_LATER: return asked_.emplace(++tickets_, Asked{{}, d.createPipelineAsync(pipelineDesc(r, m.text[0]))}), tickets_;
        case POLL: {
            const auto it = asked_.find(a);
            if (it == asked_.end()) return 0;
            ShaderHandle shader;
            PipelineHandle pipeline;
            if (it->second.shader ? !it->second.shader(shader) : !it->second.pipeline(pipeline)) return -1;
            asked_.erase(it);
            return shader.id | pipeline.id;   // one of them is 0
        }
        case DESTROY_PIPELINE: return d.destroyPipeline(handle<PipelineHandle>(a)), 1;
        case WARM: return int(d.warmPipelineColorStatus(handle<PipelineHandle>(a), PixelFormat(b)));
        case BUILD_STATS: {
            const auto s = d.pipelineBuildStats();
            return give(m.data, s.shaders, s.pipelines, s.asyncShaders, s.warmedVariants, nanoseconds(s.shaderMs), nanoseconds(s.pipelineMs), s.cacheBytesLoaded);
        }
        case PRELUDE: return d.setGlslPrelude(m.text[0]), 1;

        case BEGIN_PASS: {
            PassDesc x;
            x.colorTarget = texture(r[0]);
            x.depthTarget = texture(r[1]);
            x.clearColorEnabled = r[2];
            x.clearDepthEnabled = r[3];
            x.requireLinkedPrograms = r[4];
            for (int i = 0; i < 4; ++i) x.clearColor[i] = number(r[5 + i]);
            x.clearDepth = number(r[9]);
            return d.beginPass(x), 1;
        }
        case BEGIN_TARGETS: {
            RenderTargetPassDesc x;
            x.colorCount = int(r[0]);
            x.clearDepth = number(r[1]);
            x.requireLinkedPrograms = r[2];
            x.depth = attachment(r + 3);
            for (int i = 0; i < x.colorCount; ++i) x.colors[size_t(i)] = attachment(r + 10 + 7 * i);
            return d.beginRenderTargets(x);
        }
        case END_PASS: return d.endPass(), 1;
        case VIEWPORT: return d.setViewport({low(a), high(a), low(b), high(b)}), 1;
        case SCISSOR: return d.setScissor({low(a), high(a), low(b), high(b)}), 1;

        case DRAW_INDIRECT: return d.drawIndexedIndirect(buffer(uint32_t(low(a))), uint32_t(low(b)), uint32_t(high(a)), uint32_t(high(b)));
        case DRAW_GPU: return d.drawIndexedGpuIndirect(buffer(a), size_t(b));
        case DRAW_MESH:
            return d.drawMeshTriangles(uint32_t(a), uint32_t(r[0]), int32_t(r[1]), m.data, bytes, {buffer(r[2]), uint32_t(r[3]), uint32_t(r[4])});
        case DRAW_COUNTS: return int64_t(a ? d.meshletTableDrawCount() : d.meshDrawCount());
        case PUSH_GROUP: return d.pushGpuDebugGroup(m.text[0]), 1;
        case POP_GROUP: return d.popGpuDebugGroup(), 1;

        case ICB_PREPARE: return prepareIcb(d, r, reinterpret_cast<const uint32_t*>(m.text[0]), m.data, bytes);
        case ICB_FINISH: return d.finishGpuEncodedIcbPreparation(), 1;
        case ICB_RUN: return d.executeGpuEncodedIndexedIcb(uint32_t(a));
        case ICB_BYTES: return int64_t(d.gpuIcbInstanceUploadBytes());
        default: return 0;
    }
}

int64_t DeviceDoor::rays(int op, int64_t a, int64_t b, const More& m) {
    Device& d = device_;
    const int64_t* r = m.row;
    const auto accel = handle<AccelerationStructureHandle>(a);
    switch (Op(op)) {
        case CREATE_BOTTOM: return d.createBottomLevelAccel(Bottom(r, m.text[0]).desc).id;
        case REFIT_BOTTOM: return d.refitBottomLevelAccel(accel, Bottom(r).desc);
        case COMPACT_BOTTOM: return d.compactBottomLevelAccel(accel);
        case CREATE_TOP: {
            TopLevelAccelDesc x;
            x.maxInstances = uint32_t(r[0]);
            x.flags = uint32_t(r[1]);
            x.initialBuildByteLimit = uint64_t(r[2]);
            x.label = m.text[0];
            return d.createTopLevelAccel(x).id;
        }
        case BUILD_TOP: {
            std::vector<AccelInstance> list(size_t(low(b)));
            const auto* w = static_cast<const uint32_t*>(m.data);
            for (auto& i : list) {
                std::memcpy(i.transform, w, sizeof i.transform);
                i.userId = w[12];
                i.mask = uint8_t(w[13]);
                i.flags = uint8_t(w[13] >> 8);
                i.blas = {w[14]};
                w += 15;
            }
            return d.buildTopLevelAccel(accel, list.data(), uint32_t(list.size()), high(b) != 0);
        }
        case DESTROY_ACCEL: return d.destroyAccel(accel), 1;
        case ACCEL_INFO: {
            AccelStructureInfo i;
            return d.accelInfo(accel, i) && give(m.data, i.topLevel, int(i.state), i.bytes, i.scratchBytes, i.uncompactedBytes, i.primitives, i.buildFence, i.initialBuildBytes);
        }
        case RAY_STATS: {
            const RayTracingStats s = d.rayTracingStats();
            return give(m.data, s.liveBottomLevel, s.liveTopLevel, s.bottomLevelBuilds, s.compactions, s.topLevelBuilds, s.topLevelRefits,
                s.bottomLevelRefits, s.refusedBuilds, s.accelBytes, s.scratchBytes, s.instanceBytes);
        }
        case BIND_ACCEL: return d.bindComputeAccel(int(a), handle<AccelerationStructureHandle>(b));
        case CREATE_TABLE: return d.createTextureTable(uint32_t(a), m.text[0]).id;
        case WRITE_TABLE:
            return d.writeTextureTable(handle<TextureTableHandle>(a), uint32_t(b), static_cast<const TextureHandle*>(m.data), uint32_t(m.bytes / 4));
        case DESTROY_TABLE: return d.destroyTextureTable(handle<TextureTableHandle>(a)), 1;
        case BIND_TABLE: return d.bindComputeTextureTable(handle<TextureTableHandle>(a));
        default: return 0;
    }
}

int64_t DeviceDoor::trace(int op, int64_t a, int64_t b, const More& m) {
    Device& d = device_;
    switch (Op(op)) {
        case TIMELINE: return d.enableGpuPassTimeline(a != 0);
        case PASS_LABEL: return d.setGpuPassLabel(labels_.emplace(m.text[0]).first->c_str()), 1;
        case TAKE_FRAME:
            if (frames_.empty()) frames_ = d.takeGpuPassTimeline();
            return pop(frames_, frame_) && give(m.data, frame_.frame, nanoseconds(frame_.frameMs), frame_.encoders, frame_.dropped, frame_.passes.size());
        case TAKE_PASS: {
            if (size_t(a) >= frame_.passes.size()) return 0;
            const auto& p = frame_.passes[size_t(a)];
            return give(m.data, nanoseconds(p.ms), nanoseconds(p.startMs));
        }
        case PASS_NAME: return size_t(a) < frame_.passes.size() ? address(frame_.passes[size_t(a)].label) : 0;
        case MODEL_COUNTERS: return d.enableModelGpuCounters(a != 0);
        case SAMPLE_MODEL: return d.sampleModelGpuCounter(int(a), b != 0);
        case TAKE_MODEL: {
            if (counters_.empty()) counters_ = d.takeModelGpuCounters();
            Device::ModelGpuCounter c;
            return pop(counters_, c) && give(m.data, c.frame, c.shadowTicks, c.opaqueTicks, c.valid);
        }
        case TEXTURES: {
            if (a < 0) return int64_t((textures_ = d.textureResources()).size());
            if (size_t(a) >= textures_.size()) return 0;
            const auto& t = textures_[size_t(a)];
            return give(m.data, t.handle.id, int(t.dimension), int(t.format), t.width, t.height, t.depth, t.arrayLayers, t.mipLevels, t.sampleCount,
                t.renderTarget, t.storage, t.estimatedBytes);
        }
        case NATIVE: {
            NativeVulkanContext c;
            return d.nativeVulkanContext(c) &&
                give(m.data, address(c.instance), address(c.physicalDevice), address(c.device), address(c.commandBuffer), address(c.getInstanceProcAddr), c.queueFamily);
        }
        case NATIVE_IMAGE: {
            NativeVulkanImage i;
            return d.nativeVulkanImage(texture(a), i) && give(m.data, address(i.image), address(i.view), i.format, i.width, i.height, i.depth, i.storage);
        }
        case NATIVE_BARRIER: return d.nativeVulkanImageBarrier(texture(a), uint32_t(low(b)), uint32_t(high(b)));
        default: return 0;
    }
}

} // namespace nemi::gfx
