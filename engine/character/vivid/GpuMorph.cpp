#include "GpuMorph.h"
#include "engine/fledge/Call.h"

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

bool GpuMorphDeformer::initialize(gfx::Device& device, const SparseMorphLibrary& library, std::span<const MorphVertex> baseVertices) {
    release();
    error_.clear();
    const auto refuse = [&](const char* reason) { return error_ = reason, false; };
    if (!device.supportsCompute()) return refuse("VIVID: compute unavailable on this graphics backend");
    constexpr std::size_t most = std::numeric_limits<std::uint32_t>::max();
    if (library.vertices() == 0 || baseVertices.size() != library.vertices() || library.vertices() > most || library.targets() > most ||
        library.deltas() > most || library.gpuVertexLinks().size() > most) return refuse("VIVID: invalid morph model/vertex counts");
    std::vector<GpuMorphVertex> packed(baseVertices.size());
    if (!nemi_fdg_morph_pack(items(baseVertices), items(std::span(packed)))) return refuse("VIVID: nonfinite or out-of-range base vertex");
    const std::size_t bytes = morphGpuBytes({{baseVertices.size(), sizeof(GpuMorphVertex)}, {baseVertices.size(), sizeof(GpuMorphVertex)},
                                             {library.gpuDeltas().size(), sizeof(GpuMorphDelta)},
                                             {library.gpuVertexOffsets().size(), sizeof(std::uint32_t)},
                                             {library.gpuVertexLinks().size(), sizeof(GpuMorphLink)},
                                             {std::max<std::size_t>(library.targets(), 1), sizeof(float)}});
    if (bytes == kMorphGpuTooMuch) return refuse("VIVID: morph GPU buffers exceed 512 MiB budget");
    if (!card_.share(device, {packed.data(), library.gpuDeltas().data(), library.gpuVertexOffsets().data(), library.gpuVertexLinks().data(), nullptr,
                              packed.size(), library.targets(), library.gpuDeltas().size(), library.gpuVertexOffsets().size(), library.gpuVertexLinks().size()},
                     true, false, "VIVID", error_) ||
        !card_.own(device, packed.size(), library.targets(), true, false, true, "VIVID", error_)) return false;
    device_ = &device;
    gpuBytes_ = bytes;
    return true;
}

bool GpuMorphDeformer::dispatch(std::span<const float> weights, bool normalizeDirections) {
    const auto refuse = [&](const char* reason) { return error_ = reason, false; };
    if (!ready() || weights.size() != targetCount()) return refuse("VIVID: compute deformer not ready or weight count mismatch");
    if (!nemi_fdg_morph_weights(items(weights))) return refuse("VIVID: invalid shape weight");
    if (!card_.move(*device_, weights, normalizeDirections, "VIVID", error_)) return false;
    error_.clear();
    return true;
}

bool GpuMorphDeformer::download(std::span<MorphVertex> output) const {
    if (!ready() || output.size() != vertexCount()) return false;
    std::vector<GpuMorphVertex> packed(output.size());
    if (!device_->readBuffer(outputBuffer(), packed.data(), packed.size() * sizeof(GpuMorphVertex))) return false;
    nemi_fdg_morph_unpack(items(std::span(packed)), items(output));
    return true;
}

void GpuMorphDeformer::release() noexcept {
    if (device_) card_.drop(*device_);
    device_ = nullptr;
    gpuBytes_ = 0;
}

} // namespace nemi::vivid
