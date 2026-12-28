// Calls engine/fledge/strata.fdg.
#include "StrataBuilder.h"
#include "StrataSeamTopology.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <cmath>
#include <utility>

namespace nemi::render::strata {
using namespace fledge::detail;
namespace {

bool fail(std::string* error, const char* why) {
    if (error) *error = why;
    return false;
}

// The numbers of records that lie `stride` bytes apart, one after the other.
const float* packed(const float* from, size_t count, size_t stride, size_t width, std::vector<float>& memory) {
    if (stride == width * sizeof(float)) return from;
    memory.resize(count * width);
    for (size_t i = 0; i < count; ++i)
        std::memcpy(&memory[i * width], reinterpret_cast<const uint8_t*>(from) + i * stride, width * sizeof(float));
    return memory.data();
}

} // namespace

bool build(const BuildInput& input, const BuildOptions& options, Asset& out, std::string* error) {
    if (error) error->clear();
    if (!input.indices || !input.positions || input.indexCount > 128000000 || input.vertexCount > 40000000 ||
        input.positionStride < 12 || input.positionStride % 4 || input.positionStride > 4096 ||
        options.maxVertices > 255 || options.maxTriangles > 512 || options.childrenPerNode > 8 || options.maxLevels > 16)
        return fail(error, "invalid Strata input dimensions or build options");
    const size_t width = input.attributeComponents;
    if (input.attributes ? !input.attributeWeights || width < 1 || width > 32 || input.attributeStride < width * sizeof(float) ||
                               input.attributeStride % sizeof(float) || input.attributeStride > 4096
                         : input.attributeWeights || width || input.attributeStride)
        return fail(error, input.attributes ? "invalid vertex attribute layout" : "incomplete vertex attribute layout");

    std::vector<float> points, values;
    const float* positions = packed(input.positions, input.vertexCount, input.positionStride, 3, points);
    const float* attributes = width ? packed(input.attributes, input.vertexCount, input.attributeStride, width, values) : nullptr;
    const ThreadMemory memory;
    const StrataOptions wanted{.points = int32_t(options.maxVertices),
                               .triangles = int32_t(options.maxTriangles),
                               .children = int32_t(options.childrenPerNode),
                               .levels = int32_t(options.maxLevels),
                               .ratio = options.targetRatio,
                               .error = options.relativeError};
    fl_arr_int row{};
    if (nemi_fdg_strata_build({reinterpret_cast<decimate_Point*>(const_cast<float*>(positions)), int64_t(input.vertexCount)},
                              view(std::span(input.indices, input.indexCount)),
                              view(std::span(attributes, width * input.vertexCount)),
                              view(std::span(input.attributeWeights, width)), wanted, &row))
        return fail(error, nemi_fdg_error());

    const int32_t* at = row.ptr;
    const auto next = [&at](size_t count) { return std::span(std::exchange(at, at + count), count); };
    const auto number = [](int32_t bits) { return std::bit_cast<float>(bits); };
    const auto sizes = next(7);
    Asset asset;
    for (int32_t i = 0; i < sizes[0]; ++i) {
        const auto n = next(11);
        asset.nodes.push_back({uint32_t(n[0]), uint32_t(n[1]), uint32_t(n[2]), uint32_t(n[3]), input.materialGroup, number(n[4]), true});
        asset.bounds.push_back({{number(n[5]), number(n[6]), number(n[7])}, {number(n[8]), number(n[9]), number(n[10])}});
    }
    const auto roots = next(size_t(sizes[1])), indices = next(size_t(sizes[2]));
    asset.roots.assign(roots.begin(), roots.end());
    asset.indices.assign(indices.begin(), indices.end());
    for (int32_t i = 0; i < sizes[3]; ++i) {
        const auto leaf = next(5);
        asset.meshlets.push_back({uint32_t(leaf[0]), uint32_t(leaf[1]), uint32_t(leaf[2]), uint32_t(leaf[3]), uint32_t(leaf[4])});
    }
    const auto leafPoints = next(size_t(sizes[4])), corners = next(size_t(sizes[5]));
    asset.meshletVertices.assign(leafPoints.begin(), leafPoints.end());
    asset.meshletTriangles.assign(corners.begin(), corners.end());
    asset.seamRejectedParents = uint32_t(sizes[6]);
    asset.seamCertified = true; // the audit is part of the building
    out = std::move(asset);
    return true;
}

bool sameSeamContour(const uint32_t* original, size_t originalIndexCount, const uint32_t* candidate, size_t candidateIndexCount,
                     std::string* error) {
    if (error) error->clear();
    const ThreadMemory memory;
    const auto list = [](const uint32_t* indices, size_t count) { return view(std::span(indices, indices && count <= kMost ? count : 0)); };
    return !nemi_fdg_strata_same_contour(list(original, originalIndexCount), list(candidate, candidateIndexCount)) ||
           fail(error, nemi_fdg_error());
}

bool auditSeamHierarchy(const Asset& asset, SeamAudit& report, std::string* error) {
    if (error) error->clear();
    if (asset.indices.empty() || asset.indices.size() > kMost || asset.bounds.size() != asset.nodes.size() ||
        !validate(asset.nodes, asset.roots))
        return fail(error, "seam audit requires complete live LOD hierarchy");
    std::vector<uint32_t> nodes;
    for (const auto& n : asset.nodes) nodes.insert(nodes.end(), {n.firstChild, n.childCount, n.firstIndex, n.indexCount});
    const ThreadMemory memory;
    int64_t counts[3]{};
    if (nemi_fdg_strata_audit(view(nodes), view(asset.indices), {counts, 3})) return fail(error, nemi_fdg_error());
    report = {uint32_t(counts[0]), uint32_t(counts[1]), uint64_t(counts[2])};
    return true;
}

} // namespace nemi::render::strata
