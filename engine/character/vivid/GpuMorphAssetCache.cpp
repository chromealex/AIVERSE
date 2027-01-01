#include "GpuMorphAssetCache.h"
#include "engine/fledge/Call.h"

#include <cstdint>
#include <span>
#include <utility>

namespace nemi::vivid {
using namespace fledge::detail;

GpuMorphAssetCache::Key GpuMorphAssetCache::keyFor(
        const SparseMorphLibrary& library,
        std::span<const render::ModelVertex> vertices) noexcept {
    std::uint64_t mark[2]={vertices.size(),library.targets()};
    const auto add=[&](auto list) {
        static_assert(sizeof(list[0])%4==0);
        nemi_fdg_morph_mark(items(std::span(mark)),items(std::span(reinterpret_cast<const std::int32_t*>(list.data()),list.size_bytes()/4)));
    };
    add(vertices),add(library.gpuDeltas()),add(library.gpuVertexOffsets()),add(library.gpuVertexLinks());
    return {mark[0],mark[1],
            static_cast<std::uint64_t>(vertices.size()),
            static_cast<std::uint64_t>(library.targets()),
            static_cast<std::uint64_t>(library.deltas()),
            static_cast<std::uint64_t>(library.gpuVertexLinks().size())};
}

std::shared_ptr<GpuMorphSharedAsset> GpuMorphAssetCache::acquire(
        const SparseMorphLibrary& library,
        std::span<const render::ModelVertex> vertices,
        std::string* error) {
    if(!device_.gpuHealthy() || !device_.supportsCompute()) {
        if(error)*error="VIVID GPU asset cache: device compute unavailable";
        return {};
    }
    const auto key=keyFor(library,vertices);
    auto it=entries_.find(key);
    if(it!=entries_.end()) {
        if(auto alive=it->second.lock()) {
            if(alive->device()==&device_ && alive->ready()) {
                if(error)error->clear();
                return alive;
            }
        }
        entries_.erase(it);
    }
    auto asset=GpuMorphSharedAsset::create(device_,library,vertices,error);
    if(asset)entries_.emplace(key,asset);
    return asset;
}

std::size_t GpuMorphAssetCache::pruneExpired() {
    std::size_t erased=0;
    for(auto it=entries_.begin();it!=entries_.end();) {
        if(it->second.expired()) {it=entries_.erase(it);++erased;}
        else ++it;
    }
    return erased;
}

} // namespace nemi::vivid
