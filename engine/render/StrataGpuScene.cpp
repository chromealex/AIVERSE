// The rows are made in engine/fledge/strata_gpu_rows.fdg.
#include "StrataGpuScene.h"
#include "engine/fledge/Call.h"

#include <cmath>
#include <cstring>
#include <limits>
#include <set>
#include <utility>

namespace nemi::render::strata {
using namespace fledge::detail;
namespace {
bool fail(std::string* error, const char* reason) {
    if (error) *error = reason;
    return false;
}
template <class T> fl_arr_int words(const std::vector<T>& list) {
    return {reinterpret_cast<int32_t*>(const_cast<T*>(list.data())), int64_t(list.size() * (sizeof(T) / 4))};
}
template <class T> fl_arr_f32 numbers(const std::vector<T>& list) {
    return {reinterpret_cast<float*>(const_cast<T*>(list.data())), int64_t(list.size() * (sizeof(T) / 4))};
}
GpuRowsPlan planOf(const ModelAsset& source, uint64_t& clusters, uint64_t& roots) {
    clusters = roots = 0;
    for (const auto& p : source.primitives) clusters += p.geometry.nodes.size(), roots += p.geometry.roots.size();
    return nemi_fdg_gpu_rows_plan(int32_t(source.primitives.size()), int64_t(clusters), int64_t(roots));
}
fl_arr_int rowsOf(std::vector<uint8_t>& payload) { return {reinterpret_cast<int32_t*>(payload.data()), int64_t(payload.size() / 4)}; }
} // namespace

bool packGpuMetadata(const ModelAsset& source, std::vector<uint8_t>& out,
                     std::string* error) {
    if (error) error->clear();
    if (source.primitives.empty() || source.primitives.size() > 65536)
        return fail(error, "Strata GPU metadata requires 1..65536 primitives");
    std::set<std::pair<uint32_t, uint32_t>> uniquePrimitives;
    const ThreadMemory memory;
    for (const ModelPrimitiveAsset& p : source.primitives) {
        const Asset& g = p.geometry;
        if (!validate(g.nodes, g.roots) || g.bounds.size() != g.nodes.size())
            return fail(error, "invalid Strata GPU cluster tree");
        if (!uniquePrimitives.insert({p.mesh, p.primitive}).second ||
            p.material != g.nodes.front().materialGroup)
            return fail(error, "duplicate Strata primitive or inconsistent material");
        if (g.indices.size() > kMost ||
            !nemi_fdg_gpu_rows_good(words(g.nodes), numbers(g.nodes), view(g.roots), numbers(g.bounds), int32_t(g.indices.size()), int32_t(p.material)))
            return fail(error, "invalid Strata GPU bounds, index range or material");
    }
    uint64_t clusters = 0, roots = 0;
    const GpuRowsPlan plan = planOf(source, clusters, roots);
    if (!plan.words) return fail(error, "Strata GPU metadata payload too large");
    std::vector<uint8_t> payload(size_t(plan.words) * 4);
    nemi_fdg_gpu_rows_head(plan, int32_t(source.primitives.size()), int32_t(clusters), int32_t(roots), rowsOf(payload));
    uint32_t nextNode = 0, nextRoot = 0;
    for (size_t i = 0; i < source.primitives.size(); ++i) {
        const auto& p = source.primitives[i];
        const Asset& g = p.geometry;
        const uint32_t about[5]{p.mesh, p.primitive, p.material, nextNode, nextRoot};
        nemi_fdg_gpu_rows_put(plan, int32_t(i), view(about), words(g.nodes), words(g.bounds), view(g.roots), rowsOf(payload));
        nextNode += uint32_t(g.nodes.size());
        nextRoot += uint32_t(g.roots.size());
    }
    out = std::move(payload);
    return true;
}

bool GpuMetadataScene::stage(gfx::Device& dev, const std::string& sourceKey,
                             const Model& model, const ModelAsset& asset) {
    if (sourceKey.empty()) {
        ++stats_.failed;
        warnings_.push_back("Strata GPU metadata: empty source key");
        return false;
    }
    if (auto it = entries_.find(sourceKey); it != entries_.end()) {
        // Never overwrite live metadata while GPU might reference it. The
        // scene owner must explicitly shutdown/reload for a newer revision.
        if (findCasterMetadata(sourceKey, model, asset).valid()) return true;
        ++stats_.failed;
        warnings_.push_back("Strata GPU metadata: source changed; reload required: " + sourceKey);
        return false;
    }
    // Original Model GPU geometry must already belong to the EXISTING pool.
    // Dedicated/source-cluster paths keep normal rendering; no second pool.
    if ((dev.info().backend != gfx::Backend::Metal &&
         dev.info().backend != gfx::Backend::Vulkan) ||
        !dev.supportsCompute() || !model.geometryPoolPage ||
        !model.vb.valid() || !model.ib.valid() || model.vb != model.ib ||
        !model.gpuPoolVertexBytes || !model.gpuPoolIndexBytes) {
        ++stats_.declined;
        return false;
    }
    std::vector<uint8_t> payload;
    std::string reason;
    if (!packGpuMetadata(asset, payload, &reason)) {
        ++stats_.failed;
        warnings_.push_back("Strata GPU metadata '" + sourceKey + "': " + reason);
        return false;
    }
    uint64_t indexCount = 0;
    for (const auto& primitive : asset.primitives) {
        indexCount += primitive.geometry.indices.size();
        if (indexCount > std::numeric_limits<uint32_t>::max())
            break;
    }
    if (payload.size() > limits_.maxSourceBytes ||
        stats_.bytes > limits_.maxSceneBytes ||
        payload.size() > limits_.maxSceneBytes - stats_.bytes) {
        ++stats_.declined;
        return false;
    }
    const uint64_t requestedIndexBytes = indexCount * sizeof(uint32_t);
    if (!indexCount || indexCount > std::numeric_limits<uint32_t>::max() ||
        requestedIndexBytes > limits_.maxSourceIndexBytes ||
        requestedIndexBytes > limits_.maxSceneIndexBytes ||
        stats_.indexBytes > limits_.maxSceneIndexBytes ||
        requestedIndexBytes > limits_.maxSceneIndexBytes - stats_.indexBytes) {
        ++stats_.indexDeclined;
        return false;
    }

    // Cache the exact union from the validated immutable staging source.
    std::vector<ClusterBounds> localBounds;
    localBounds.reserve(asset.primitives.size());
    for (const auto& primitive : asset.primitives) {
        const auto& bounds = primitive.geometry.bounds;
        if (bounds.empty()) { ++stats_.failed; return false; }
        ClusterBounds united = bounds.front();
        for (const auto& bound : bounds) {
            for (uint32_t axis = 0; axis < 3; ++axis) {
                if (bound.min[axis] < united.min[axis]) united.min[axis] = bound.min[axis];
                if (bound.max[axis] > united.max[axis]) united.max[axis] = bound.max[axis];
            }
        }
        localBounds.push_back(united);
    }
    std::vector<uint32_t> indices;
    indices.reserve(size_t(indexCount));
    for (const auto& primitive : asset.primitives)
        indices.insert(indices.end(), primitive.geometry.indices.begin(),
                       primitive.geometry.indices.end());

    // All requested indices must fit into the source's current, shared pool
    // page. This uses no Strata vertex or GPU geometry pool allocation.
    GeometryPoolIndexSpan span;
    if (!uploadAuxiliaryGeometryIndices(dev, model, indices.data(),
                                         indices.size(), span)) {
        ++stats_.indexDeclined;
        return false;
    }

    // Version 2 contains actual pooled GPU first-index offsets. Version 1
    // remains a pure CPU/local metadata format, never drawable. The metadata
    // and sidecar belong to one staged source lifetime and geometryRevision.
    std::vector<uint32_t> counts;
    for (const auto& primitive : asset.primitives) counts.push_back(uint32_t(primitive.geometry.indices.size()));
    uint64_t clusters = 0, roots = 0;
    if (!nemi_fdg_gpu_rows_place(planOf(asset, clusters, roots), span.firstIndex, view(counts), rowsOf(payload))) {
        releaseAuxiliaryGeometryIndices(dev, span);
        ++stats_.indexFailed;
        return false;
    }

    gfx::BufferDesc desc;
    desc.type = gfx::BufferType::Storage;
    desc.usage = gfx::Usage::Immutable;
    desc.size = payload.size();
    desc.data = payload.data();
    desc.label = "Strata experimental GPU cluster metadata + pooled indices (no draws)";
    const gfx::BufferHandle h = dev.createBuffer(desc);
    if (!h.valid()) {
        releaseAuxiliaryGeometryIndices(dev, span);
        ++stats_.failed;
        warnings_.push_back("Strata GPU metadata upload failed: " + sourceKey);
        return false;
    }
    Entry record;
    record.metadata = h;
    record.indices = std::move(span);
    record.source = &model;
    record.asset = &asset;
    record.sourceRevision = model.geometryRevision;
    record.sourceVb = model.vb;
    record.sourceIb = model.ib;
    record.bytes = payload.size();
    record.localBounds = std::move(localBounds);
    entries_.emplace(sourceKey, std::move(record));
    ++stats_.sources;
    ++stats_.indexedSources;
    stats_.bytes += payload.size();
    stats_.indexBytes += requestedIndexBytes;
    return true;
}

gfx::BufferHandle GpuMetadataScene::find(const std::string& key,
                                         const Model& model) const {
    const auto it = entries_.find(key);
    if (it == entries_.end()) return {};
    const Entry& e = it->second;
    return e.source == &model && model.geometryPoolPage &&
           model.geometryRevision == e.sourceRevision &&
           model.vb == e.sourceVb && model.ib == e.sourceIb &&
           model.vb.valid() && model.ib.valid() &&
           auxiliaryGeometryIndicesValidFor(e.indices, model)
           ? e.metadata : gfx::BufferHandle{};
}

gfx::BufferHandle GpuMetadataScene::findCasterMetadata(const std::string& key,
        const Model& model,const ModelAsset& asset)const {
    const auto it=entries_.find(key);
    return it!=entries_.end()&&it->second.asset==&asset?find(key,model):gfx::BufferHandle{};
}

bool GpuMetadataScene::localClusterBounds(const std::string& key,
        const Model& model, const ModelAsset& asset, uint32_t primitive,
        ClusterBounds& out) const {
    const auto it = entries_.find(key);
    if (it == entries_.end() || !findCasterMetadata(key, model, asset).valid() ||
        primitive >= it->second.localBounds.size()) return false;
    out = it->second.localBounds[primitive];
    return true;
}

bool GpuMetadataScene::worldClusterBounds(const std::string& key,
        const Model& model, const ModelAsset& asset, uint32_t primitive,
        const float (&objectToWorld)[16], spatial::GpuBounds& out) const {
    ClusterBounds bounds;
    if (!localClusterBounds(key, model, asset, primitive, bounds)) return false;
    spatial::GpuBounds local{};
    for (size_t axis=0; axis<3; ++axis) {
        local.lo[axis]=bounds.min[axis];
        local.hi[axis]=bounds.max[axis];
    }
    return spatial::affineWorldBounds(local, objectToWorld, out);
}

bool GpuMetadataScene::indexBinding(const std::string& key,
                                    const Model& model,
                                    IndexBinding& out) const {
    const auto it = entries_.find(key);
    if (it == entries_.end() || !find(key, model).valid()) return false;
    const auto& span = it->second.indices;
    IndexBinding binding;
    binding.buffer = span.buffer;
    binding.firstIndex = span.firstIndex;
    binding.indexCount = span.indexCount;
    binding.baseVertex = int32_t(model.gpuBaseVertex);
    out = binding;
    return true;
}

void GpuMetadataScene::shutdown(gfx::Device& dev) {
    for (auto& [key, entry] : entries_) {
        if (entry.metadata.valid()) dev.destroyBuffer(entry.metadata);
        // Index spans are borrowed from the ORIGINAL shared Model page.
        // Release them before GeometryScene releases that Model.
        releaseAuxiliaryGeometryIndices(dev, entry.indices);
    }
    entries_.clear();
    warnings_.clear();
    stats_ = {};
}
} // namespace nemi::render::strata
