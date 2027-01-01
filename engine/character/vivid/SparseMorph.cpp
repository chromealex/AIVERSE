#include "SparseMorph.h"

#include "engine/fledge/Call.h"
#include <stdexcept>
#include <unordered_set>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
constexpr std::size_t kMaxTargets = 4096;
constexpr std::size_t kMaxVertices = 16'000'000;

void check(int state) { // the numbers of face_shapes.fdg
    if (state == 1) throw std::invalid_argument("VIVID sparse morph: invalid vertex index or delta");
    if (state == 2) throw std::invalid_argument("VIVID sparse morph: duplicate vertex in target");
    if (state != 0) throw std::length_error("VIVID sparse morph: total deltas exceed budget");
}
// The memory of Fledge need not start at a multiple of 16 bytes.
std::vector<GpuMorphDelta> aligned(const fl_arr_ShapeRow& rows) {
    std::vector<GpuMorphDelta> out(std::size_t(rows.len));
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), rows.ptr, out.size() * sizeof(GpuMorphDelta));
    return out;
}
void checkVertices(std::size_t count) {
    if (count > kMaxVertices) throw std::length_error("VIVID sparse morph: vertex count exceeds budget (16M)");
}
} // namespace

SparseMorphLibrary SparseMorphLibrary::assemble(std::size_t vertexCount, std::vector<std::string> names,
                                                std::vector<GpuMorphDelta> deltas, std::span<const std::int32_t> counts) {
    SparseMorphLibrary result;
    result.vertices_ = vertexCount;
    result.names_ = std::move(names);
    result.deltas_ = std::move(deltas);
    result.ranges_.reserve(counts.size());
    std::uint32_t first = 0;
    for (const std::int32_t count : counts) {
        result.ranges_.push_back({first, std::uint32_t(count), {}});
        first += std::uint32_t(count);
    }
    result.offsets_.resize(vertexCount + 1);
    result.links_.resize(result.deltas_.size());
    const ThreadMemory memory;
    nemi_fdg_shapes_link(items(std::span(result.deltas_)), items(counts), items(std::span(result.offsets_)), items(std::span(result.links_)));
    return result;
}

std::vector<std::int32_t> SparseMorphLibrary::counts() const {
    std::vector<std::int32_t> out;
    out.reserve(ranges_.size());
    for (const GpuMorphRange& range : ranges_) out.push_back(std::int32_t(range.count));
    return out;
}

SparseMorphLibrary SparseMorphLibrary::compile(std::size_t vertexCount, std::vector<MorphTargetInput> targets) {
    checkVertices(vertexCount);
    if (targets.size() > kMaxTargets) throw std::length_error("VIVID sparse morph: target count exceeds budget (4096)");
    std::vector<std::string> names;
    std::vector<std::int32_t> counts;
    std::vector<MorphDelta> all;
    std::unordered_set<std::string> used;
    std::size_t total = 0;
    for (const auto& target : targets) total += target.deltas.size();
    if (total > kMost) throw std::length_error("VIVID sparse morph: total deltas exceed budget");
    all.reserve(total);
    for (auto& target : targets) {
        if (target.name.empty() || target.name.find('\0') != std::string::npos)
            throw std::invalid_argument("VIVID sparse morph: missing/invalid target name");
        if (!used.insert(target.name).second) throw std::invalid_argument("VIVID sparse morph: duplicate target name");
        names.push_back(std::move(target.name));
        counts.push_back(std::int32_t(target.deltas.size()));
        all.insert(all.end(), target.deltas.begin(), target.deltas.end());
    }
    const ThreadMemory memory;
    std::int32_t state[1] = {-1};
    std::vector<GpuMorphDelta> rows(total);
    rows.resize(std::size_t(nemi_fdg_shapes_pack(int(vertexCount), items(std::span(all)), items(std::span(counts)), items(std::span(state)), items(std::span(rows)))));
    check(state[0]);
    return assemble(vertexCount, std::move(names), std::move(rows), counts);
}

SparseMorphLibrary SparseMorphLibrary::copied(std::span<const std::uint32_t> source) const {
    checkVertices(source.size());
    const ThreadMemory memory;
    std::int32_t state[1] = {-1};
    auto many = counts();
    const auto rows = nemi_fdg_shapes_copied(items(gpuDeltas()), items(std::span(many)), int(vertices_), items(source), items(std::span(state)));
    check(state[0]);
    return assemble(source.size(), names_, aligned(rows), many);
}

