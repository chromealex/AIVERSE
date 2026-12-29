// Calls engine/fledge/mesh_merge.fdg for the lists of vertices and indices.
#include "ModelMerge.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <tuple>

namespace nemi::render {
namespace {
using namespace fledge::detail;
static_assert(sizeof(ModelVertex) == 60 && sizeof(mat4) == sizeof(::mat4));
fl_arr_u32 words(std::span<const ModelVertex> list) { return {reinterpret_cast<uint32_t*>(const_cast<ModelVertex*>(list.data())), int64_t(list.size() * 15)}; }
fl_arr_f32 numbers(std::span<const ModelVertex> list) { return {reinterpret_cast<float*>(const_cast<ModelVertex*>(list.data())), int64_t(list.size() * 15)}; }
::mat4 given(const mat4& m) {
    ::mat4 out;
    std::memcpy(&out, m.m, sizeof out);
    return out;
}
// The vertices that a part uses, from the lowest to the highest one.
struct Used { uint32_t first = 0, count = 0; };
Used usedBy(const Model& m, const Primitive& p) {
    if (size_t(p.firstIndex) + p.indexCount > m.indices.size()) throw std::out_of_range("model merge: indices of a part");
    const VertexRange r = nemi_fdg_merge_range(view(m.indices), int32_t(p.firstIndex), int32_t(p.indexCount));
    if (r.high >= int64_t(m.vertices.size()) || r.low < 0) throw std::out_of_range("model merge: vertex of a part");
    return {uint32_t(r.low), uint32_t(r.high - r.low + 1)};
}
float det3(const mat4& w) {
    return w.at(0,0) * (w.at(1,1) * w.at(2,2) - w.at(1,2) * w.at(2,1)) - w.at(0,1) * (w.at(1,0) * w.at(2,2) - w.at(1,2) * w.at(2,0)) +
           w.at(0,2) * (w.at(1,0) * w.at(2,1) - w.at(1,1) * w.at(2,0));
}
}

namespace {
bool paletteStateEqual(const Material& a, const Material& b) {
    // This palette contract has no Model parameter and compares raw slot
    // indices. Procedural generations must use ordinary checked draws.
    if (a.macro.mode!=macro::MaterialMode::Off || b.macro.mode!=macro::MaterialMode::Off ||
        a.macroParticleMix.material>=0 || b.macroParticleMix.material>=0 ||
        a.proceduralGraphPins || b.proceduralGraphPins ||
        a.shaderGraph || b.shaderGraph || a.alpha != AlphaMode::Opaque || b.alpha != AlphaMode::Opaque ||
        a.transparent || b.transparent) return false;
    auto state = [](const Material& m) {
        return std::make_tuple(m.shading, m.normalScale, m.occlusionStrength,
            m.emissive.x, m.emissive.y, m.emissive.z, m.emissiveStrength,
            m.doubleSided, m.vertexOcclusion, m.backOcclusion, m.vertexColors,
            m.castShadow, m.receiveShadow, m.team, m.teamStrength,
            m.baseTex, m.mrTex, m.normalTex, m.occlusionTex, m.emissiveTex, m.teamTex,
            m.uvOffset.x, m.uvOffset.y, m.uvScale.x, m.uvScale.y, m.uvRotation,
            m.fixedLight.x, m.fixedLight.y, m.fixedLight.z, m.fixedLight.w, m.thinTransmission, m.shadowDiffusion, m.fixedShade.x, m.fixedShade.y,
            m.sssStrength, m.sssColor.x, m.sssColor.y, m.sssColor.z, m.sssScale, m.sssThickness, m.humanProfile.x, m.humanProfile.y, m.eyeOptics.x, m.eyeOptics.y, m.eyeOptics.z, m.eyeOptics.w);
    };
    return state(a) == state(b) && a.subsurface == b.subsurface;
}
}

bool materialBatchCompatible(const MeshDef& mesh, const MaterialBatch& batch, const std::vector<Material>& materials) {
    if (!batch.primitive.indexCount || batch.parts.size() < 2 || materials.size() > kMaxMaterialPalette) return false;
    const int reference = batch.primitive.material;
    if (reference < 0 || size_t(reference) >= materials.size()) return false;
    for (size_t i : batch.parts) {
        if (i >= mesh.primitives.size()) return false;
        const int id = mesh.primitives[i].material;
        if (id < 0 || size_t(id) >= materials.size() || !paletteStateEqual(materials[size_t(reference)], materials[size_t(id)])) return false;
    }
    return true;
}

size_t prepareMaterialBatches(Model& m) {
    if (m.bspVisibility || m.vertices.empty() || m.indices.empty() || m.vb.valid() || m.ib.valid() || m.geometry ||
        !m.materialTechniques.bySource.empty() || !m.variants.empty() || !m.skins.empty() || m.materials.size() > kMaxMaterialPalette) return 0;
    // weights[0] is spare only in rigid models. Shared vertices may also belong to another mesh.
    for (const auto& mesh : m.meshes) {
        if (mesh.deformable || !mesh.materialBatches.empty()) return 0;
        for (const auto& p : mesh.primitives)
            if (!p.jointPalette.empty() || p.morphTargets || !p.variantMaterial.empty()) return 0;
    }
    std::vector<uint32_t> parts; // of all batches: first index, indices, material
    size_t covered = 0, added = 0;
    for (auto& mesh : m.meshes) {
        std::vector<MaterialBatch> groups;
        for (size_t i = 0; i < mesh.primitives.size(); ++i) {
            const auto& p = mesh.primitives[i];
            if (!p.indexCount || p.material < 0 || size_t(p.material) >= m.materials.size()) continue;
            const auto& mat = m.materials[size_t(p.material)];
            if (!paletteStateEqual(mat, mat)) continue;
            auto group = std::find_if(groups.begin(), groups.end(), [&](const MaterialBatch& g) {
                return p.lightmapUv == g.primitive.lightmapUv && paletteStateEqual(mat, m.materials[size_t(g.primitive.material)]);
            });
            if (group == groups.end()) {
                MaterialBatch b; b.primitive = p; b.parts.push_back(i); groups.push_back(std::move(b));
            } else group->parts.push_back(i);
        }
        for (auto& group : groups) {
            if (group.parts.size() < 2) continue;
            auto& batch = group.primitive;
            batch.firstIndex = uint32_t(m.indices.size() + added); batch.indexCount = 0;
            batch.firstVertex = 0; batch.vertexCount = 0; batch.shadowBatched = false;
            for (size_t i : group.parts) {
                const auto& p = mesh.primitives[i];
                batch.boundsMin = min3(batch.boundsMin, p.boundsMin); batch.boundsMax = max3(batch.boundsMax, p.boundsMax);
                if (size_t(p.firstIndex) + p.indexCount > m.indices.size()) throw std::out_of_range("material batches: indices of a part");
                parts.insert(parts.end(), {p.firstIndex, p.indexCount, uint32_t(p.material)});
                batch.indexCount += p.indexCount;
            }
            added += batch.indexCount;
            covered += group.parts.size(); mesh.materialBatches.push_back(std::move(group));
        }
    }
    if (parts.empty()) return 0;
    const ThreadMemory memory;
    const fl_arr_int all = nemi_fdg_merge_materials(words(m.vertices), view(m.indices), view(parts));
    if (all.len < 1) throw std::out_of_range(std::string("material batches: ") + nemi_fdg_error());
    const auto* copies = reinterpret_cast<const uint32_t*>(all.ptr) + 1;
    const size_t vertices = m.vertices.size(), twice = size_t(all.ptr[0]);
    m.vertices.resize(vertices + twice);
    for (size_t i = 0; i < twice; ++i) m.vertices[vertices + i] = m.vertices[copies[i]];
    // A copy has the material of the part that needed it.
    size_t at = 0;
    m.indices.insert(m.indices.end(), copies + twice, reinterpret_cast<const uint32_t*>(all.ptr) + all.len);
    for (size_t part = 0; part < parts.size(); part += 3)
        for (uint32_t i = 0; i < parts[part + 1]; ++i, ++at)
            if (const uint32_t v = copies[twice + at]; v >= vertices) m.vertices[v].weights[0] = uint8_t(parts[part + 2]);
    return covered;
}

bool shadowBatchCompatible(const MeshDef& mesh, const std::vector<Material>& materials) {
    if (!mesh.shadowBatch.indexCount || materials.empty()) return false;
    auto material = [&](int i) -> const Material& { return materials[size_t(std::clamp(i, 0, int(materials.size()) - 1))]; };
    const bool sided = material(mesh.shadowBatch.material).doubleSided;
    for (const auto& p : mesh.primitives) if (p.shadowBatched) {
        const auto& mt = material(p.material);
        if (mt.alpha != AlphaMode::Opaque || !mt.castShadow || mt.transparent || mt.shaderGraph || mt.doubleSided != sided) return false;
    }
    return true;
}

size_t prepareShadowBatches(Model& m) {
    if (m.vertices.empty() || m.indices.empty() || m.vb.valid() || m.ib.valid() ||
        m.geometry || !m.variants.empty() || !m.skins.empty()) return 0;
    size_t covered = 0;
    for (auto& mesh : m.meshes) {
        if (mesh.shadowBatch.indexCount || mesh.deformable) continue;
        if (std::any_of(mesh.primitives.begin(), mesh.primitives.end(), [](const Primitive& p) {
            return !p.jointPalette.empty() || p.morphTargets > 0 || !p.variantMaterial.empty();
        })) continue;
        std::vector<size_t> groups[2];
        for (size_t i = 0; i < mesh.primitives.size(); ++i) {
            const auto& p = mesh.primitives[i];
            if (!p.indexCount || p.material < 0 || size_t(p.material) >= m.materials.size()) continue;
            const auto& mt = m.materials[size_t(p.material)];
            if (mt.alpha == AlphaMode::Opaque && mt.castShadow && !mt.transparent && !mt.shaderGraph)
                groups[mt.doubleSided ? 1 : 0].push_back(i);
        }
        // MeshDef has one shadow batch: choose the face-culling group saving the most draws.
        auto& group = groups[groups[1].size() > groups[0].size() ? 1 : 0];
        if (group.size() < 2) continue;
        std::sort(group.begin(), group.end(), [&](size_t a, size_t b) {
            return mesh.primitives[a].firstIndex < mesh.primitives[b].firstIndex;
        });
        Primitive batch;
        batch.material = mesh.primitives[group[0]].material;
        batch.firstIndex = mesh.primitives[group[0]].firstIndex;
        batch.boundsMin = {1e30f, 1e30f, 1e30f}; batch.boundsMax = {-1e30f, -1e30f, -1e30f};
        bool contiguous = true;
        for (size_t i : group) {
            const auto& p = mesh.primitives[i];
            contiguous &= p.firstIndex == batch.firstIndex + batch.indexCount;
            batch.indexCount += p.indexCount;
            batch.boundsMin = min3(batch.boundsMin, p.boundsMin);
            batch.boundsMax = max3(batch.boundsMax, p.boundsMax);
        }
        if (!contiguous) {
            batch.firstIndex = uint32_t(m.indices.size());
            m.indices.reserve(m.indices.size() + batch.indexCount);
            for (size_t i : group) {
                const auto& p = mesh.primitives[i];
                for (uint32_t j = 0; j < p.indexCount; ++j) m.indices.push_back(m.indices[p.firstIndex + j]);
            }
        }
        mesh.shadowBatch = std::move(batch);
        for (size_t i : group) mesh.primitives[i].shadowBatched = true;
        covered += group.size();
    }
    return covered;
}

ModelMergeResult mergeStaticPrimitives(Model& m, const ModelMergeOptions& o) {
    ModelMergeResult r;
    auto skip = [&](const char* why) { r.reason = why; return r; };
    if (m.vertices.empty() || m.indices.empty()) return skip("no CPU geometry (merge before uploadModel)");
    if (!m.skins.empty() || !m.clips.empty()) return skip("skinned or animated");
    if (m.bspVisibility) return skip("BSP visibility refers to original primitives");
    // Preserve canonical surface charts until a MACRO-aware remapping exists.
    for (const auto& material:m.materials)
        if (material.macro.mode!=macro::MaterialMode::Off || material.macroParticleMix.material>=0) return skip("MACRO surface identity");
    if (!m.materialTechniques.bySource.empty()) return skip("material techniques");
    if (!m.variants.empty()) return skip("material variants");
    if (m.geometry) return skip("built geometry data (clusters, occluders)");
    const float3 extent = m.boundsMax - m.boundsMin;
    if (!(std::max({extent.x, extent.y, extent.z}) <= o.maxExtent)) return skip("larger than maxExtent");
    for (const auto& mesh : m.meshes) {
        if (!mesh.lods.empty()) return skip("mesh LODs");
        if (!mesh.materialBatches.empty()) return skip("prepared material batches");
        for (const auto& p : mesh.primitives)
            if (!p.jointPalette.empty() || p.morphTargets > 0 || !p.variantMaterial.empty()) return skip("skinned, morphing or variant primitives");
    }
    // A protected node also protects its descendants. This is necessary for
    // articulated/detachable pieces, editor gizmos and authored transform pivots.
    std::vector<bool> protectedNodes(m.nodes.size(), false);
    for (size_t n = 0; n < m.nodes.size(); ++n) {
        int current = int(n);
        for (size_t hops = 0; current >= 0 && size_t(current) < m.nodes.size() && hops < m.nodes.size(); ++hops) {
            const Node& ancestor = m.nodes[size_t(current)];
            if (ancestor.runtimeMutable ||
                std::find(o.keepNodes.begin(), o.keepNodes.end(), ancestor.name) != o.keepNodes.end()) {
                protectedNodes[n] = true;
                break;
            }
            current = ancestor.parent;
        }
    }
    auto kept = [&](size_t index) { return protectedNodes[index]; };
    auto mergeable = [&](const Primitive& p) {
        const auto& mt = m.materials.at(size_t(p.material));
        return !alphaBlended(mt.alpha) && !mt.transparent;   // blended parts keep their own depth sort
    };
    // Groups: material -> (node, primitive) pairs that become one primitive.
    std::map<int, std::vector<std::pair<int, int>>> groups;
    for (size_t n = 0; n < m.nodes.size(); ++n) {
        const Node& node = m.nodes[n];
        if (node.mesh < 0) continue;
        const auto& mesh = m.meshes.at(size_t(node.mesh));
        r.primitivesBefore += mesh.primitives.size();
        for (size_t p = 0; p < mesh.primitives.size(); ++p) {
            if (kept(n) || !mergeable(mesh.primitives[p])) continue;
            groups[mesh.primitives[p].material].push_back({int(n), int(p)});
        }
    }
    // Nodes keep their mesh if any primitive stays (kept node or blended part): count them once.
    std::vector<bool> nodeKeepsMesh(m.nodes.size());
    for (size_t n = 0; n < m.nodes.size(); ++n) {
        const Node& node = m.nodes[n];
        if (node.mesh < 0) continue;
        bool keep = kept(n);
        for (const auto& p : m.meshes[size_t(node.mesh)].primitives) keep |= !mergeable(p);
        nodeKeepsMesh[n] = keep;
    }
    size_t after = 0;
    for (size_t n = 0; n < m.nodes.size(); ++n) if (nodeKeepsMesh[n]) after += m.meshes[size_t(m.nodes[n].mesh)].primitives.size();
    // Primitives of nodes that keep their mesh are drawn there; merging them too would draw them twice.
    for (auto& [material, items] : groups)
        items.erase(std::remove_if(items.begin(), items.end(), [&](const auto& it) { return nodeKeepsMesh[size_t(it.first)]; }), items.end());
    for (const auto& [material, items] : groups) if (!items.empty()) ++after;
    if (after >= r.primitivesBefore) return skip("merging does not reduce the draw count");

    const ThreadMemory memory;
    std::vector<ModelVertex> vertices;std::vector<uint32_t> indices;std::vector<MeshDef> meshes;
    std::vector<int> meshRemap(m.meshes.size(), -1);
    // 1) meshes still used by nodes that keep them: copied with their vertex ranges.
    for (size_t n = 0; n < m.nodes.size(); ++n) {
        if (!nodeKeepsMesh[n]) continue;
        const int src = m.nodes[n].mesh;
        if (meshRemap[size_t(src)] >= 0) continue;
        MeshDef mesh = m.meshes[size_t(src)];
        for (auto& p : mesh.primitives) {
            const Used from = usedBy(m, p);
            const uint32_t base = uint32_t(vertices.size()), first = p.firstIndex;
            vertices.insert(vertices.end(), m.vertices.begin() + from.first, m.vertices.begin() + from.first + from.count);
            p.firstIndex = uint32_t(indices.size());
            indices.resize(indices.size() + p.indexCount);
            nemi_fdg_merge_indices(view(m.indices), int32_t(first), int32_t(p.indexCount), int32_t(base - from.first), false, view(indices), int32_t(p.firstIndex));
            p.firstVertex = base; p.vertexCount = uint32_t(vertices.size()) - base;
        }
        meshRemap[size_t(src)] = int(meshes.size());
        meshes.push_back(std::move(mesh));
    }
    // 2) one merged primitive per material, in model space (bind pose). Opaque shadow casters that
    // share the face culling come first, so one contiguous index range can draw all their shadows.
    auto casts = [&](int material) { const auto& mt = m.materials.at(size_t(material));
        return mt.alpha == AlphaMode::Opaque && mt.castShadow && !mt.shaderGraph; };
    std::vector<int> orderMaterials;
    int batchSided = -1;
    for (const auto& [material, items] : groups) if (!items.empty() && casts(material)) {
        const int sided = m.materials[size_t(material)].doubleSided ? 1 : 0;
        if (batchSided < 0) batchSided = sided;
        if (sided == batchSided) orderMaterials.push_back(material);
    }
    const size_t batchCount = orderMaterials.size();
    for (const auto& [material, items] : groups)
        if (!items.empty() && std::find(orderMaterials.begin(), orderMaterials.end(), material) == orderMaterials.end()) orderMaterials.push_back(material);
    MeshDef merged; merged.name = "merged";
    for (const int material : orderMaterials) {
        const auto& items = groups[material];
        Primitive out; out.material = material; out.firstIndex = uint32_t(indices.size()); out.firstVertex = uint32_t(vertices.size());
        for (const auto& [n, pi] : items) {
            const mat4& w = m.bindWorld.at(size_t(n));
            const mat4 inv = w.inverse();
            const bool mirrored = det3(w) < 0;
            const Primitive& p = m.meshes[size_t(m.nodes[size_t(n)].mesh)].primitives[size_t(pi)];
            const Used from = usedBy(m, p);
            const uint32_t base = uint32_t(vertices.size()), start = uint32_t(indices.size()), whole = p.indexCount / 3 * 3;
            vertices.resize(vertices.size() + from.count);
            nemi_fdg_merge_vertices(words(m.vertices), numbers(m.vertices), int32_t(from.first), int32_t(from.count), given(w), given(inv), mirrored,
                                    words(vertices), numbers(vertices), int32_t(base));
            indices.resize(indices.size() + whole);
            // Front faces stay front after a mirroring transform.
            nemi_fdg_merge_indices(view(m.indices), int32_t(p.firstIndex), int32_t(whole), int32_t(base - from.first), mirrored, view(indices), int32_t(start));
        }
        out.indexCount = uint32_t(indices.size()) - out.firstIndex;
        out.vertexCount = uint32_t(vertices.size()) - out.firstVertex;
        merged.primitives.push_back(std::move(out));
    }
    if (batchCount >= 2) {
        auto& sb = merged.shadowBatch;
        sb.material = merged.primitives[0].material;
        sb.firstIndex = merged.primitives[0].firstIndex;
        for (size_t i = 0; i < batchCount; ++i) { sb.indexCount += merged.primitives[i].indexCount; merged.primitives[i].shadowBatched = true; }
        r.shadowBatched = batchCount;
    }
    const int mergedMesh = int(meshes.size());
    meshes.push_back(std::move(merged));
    for (size_t n = 0; n < m.nodes.size(); ++n) {
        Node& node = m.nodes[n];
        if (node.mesh < 0) continue;
        node.mesh = nodeKeepsMesh[n] ? meshRemap[size_t(node.mesh)] : -1;
    }
    Node root; root.name = "merged"; root.mesh = mergedMesh;
    m.nodes.push_back(root);
    m.vertices = std::move(vertices); m.indices = std::move(indices); m.meshes = std::move(meshes);
    m.finalize();
    r.merged = true; r.primitivesAfter = after;
    return r;
}
}
