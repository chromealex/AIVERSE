#include "StrataModelAdapter.h"
#include "StrataSourceSeams.h"
#include "StrataCooked.h"
#include <chrono>
#include <cstdio>
#include <filesystem>

#include <cstddef>
#include <cstdint>
#include <set>
#include <utility>
#include <vector>

namespace nemi::render::strata {
static_assert(sizeof(ModelVertex) == 15 * sizeof(float));
constexpr size_t kMostVertices = INT32_MAX / 15;

bool buildModelAsset(const Model& model, const BuildOptions& options,
                     ModelAsset& out, std::string* error,
                     bool allowPreparedRootLods,
                     bool tolerateSourceSeamDefects) {
    if (error) error->clear();
    ModelAsset next;
    // Presentation-only integration: GeometryScene's immutable rigid CPU
    // source is the supported path. Never create independent animated copies.
    const bool modelEligible = model.skins.empty() && model.clips.empty() &&
        !model.vb.valid() && !model.ib.valid() &&
        !model.vertices.empty() && !model.indices.empty();
    const bool hasMutableNodes = [&]() {
        for (const auto& node : model.nodes)
            if (node.runtimeMutable || node.skin >= 0) return true;
        return false;
    }();
    std::vector<uint32_t> marks;
    std::set<size_t> rootMeshes;
    if (allowPreparedRootLods)
        for (const auto& node : model.nodes)
            if (node.mesh >= 0 && size_t(node.mesh) < model.meshes.size())
                rootMeshes.insert(size_t(node.mesh));
    for (size_t mi = 0; mi < model.meshes.size(); ++mi) {
        // After prepareModelUpload, automatically generated LOD alternative
        // meshes are not original sources unless a real Model node uses them.
        if (allowPreparedRootLods && !rootMeshes.count(mi)) continue;
        const auto& mesh = model.meshes[mi];
        for (size_t pi = 0; pi < mesh.primitives.size(); ++pi) {
            const auto& p = mesh.primitives[pi];
            const char* reason = nullptr;
            if (!modelEligible) reason = "requires immutable non-uploaded rigid CPU Model";
            else if (hasMutableNodes || mesh.deformable)
                reason = "mutable/deformable model is not supported";
            else if (!allowPreparedRootLods && !mesh.lods.empty())
                reason = "existing authored/generated mesh LOD must be preserved";
            else if (!p.jointPalette.empty() || p.morphTargets ||
                     !p.variantMaterial.empty())
                reason = "skin, morph or material variants are not supported";
            else if (p.material < 0 || size_t(p.material) >= model.materials.size())
                reason = "invalid material index";
            else {
                const auto& material = model.materials[size_t(p.material)];
                if (material.alpha != AlphaMode::Opaque || material.transparent ||
                    material.shaderGraph)
                    reason = "non-opaque or custom shader material";
            }
            if (!reason && (p.indexCount == 0 || p.indexCount % 3 != 0 ||
                            size_t(p.firstIndex) > model.indices.size() ||
                            size_t(p.indexCount) >
                                model.indices.size() - size_t(p.firstIndex)))
                reason = "invalid primitive index range";
            if (reason) {
                next.skipped.push_back({
                    uint32_t(mi), uint32_t(pi), reason
                });
                continue;
            }
            ModelPrimitiveAsset prepared;
            prepared.mesh = uint32_t(mi);
            prepared.primitive = uint32_t(pi);
            prepared.material = uint32_t(p.material);
            std::string why;
            if (model.vertices.size() > kMostVertices || model.indices.size() > INT32_MAX) why = "invalid Strata input dimensions or build options";
            else buildPart({&model.vertices.front().pos.x, model.vertices.size() * 15}, model.indices, p.firstIndex, p.indexCount,
                           prepared.material, marks, options, prepared.geometry, &why);
            if (!why.empty()) {
                if (error) *error = "mesh=" + std::to_string(mi) + ", primitive=" + std::to_string(pi) + ": " + why;
                return false; // Preserve old output on failure
            }
            next.primitives.push_back(std::move(prepared));
        }
    }
    if(!next.primitives.empty()){
        SourceSeamAudit seamReport{};
        std::string seamError;
        if(!auditModelSourceSeams(model,next,seamReport,&seamError,tolerateSourceSeamDefects)){
            if(error)*error="source-wide seam validation: "+seamError;
            return false; // preserve the caller's previous asset on failure
        }
        next.sourceSeamsCertified=true;
        next.sharedGeometricBoundarySegments=seamReport.matchedSegments;
    }
    out = std::move(next);
    return true;
}

bool SceneStaging::stage(const std::string& key, const Model& model) {
    // Model IDs are unique within a scene and the current GeometryScene
    // owns their lifetime. Refuse duplicate staging instead of rebuilding.
    if (key.empty()) {
        ++stats_.failedSources;
        warnings_.push_back("Strata staging: source key must not be empty");
        return false;
    }
    if (assets_.find(key) != assets_.end()) return true;
    if (model.vertices.size() > limits_.maxVerticesPerSource ||
        model.indices.size() > limits_.maxIndicesPerSource) {
        ++stats_.skippedSources;
        warnings_.push_back("Strata staging skipped '" + key +
                            "': source exceeds staging geometry budget");
        return false;
    }
    ModelAsset built;
    std::string error;
    const bool cooking = bool(cook_.read) || !cook_.writeDirectory.empty();
    const CookKey cookId = cooking ? cookKey(model, options_,
        allowPreparedRootLods_, tolerateSourceSeamDefects_) : CookKey{};
    CookRecord record;
    record.key = key;
    record.file = cook_.readLocation + cookedFilename(key);
    record.signature = cookId.signature;
    for (const auto& n : model.nodes)
        if (n.mesh >= 0 && size_t(n.mesh) < model.meshes.size())
            for (const auto& p : model.meshes[size_t(n.mesh)].primitives) record.triangles += p.indexCount / 3;
    record.status = cooking ? CookRecord::Status::Built : CookRecord::Status::Off;
    auto say = [&](const std::string& line) { if (cook_.log) cook_.log(line); };
    char buf[160];
    bool cooked = false, upgrade = false;
    if (cook_.read) {
        const auto t0 = std::chrono::steady_clock::now();
        std::string bytes, why;
        if (cook_.read(cookedFilename(key), bytes)) {
            record.bytes = bytes.size();
            CookReject reject = CookReject::None;
            CookFileInfo info;
            if (decodeCookedAsset(bytes, cookId, built, &why, &reject, &info)) {
                cooked = true;
                upgrade = info.version<3 && !cook_.cookedOnly;
                record.status = CookRecord::Status::Loaded;
                ++stats_.cookedLoadedSources;
            } else {
                record.reason = why;
                record.previousBuildMs = info.buildMs;
                if (reject == CookReject::Stale) { record.status = CookRecord::Status::Stale; ++stats_.cookedStaleSources; }
                else { record.status = CookRecord::Status::Rejected; ++stats_.cookedRejectedSources; }
                warnings_.push_back("STRATA cooked '" + key + "': " + cookStatusName(record.status) + ": " + why + (cook_.cookedOnly ? "; using original model" : "; building at load"));
            }
        } else {
            record.status = CookRecord::Status::Missing;
            record.reason = "not found: " + record.file;
            ++stats_.cookedMissingSources;
            warnings_.push_back("STRATA cooked '" + key + "': " + record.reason + (cook_.cookedOnly ? "; using original model" : "; building at load"));
        }
        record.readMs = float(std::chrono::duration<double, std::milli>(
            std::chrono::steady_clock::now() - t0).count());
        stats_.cookedLoadMs += record.readMs;
        if (cooked) {
            std::snprintf(buf, sizeof buf, " (%.1f MB, %.1f ms, %llu triangles)", double(record.bytes) / 1048576.0,
                          double(record.readMs), (unsigned long long)record.triangles);
            say("STRATA cook " + key + ": loaded " + record.file + buf);
        }
    }
    if (!cooked && cook_.cookedOnly) {
        if (!cook_.read) {
            record.status = CookRecord::Status::Missing;
            record.reason = "no archive reader";
            ++stats_.cookedMissingSources;
        }
        ++stats_.skippedSources;
        say("STRATA cook " + key + ": " + record.reason + ", using original model");
        cookRecords_.push_back(std::move(record));
        return false;
    }
    if (!cooked) {
        if (cooking) {
            std::string estimate;
            if (record.previousBuildMs > 0) {
                std::snprintf(buf, sizeof buf, "~%.0f s (last cook)", double(record.previousBuildMs) / 1000.0);
                estimate = buf;
            } else {
                std::snprintf(buf, sizeof buf, "%llu triangles, can take minutes", (unsigned long long)record.triangles);
                estimate = buf;
            }
            say("STRATA cook " + key + ": " + cookStatusName(record.status) +
                (record.reason.empty() ? std::string() : ": " + record.reason) + ", rebuilding (" + estimate + ")");
        }
        const auto t0 = std::chrono::steady_clock::now();
        if (!buildModelAsset(model, options_, built, &error,
                             allowPreparedRootLods_, tolerateSourceSeamDefects_)) {
            ++stats_.failedSources;
            warnings_.push_back("Strata staging failed '" + key + "': " + error);
            record.reason += (record.reason.empty() ? "" : "; ") + std::string("build failed: ") + error;
            cookRecords_.push_back(std::move(record));
            return false;
        }
        record.buildMs = float(std::chrono::duration<double, std::milli>(
            std::chrono::steady_clock::now() - t0).count());
        stats_.buildMs += record.buildMs;
        if (cooking) {
            std::snprintf(buf, sizeof buf, "%.1f s", double(record.buildMs) / 1000.0);
            say("STRATA cook " + key + ": built in " + buf);
        }
    }
    stats_.skippedPrimitives += uint32_t(built.skipped.size());
    if (built.primitives.empty()) {
        ++stats_.skippedSources;
        record.reason += (record.reason.empty() ? "" : "; ") + std::string("no eligible primitives");
        if (!built.skipped.empty()) record.reason += " (" + built.skipped.front().reason + ")";
        cookRecords_.push_back(std::move(record));
        return false;
    }
    if(!built.sourceSeamsCertified){
        cookRecords_.push_back(record);
        ++stats_.failedSources;
        warnings_.push_back("Strata staging '" + key +
            "': cross-material/source seam topology is not certified");
        return false;
    }
    for (const auto& primitive : built.primitives) {
        // A new builder is REQUIRED to supply exact seam certification
        // before this asset is ever used by production STRATA. Raw legacy
        // GPU/direct test fixtures can still use their separate APIs.
        if(!primitive.geometry.seamCertified) {
            cookRecords_.push_back(record);
            ++stats_.failedSources;
            warnings_.push_back("Strata staging '" + key +
                "': LOD seam topology is not certified; retain Legacy");
            return false;
        }
    }
    for (const auto& primitive : built.primitives) {
        ++stats_.stagedPrimitives;
        stats_.clusterNodes += primitive.geometry.nodes.size();
        stats_.meshlets += primitive.geometry.meshlets.size();
        stats_.indexBytes += primitive.geometry.indices.size() * sizeof(uint32_t);
        ++stats_.seamCertifiedPrimitives;
        stats_.seamRejectedParents += primitive.geometry.seamRejectedParents;
    }
    stats_.crossMaterialMatchedSeams+=
        built.sharedGeometricBoundarySegments;
    ++stats_.crossMaterialCertifiedSources;
    if ((!cooked || upgrade) && !cook_.writeDirectory.empty() && !cook_.cookedOnly) {
        std::string why;
        const auto path = (std::filesystem::path(cook_.writeDirectory) / cookedFilename(key)).string();
        if (writeCookedAsset(path, built, cookId, record.buildMs, &why)) {
            ++stats_.cookedWrittenSources;
            record.written = true;
            say("STRATA cook " + key + ": written " + path);
        } else {
            record.writeError = why;
            warnings_.push_back("STRATA cook '" + key + "': " + why);
            say("STRATA cook " + key + ": write failed: " + why);
        }
    }
    // Leaf meshlet tables (local vertex lists, packed triangles) serve
    // mesh-shader/GPU-cluster paths and the cook file; the CPU-selected and
    // indexed STRATA routes never read them at run time.
    if (!retainMeshlets_)
        for (auto& primitive : built.primitives) {
            std::vector<uint32_t>().swap(primitive.geometry.meshletVertices);
            std::vector<uint8_t>().swap(primitive.geometry.meshletTriangles);
        }
    assets_.emplace(key, std::move(built));
    ++stats_.stagedSources;
    cookRecords_.push_back(std::move(record));
    return true;
}

const char* cookStatusName(CookRecord::Status status) {
    switch (status) {
    case CookRecord::Status::Off: return "off";
    case CookRecord::Status::Loaded: return "loaded";
    case CookRecord::Status::Missing: return "missing";
    case CookRecord::Status::Stale: return "stale";
    case CookRecord::Status::Rejected: return "rejected";
    case CookRecord::Status::Built: return "built";
    }
    return "?";
}

void prepareStrataOnlySource(Model& model) {
    if (model.uploadPrepared) return;
    model.batching.autoLod = false;
    prepareModelUpload(model);
    using Policy = Model::Batching::GeometryPoolPolicy;
    if (model.batching.geometryPoolPolicy == Policy::Inherit)
        model.batching.geometryPoolPolicy = Policy::AllowRigidLods;
}

void SceneStaging::clear() {
    assets_.clear();
    warnings_.clear();
    cookRecords_.clear();
    stats_ = {};
}

size_t SceneStaging::discardArchivedCpuIndices(const std::string& key) {
    const auto it=assets_.find(key);
    if(it==assets_.end())return 0;
    size_t released=0;
    for(auto& entry:it->second.primitives)
        released+=entry.geometry.discardCpuIndexPayload();
    return released;
}

const ModelAsset* SceneStaging::find(const std::string& key) const {
    const auto found = assets_.find(key);
    return found == assets_.end() ? nullptr : &found->second;
}

} // namespace nemi::render::strata
