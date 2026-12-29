#include "GpuMorph.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/vivid.h"
#include "engine/fledge/Call.h"
#include "VividComputePipeline.h"

#include <algorithm>
#include <array>
#include <limits>
#include <vector>

namespace nemi::vivid {
using namespace fledge::detail;
static_assert(sizeof(GpuMorphVertex) == sizeof(MorphRow) && sizeof(MorphVertex) == sizeof(ShapePoint));

GpuMorphVertex packMorphVertex(const MorphVertex& src) noexcept {
    GpuMorphVertex result{};
    nemi_fdg_morph_pack(items(std::span(&src, 1)), items(std::span(&result, 1)));
    return result;
}
MorphVertex unpackMorphVertex(const GpuMorphVertex& src) noexcept {
    MorphVertex result{};
    nemi_fdg_morph_unpack(items(std::span(&src, 1)), items(std::span(&result, 1)));
    return result;
}
std::size_t morphGpuBytes(std::initializer_list<MorphGpuPart> parts) noexcept {
    std::array<std::int64_t, 8> counts{}, sizes{};
    std::size_t n = 0;
    for (const auto& p : parts) counts[n] = std::int64_t(p.count), sizes[n++] = std::int64_t(p.size);
    const auto all = nemi_fdg_morph_bytes(items(std::span(counts).first(n)), items(std::span(sizes).first(n)), 512ll * 1024 * 1024);
    return all < 0 ? kMorphGpuTooMuch : std::size_t(all);
}

bool GpuMorphDeformer::initialize(gfx::Device& device, const SparseMorphLibrary& library,
                                  std::span<const MorphVertex> baseVertices) {
    release();
    error_.clear();
    if (!device.supportsCompute()) {
        error_ = "VIVID: compute unavailable on this graphics backend";
        return false;
    }
    if (library.vertices() == 0 || baseVertices.size() != library.vertices() ||
        library.vertices() > std::numeric_limits<std::uint32_t>::max() ||
        library.targets() > std::numeric_limits<std::uint32_t>::max() ||
        library.deltas() > std::numeric_limits<std::uint32_t>::max() ||
        library.gpuVertexLinks().size() > std::numeric_limits<std::uint32_t>::max()) {
        error_ = "VIVID: invalid morph model/vertex counts";
        return false;
    }
    std::vector<GpuMorphVertex> packed(baseVertices.size());
    if (!nemi_fdg_morph_pack(items(baseVertices), items(std::span(packed)))) {
        error_ = "VIVID: nonfinite or out-of-range base vertex";
        return false;
    }
    const std::size_t bytes = morphGpuBytes({{baseVertices.size(), sizeof(GpuMorphVertex)}, {baseVertices.size(), sizeof(GpuMorphVertex)},
                                             {library.gpuDeltas().size(), sizeof(GpuMorphDelta)},
                                             {library.gpuVertexOffsets().size(), sizeof(std::uint32_t)},
                                             {library.gpuVertexLinks().size(), sizeof(GpuMorphLink)},
                                             {std::max<std::size_t>(library.targets(), 1), sizeof(float)}});
    if (bytes == kMorphGpuTooMuch) {
        error_ = "VIVID: morph GPU buffers exceed 512 MiB budget";
        return false;
    }

    device_ = &device;
    compute_ = compute::createPipeline(device,compute::vivid::morph(),"VIVID sparse morph gather");
    if (!compute_.valid()) {
        error_ = "VIVID: compute pipeline creation failed: " + device.lastError();
        release();
        return false;
    }
    const std::vector<float> zeroWeights(std::max<std::size_t>(library.targets(), 1), 0.0f);

    auto make = [&](int slot, const void* data, std::size_t count,
                    std::size_t elementBytes, gfx::Usage usage, const char* label) {
        gfx::BufferDesc desc{};
        desc.type = gfx::BufferType::Storage;
        desc.usage = usage;
        desc.size = count ? count * elementBytes : 16;
        desc.data = count ? data : nullptr;
        desc.label = label;
        buffers_[slot] = allocateVividComputeBuffer(device,desc);
        return buffers_[slot].valid();
    };
    const bool ok =
        make(0, packed.data(), packed.size(), sizeof(GpuMorphVertex), gfx::Usage::Immutable, "VIVID base") &&
        make(1, library.gpuDeltas().data(), library.gpuDeltas().size(), sizeof(GpuMorphDelta), gfx::Usage::Immutable, "VIVID deltas") &&
        make(2, library.gpuVertexOffsets().data(), library.gpuVertexOffsets().size(), sizeof(std::uint32_t), gfx::Usage::Immutable, "VIVID offsets") &&
        make(3, library.gpuVertexLinks().data(), library.gpuVertexLinks().size(), sizeof(GpuMorphLink), gfx::Usage::Immutable, "VIVID links") &&
        make(4, zeroWeights.data(), zeroWeights.size(), sizeof(float), vividWeightUsage(device), "VIVID weights") &&
        make(5, nullptr, packed.size(), sizeof(GpuMorphVertex), gfx::Usage::Immutable, "VIVID result");
    if (!ok) {
        error_ = "VIVID: GPU resource allocation failed: " + device.lastError();
        release();
        return false;
    }
    vertexCount_ = library.vertices();
    targetCount_ = library.targets();
    gpuBytes_ = bytes;
    uniforms_.vertices = static_cast<std::uint32_t>(vertexCount_);
    uniforms_.targets = static_cast<std::uint32_t>(targetCount_);
    uniforms_.deltas = static_cast<std::uint32_t>(library.deltas());
    uniforms_.links = static_cast<std::uint32_t>(library.gpuVertexLinks().size());
    return true;
}

bool GpuMorphDeformer::dispatch(std::span<const float> weights, bool normalizeDirections) {
    if (!ready() || weights.size() != targetCount_) {
        error_ = "VIVID: compute deformer not ready or weight count mismatch";
        return false;
    }
    if (!nemi_fdg_morph_weights(items(weights))) {
        error_ = "VIVID: invalid shape weight";
        return false;
    }
    if (!device_->canUpdateSharedBuffers() || !device_->gpuHealthy()) {
        error_ = "VIVID: device cannot safely upload shape weights";
        return false;
    }
    // Metal/GL/Vulkan implementations upload buffer changes in command order.
    // A zero-target asset has one dummy allocated float and no shape links.
    if(!uploadVividWeights(*device_,buffers_[4],weights.data(),weights.size())){
        error_="VIVID: checked weights upload refused";return false;
    }
    uniforms_.normalizeDirections = normalizeDirections ? 1u : 0u;
    if (!device_->beginCompute(compute_)) {
        error_ = "VIVID: beginCompute must be inside a GPU frame and outside render passes";
        return false;
    }
    for (int slot = 0; slot < 6; ++slot)
        device_->setComputeBuffer(slot, buffers_[slot]);
    device_->setComputeUniforms(&uniforms_, sizeof(uniforms_));
    const bool encoded=device_->dispatchChecked(static_cast<std::uint32_t>(vertexCount_));
    device_->endCompute();
    if(!encoded||!device_->gpuHealthy()){error_="VIVID: morph dispatch refused";return false;}
    error_.clear();
    return true;
}

bool GpuMorphDeformer::download(std::span<MorphVertex> output) const {
    if (!ready() || output.size() != vertexCount_) return false;
    std::vector<GpuMorphVertex> packed(vertexCount_);
    if (!device_->readBuffer(buffers_[5], packed.data(), packed.size() * sizeof(GpuMorphVertex)))
        return false;
    nemi_fdg_morph_unpack(items(std::span(packed)), items(output));
    return true;
}

void GpuMorphDeformer::release() noexcept {
    if (device_) {
        for (auto& buffer : buffers_) {
            if (buffer.valid()) device_->destroyBuffer(buffer);
            buffer = {};
        }
        if (compute_.valid()) device_->destroyCompute(compute_);
    }
    device_ = nullptr;
    compute_ = {};
    vertexCount_ = targetCount_ = gpuBytes_ = 0;
    uniforms_ = {};
}

} // namespace nemi::vivid
