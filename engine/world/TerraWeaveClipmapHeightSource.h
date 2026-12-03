// Read-only bridge to the canonical Earthworks layer. No independent soil,
// collision, cave or gameplay ownership. Host supplies committed edit records.
#pragma once
#include "engine/render/GeometryClipmapHeightCache.h"
#include "engine/world/TerraWeaveEarthworks.h"

namespace aiverse::terraweave {

// Keep Earthworks alive, immutable at the sampling barrier, and bound to this
// world cache. At a different world use a different cache. A restore or rollback
// of the same Earthworks object must advance its unique presentation epoch.
inline render::GeometryClipmapHeightPages makeEarthworksClipmapHeightPages(
        const EarthworksLayer& earth,size_t maxPages=4096) {
    // sampleHeightCm queries four grid vertices; leave a full grid-cell margin.
    const int64_t limit=kWorldLimitCm-2*int64_t(earth.spacingCm());
    return render::GeometryClipmapHeightPages(
        [&earth](int64_t x,int64_t z){return earth.sampleHeightCm(x,z);},maxPages,limit,&earth);
}

inline render::GeometryClipmapHeightRect earthworksClipmapDirtyRect(
        const EarthworkChange& change,int32_t spacingCm) {
    const auto& d=change.dirty;
    if(change.vertices.empty() || spacingCm<10 || spacingCm>10000 ||
       d.minX>=d.maxX || d.minZ>=d.maxZ ||
       d.minX< -kWorldLimitCm || d.maxX>kWorldLimitCm ||
       d.minZ< -kWorldLimitCm || d.maxZ>kWorldLimitCm)
        throw std::invalid_argument("TerraWeave clipmap dirty region");
    // Earthworks dirty is half-open and encloses edited lattice vertices.
    // Bilinear sampling also touches adjacent cells, including negative axes.
    return {std::max(-kWorldLimitCm,d.minX-spacingCm),
            std::max(-kWorldLimitCm,d.minZ-spacingCm),
            std::min(kWorldLimitCm,d.maxX+spacingCm),
            std::min(kWorldLimitCm,d.maxZ+spacingCm)};
}

// Revision records must be ordered, gap-free and from this very Earthworks.
// When unavailable, use a full refresh. Same-revision restore requires a new
// epoch. No edits are applied here; Earthworks already committed the changes.
inline void advanceEarthworksClipmapHeights(render::GeometryClipmapHeightPages& pages,
        const EarthworksLayer& earth,uint64_t epoch,
        std::optional<render::GeometryClipmapHeightStamp> previous={},
        std::span<const EarthworkChange> changes={}) {
    if(pages.sourceIdentity()!=&earth)
        throw std::invalid_argument("TerraWeave clipmap pages belong to another height source");
    const render::GeometryClipmapHeightStamp next{epoch,earth.revision()};
    if(!previous || previous->epoch!=epoch || previous->revision>=next.revision ||
       changes.empty() || changes.size()>256 ||
       next.revision-previous->revision!=changes.size()) {
        pages.advance(next);return;
    }
    uint64_t expected=previous->revision;
    std::vector<render::GeometryClipmapHeightRect> dirty;
    dirty.reserve(changes.size());
    for(const auto& change:changes) {
        if(change.vertices.empty() || change.revision!=++expected) {
            pages.advance(next);return;
        }
        dirty.push_back(earthworksClipmapDirtyRect(change,earth.spacingCm()));
    }
    const render::GeometryClipmapHeightDelta delta{*previous,dirty};
    pages.advance(next,&delta);
}

} // namespace aiverse::terraweave