SparseMorphLibrary SparseMorphLibrary::spread(std::span<const std::uint32_t> triangles, std::span<const MorphSpot> spots) const {
    checkVertices(spots.size());
    for (const std::uint32_t id : triangles)
        if (id >= vertices_) check(1);
    for (const MorphSpot& spot : spots)
        if (spot.triangle >= triangles.size() / 3) check(1);
    const ThreadMemory memory;
    std::int32_t state[1] = {-1};
    auto many = counts();
    const auto rows = nemi_fdg_shapes_spread(items(gpuDeltas()), items(std::span(many)), int(vertices_), items(triangles), items(spots), items(std::span(state)));
    check(state[0]);
    return assemble(spots.size(), names_, aligned(rows), many);
}

SparseMorphLibrary SparseMorphLibrary::doubled(std::span<const std::uint32_t> pairs, std::size_t vertexCount) const {
    checkVertices(vertexCount);
    for (std::size_t i = 0; i < pairs.size(); ++i)
        if (pairs[i] >= vertexCount) check(1);
    const ThreadMemory memory;
    std::int32_t state[1] = {-1};
    auto many = counts();
    const auto rows = nemi_fdg_shapes_doubled(items(gpuDeltas()), items(std::span(many)), items(pairs), int(vertexCount), items(std::span(state)));
    check(state[0]);
    return assemble(vertexCount, names_, aligned(rows), many);
}

SparseMorphLibrary SparseMorphLibrary::merged(std::span<const SparseMorphLibrary* const> sets, std::span<const std::uint32_t> ids,
                                              std::size_t vertexCount) {
    checkVertices(vertexCount);
    if (sets.empty()) check(1);
    std::vector<std::int32_t> counts(sets[0]->targets());
    std::size_t vertices = 0, total = 0;
    for (const SparseMorphLibrary* set : sets) {
        if (set->targets() != counts.size()) check(1);
        for (std::size_t t = 0; t < counts.size(); ++t) counts[t] += std::int32_t(set->ranges_[t].count);
        vertices += set->vertices_;
        total += set->deltas_.size();
    }
    if (ids.size() != vertices) check(1);
    for (const std::uint32_t id : ids)
        if (id >= vertexCount) check(1);
    if (total > 16'000'000) check(3);
    std::vector<std::int32_t> to;
    std::int32_t row = 0;
    for (const std::int32_t count : counts) to.push_back(row), row += count;
    std::vector<GpuMorphDelta> rows(total);
    const ThreadMemory memory;
    for (const SparseMorphLibrary* set : sets) {
        nemi_fdg_shapes_join(items(set->gpuDeltas()), items(set->gpuRanges()), items(ids.first(set->vertices_)), items(std::span(to)), items(std::span(rows)));
        ids = ids.subspan(set->vertices_);
    }
    if (!nemi_fdg_shapes_settle(items(std::span(rows)), items(std::span(counts)))) check(2);
    return assemble(vertexCount, sets[0]->names_, std::move(rows), counts);
}

std::vector<MorphDelta> SparseMorphLibrary::stroke(std::span<const MorphDelta> deltas, std::span<const MorphVec3> source, std::uint32_t center,
                                                   float radius, MorphVec3 offset, bool mirrorX) {
    const std::span points(reinterpret_cast<const float*>(source.data()), source.size() * 3);
    const ThreadMemory memory;
    return copiedAs<MorphDelta>(nemi_fdg_shapes_stroke(items(deltas), items(points), int(center), radius, offset[0], offset[1], offset[2], mirrorX));
}

bool SparseMorphLibrary::findTarget(std::string_view name, std::size_t& index) const noexcept {
    for (std::size_t i = 0; i < names_.size(); ++i) {
        if (names_[i] == name) { index = i; return true; }
    }
    return false;
}

bool SparseMorphLibrary::evaluate(std::span<const MorphVertex> base, std::span<const float> weights, std::span<MorphVertex> output,
                                  bool normalizeDirections) const noexcept {
    if (base.size() != vertices_ || output.size() != vertices_ || weights.size() != targets()) return false;
    const SmallMemory memory;
    return nemi_fdg_shapes_move(items(gpuDeltas()), items(gpuRanges()), items(base), items(weights), items(output), normalizeDirections);
}

bool SparseMorphLibrary::evaluateGather(std::span<const MorphVertex> base, std::span<const float> weights, std::span<MorphVertex> output,
                                        bool normalizeDirections) const noexcept {
    if (base.size() != vertices_ || output.size() != vertices_ || weights.size() != targets()) return false;
    const SmallMemory memory;
    return nemi_fdg_shapes_gather(items(gpuDeltas()), items(gpuVertexOffsets()), items(gpuVertexLinks()), items(base), items(weights), items(output), normalizeDirections);
}

bool SparseMorphLibrary::movePlaces(std::span<const float> weights, std::span<float> places) const noexcept {
    if (places.size() != vertices_ * 3 || weights.size() != targets()) return false;
    const SmallMemory memory;
    return nemi_fdg_shapes_places(items(gpuDeltas()), items(gpuVertexOffsets()), items(gpuVertexLinks()), items(places), items(weights));
}

} // namespace nemi::vivid
