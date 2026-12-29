#include "GpuMorphSharedAsset.h"
#include "engine/fledge/Call.h"

#include <limits>
#include <vector>

namespace nemi::vivid {
using namespace fledge::detail;

std::shared_ptr<GpuMorphSharedAsset> GpuMorphSharedAsset::create(
        gfx::Device& device,const SparseMorphLibrary& library,
        std::span<const render::ModelVertex> original,std::string* error) {
    // Private constructor prevents accidental stack lifetime bypasses when
    // borrowed by multiple character instances.
    auto asset=std::shared_ptr<GpuMorphSharedAsset>(new GpuMorphSharedAsset());
    if(!asset->initialize(device,library,original)) {
        if(error)*error=asset->lastError();
        return {};
    }
    if(error)error->clear();
    return asset;
}

bool GpuMorphSharedAsset::initialize(gfx::Device& device,
                                    const SparseMorphLibrary& library,
                                    std::span<const render::ModelVertex> vertices) {
    error_.clear();
    if(!device.supportsCompute() || !device.gpuHealthy()) {
        error_="VIVID shared morph: compute unavailable/unhealthy";
        return false;
    }
    if(vertices.empty() || vertices.size()!=library.vertices() ||
       vertices.size()>std::numeric_limits<std::uint32_t>::max() ||
       library.targets()>std::numeric_limits<std::uint32_t>::max() ||
       library.deltas()>std::numeric_limits<std::uint32_t>::max() ||
       library.gpuVertexLinks().size()>std::numeric_limits<std::uint32_t>::max()) {
        error_="VIVID shared morph: vertex/shape/CSR size mismatch";
        return false;
    }
    std::vector<GpuMorphVertex> packed(vertices.size());
    if(!nemi_fdg_morph_pack_model(items(vertices),items(std::span(packed)))) {
        error_="VIVID shared morph: invalid original position/normal/tangent";
        return false;
    }
    const std::size_t total=morphGpuBytes({{vertices.size(),sizeof(GpuMorphVertex)},{vertices.size(),sizeof(render::ModelVertex)},
                                           {library.gpuDeltas().size(),sizeof(GpuMorphDelta)},
                                           {library.gpuVertexOffsets().size(),sizeof(std::uint32_t)},
                                           {library.gpuVertexLinks().size(),sizeof(GpuMorphLink)}});
    if(total==kMorphGpuTooMuch) {
        error_="VIVID shared morph: exceeds 512 MiB shared asset budget";
        return false;
    }

    // Refusal disables only the optional certificate, not the asset.
    float box[6]={};
    positionEnvelopeValid_=nemi_fdg_morph_envelope(items(vertices),items(library.gpuVertexOffsets()),items(library.gpuVertexLinks()),
                                                   items(library.gpuDeltas()),int(library.targets()),items(std::span(box)));
    positionLo_={box[0],box[1],box[2]},positionHi_={box[3],box[4],box[5]};
    // Packing preserves joint/weight bytes; both shaders skip zero weights.
    requiredPaletteSlots_=std::uint32_t(nemi_fdg_morph_slots(items(vertices)));
    if(!card_.share(device,{packed.data(),library.gpuDeltas().data(),library.gpuVertexOffsets().data(),library.gpuVertexLinks().data(),vertices.data(),
                            vertices.size(),library.targets(),library.gpuDeltas().size(),library.gpuVertexOffsets().size(),library.gpuVertexLinks().size()},
                    true,true,"VIVID shared morph",error_))return false;
    device_=&device;
    gpuBytes_=total;
    return true;
}
void GpuMorphSharedAsset::release() noexcept {
    if(device_)card_.drop(*device_);
    device_=nullptr;
}
} // namespace nemi::vivid
