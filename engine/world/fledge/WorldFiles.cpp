// The papers of a world that need no scene: its files, the walls and ground of a piece, kinds of trees (world_papers.fdg).
#include "engine/fledge/RulesDoc.h"
#include "engine/mechanics/world/WorldAssets.h"
#include "engine/world/TerraWeaveForestSpeciesProfile.h"
#include "engine/world/fledge/Papers.h"
#include <cstring>

namespace nemi::world {
using namespace fledge::detail;
using papers::numbers;

bool safeAssetPath(const std::string& path) {
    const SmallMemory memory;
    return nemi_fdg_paper_path(given(path));
}

WorldAssets WorldAssets::parse(const Json& manifest) {
    const fledge::RulesDoc doc(manifest);
    const ThreadMemory memory;
    const auto read = numbers(doc, pick<Real>(nemi_fdg_paper_files, nemi_fdg_paper_files_float));
    const int64_t* n = read.ptr;
    WorldAssets out;
    out.cellSize = int(n[0]);
    out.limits.residentBytes = size_t(n[1]), out.limits.residentChunks = size_t(n[2]), out.limits.retryUpdates = uint32_t(n[3]);
    out.stagingBytes = size_t(n[4]), out.maxJobs = size_t(n[5]);
    for (const auto& [file, digest] : manifest["assets"].members()) out.hashes.emplace(file, digest.str());
    const int64_t* const end = n + 7 + 5 * n[6];
    for (n += 7; n != end; n += 5) {
        const Cell cell{int32_t(n[0]), 0, int32_t(n[1])};
        out.chunks.emplace_hint(out.chunks.end(), cell, ChunkAsset{cell, doc.at(n[2]).str(), size_t(n[3]), uint32_t(n[4])});
    }
    return out;
}

ChunkCollision readChunkCollision(const Json& piece, int side) {
    static_assert(sizeof(Bounds) == 6 * sizeof(int64_t) && sizeof(Triangle) == 9 * sizeof(int64_t) && sizeof(Real) == sizeof(int64_t));
    const fledge::RulesDoc doc(piece);
    const ThreadMemory memory;
    const int64_t* n = numbers(doc, pick<Real>(nemi_fdg_paper_solids, nemi_fdg_paper_solids_float), side).ptr;
    ChunkCollision out;
    out.terrain.resolution = int(n[0]);
    out.boxes.resize(size_t(n[1]));
    out.terrain.heights.resize(size_t(n[0] * n[0]));
    out.triangles.resize(size_t(n[2]));
    n += 3;
    const auto take = [&](auto& list) {
        const size_t bytes = list.size() * sizeof(list[0]);
        if (bytes) std::memcpy(static_cast<void*>(list.data()), n, bytes);
        n += bytes / sizeof(int64_t);
    };
    take(out.boxes), take(out.terrain.heights), take(out.triangles);
    return out;
}

ForestSpeciesProfile parseForestSpeciesProfile(const Json& def) { return parsePlantedForestSpecies(def, false).kind; }

PlantedForestSpecies parsePlantedForestSpecies(const Json& def, bool planted) {
    const fledge::RulesDoc doc(def);
    const ThreadMemory memory;
    const int64_t* n =
        numbers(doc, pick<Real>(nemi_fdg_paper_tree, nemi_fdg_paper_tree_float), papers::kPreset, planted, int64_t(terraweave::kLandBiomes)).ptr;
    PlantedForestSpecies out;
    auto& p = out.kind.profile;
    if (n[0] >= 0) out.kind.preset = &terraweave::botanicalTreePresets()[size_t(n[0])], p = out.kind.preset->profile;
    out.kind.seed = uint64_t(n[1]);
    p.speciesId = uint32_t(n[2]);
    if (n[3] >= 0) p.minHeightCm = int32_t(n[3]);
    if (n[4] >= 0) p.maxHeightCm = int32_t(n[4]);
    if (n[0] < 0) {
        p.trunkRadiusCm = int32_t(n[5]), p.primaryBranches = uint32_t(n[6]), p.leafRadiusCm = uint32_t(n[7]);
        constexpr terraweave::CrownShape shapes[] = {terraweave::CrownShape::Broadleaf, terraweave::CrownShape::Conifer, terraweave::CrownShape::Columnar};
        p.shape = shapes[n[8]], p.whorlSize = uint32_t(n[9]), p.roundedConiferCrown = n[10] != 0;
    }
    if (planted) out.weight = uint32_t(n[11]), out.biomeMask = uint32_t(n[12]), out.maxSlopePermille = int32_t(n[13]);
    return out;
}
} // namespace nemi::world
