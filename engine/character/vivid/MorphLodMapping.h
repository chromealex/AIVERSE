// VIVID versioned, non-destructive facial LOD surface mapping sidecar. In Fledge: engine/fledge/lod_map.fdg.
#pragma once
#include "MorphLodSurface.h"
#include "engine/data/Json.h"
#include <cstdint>
#include <string>
#include <span>
#include <stdexcept>
#include <vector>

namespace nemi::vivid {
struct MorphLodMapping {
    static constexpr std::uint32_t kVersion=1;
    std::uint32_t sourceVertices=0;
    std::uint32_t sourceTriangles=0;
    std::string sourceFingerprint; // hexadecimal FNV64 over source vertex bits and triangle indices
    std::vector<LodSurfaceSample> samples;
    // Model-relative vertex IDs, in the exact order of the LOD morph CSR.
    // Optional for legacy generated maps; required for Creator publication.
    std::vector<std::uint32_t> targetVertexIds;

    static std::string fingerprint(std::span<const render::float3> points,
                                   std::span<const std::uint32_t> indices);
    void validate() const;
    Json toJson() const;
    static MorphLodMapping fromJson(const Json& root);
    SparseMorphLibrary transfer(const SparseMorphLibrary& morphs,
                                std::span<const render::float3> sourcePositions,
                                std::span<const std::uint32_t> indices) const {
        validate();
        // Import preparation may append generated LOD vertices to the
        // full-model CSR, while the original source prefix remains stable.
        if(morphs.vertices()<sourceVertices ||
           sourcePositions.size()!=sourceVertices ||
           indices.size()/3!=sourceTriangles ||
           indices.size()%3 ||
           fingerprint(sourcePositions,indices)!=sourceFingerprint)
            throw std::invalid_argument("VIVID LOD mapping: source topology mismatch");
        return MorphLodSurface::transfer(morphs,indices,samples);
    }
};
} // namespace nemi::vivid
