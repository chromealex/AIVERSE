// Flat pieces and patches of a model and the pixels that show them: engine/fledge/relief_pieces.fdg and relief_pixels.fdg. This file finds them in
// models and materials and hands over their triangles.
#include "MacroSurfaceRayCalls.h"
#include "MacroSurfaceRayStrataProof.h"
#include "MacroSurfaceRayTriangleLargeResolve.h"
#include "MacroSurfaceRayVirtualPage.h"
#include <cstddef>

namespace nemi::render::macro {
using namespace nemi::fledge::detail;
namespace {

static_assert(sizeof(SurfaceRayPlanarChart) == sizeof(ReliefPiece) && offsetof(SurfaceRayPlanarChart, corners) == offsetof(ReliefPiece, c0) &&
              offsetof(SurfaceRayPlanarChart, mesh) == offsetof(ReliefPiece, mesh));
static_assert(sizeof(SurfaceRayTriangleFacet) == sizeof(ReliefFace) && offsetof(SurfaceRayTriangleFacet, vertexIndices) == offsetof(ReliefFace, a));
static_assert(sizeof(decltype(Model::vertices)::value_type) == sizeof(DraftVertex) && sizeof(SurfaceRayPairResult) == sizeof(GraphPair));
static_assert(sizeof(SurfaceRayVirtualFaceInput) == sizeof(BoxAsk) && sizeof(SurfaceRayVirtualNode) == sizeof(BoxNode) && sizeof(SurfaceRayVirtualBounds) == sizeof(FlatBox));
static_assert(sizeof(SurfaceRayPlanarResolveUniforms) == 108 * sizeof(float) && sizeof(SurfaceRayTriangleResolveExtra) == 52 * sizeof(float));

int32_t most(uint32_t v) { return int32_t(std::min(v, uint32_t(kMost))); }

template <class T> fl_arr_f32 floats(T& x) { return {reinterpret_cast<float*>(&x), int64_t(sizeof(T) / sizeof(float))}; }

fl_arr_DraftVertex vertices(const Model& m) { return items(std::span(m.vertices)); }

fl_arr_ReliefFace room(std::vector<SurfaceRayTriangleFacet>& faces) { return items(std::span(faces)); }

// The triangles of one material as Fledge takes them; nothing if the model does not have them.
std::optional<PieceAsk> ask(const Model& m, uint32_t mesh, uint32_t primitive) {
    if (mesh >= m.meshes.size() || primitive >= m.meshes[mesh].primitives.size()) return {};
    const auto& p = m.meshes[mesh].primitives[primitive];
    PieceAsk a{};
    a.mesh = int32_t(mesh), a.primitive = int32_t(primitive);
    a.first = most(p.firstIndex), a.count = most(p.indexCount);
    a.first_vertex = most(p.firstVertex), a.vertices = most(p.vertexCount);
    a.still = !p.morphTargets && p.morphAliasMesh < 0 && p.jointPalette.empty();
    return a;
}

SurfaceRayTrianglePatch patchOf(const ReliefPatch& p, std::span<const SurfaceRayTriangleFacet> all) {
    const auto faces = all.subspan(size_t(p.from), size_t(p.faces));
    return {uint32_t(p.mesh), uint32_t(p.primitive), uint32_t(p.first), uint32_t(p.count), {faces.begin(), faces.end()}};
}

PixelSample flat(const SurfaceRayPlanarRasterSample& s) {
    PixelSample out{};
    out.pixel = value(s.metadata), out.depth = s.nativeDepth, out.x = most(s.x), out.y = most(s.y);
    return out;
}

PixelView flat(const SurfaceRayPlanarReplayView& v) {
    PixelView out{};
    out.projection = value(v.projection), out.back = value(v.inverse), out.ray = value(v.ray);
    out.width = most(v.width), out.height = most(v.height);
    out.parallel = v.orthographic, out.zero_to_one = v.zeroToOne;
    out.good = v.program != nullptr;
    return out;
}

bool take(const PixelView& v, SurfaceRayPlanarReplayView& out) {
    if (!v.good) return false;
    out.projection = matrix(v.projection), out.inverse = matrix(v.back), out.ray = same<float3>(v.ray);
    out.width = uint32_t(v.width), out.height = uint32_t(v.height), out.orthographic = v.parallel, out.zeroToOne = v.zero_to_one;
    return true;
}

PixelRay flat(const SurfaceRayPlanarRasterQuery& q, uint32_t face = 0) {
    PixelRay r{};
    r.ray = value(q.query), r.base = value(q.base), r.toward = value(q.toward), r.reserve = q.reserve, r.face = most(face), r.good = true;
    return r;
}

bool take(const PixelRay& r, SurfaceRayPlanarRasterQuery& out) {
    out = {};
    if (r.good) out = {same<SurfaceRayQuery>(r.ray), same<float3>(r.base), same<float3>(r.toward), r.reserve};
    return r.good;
}

bool take(const PixelDepth& d, float& out) {
    out = d.good ? d.depth : 1.f;
    return d.good;
}

bool take(const PointBefore& p, SurfaceRayPointCandidate& out) {
    out = p.good ? SurfaceRayPointCandidate{uint32_t(p.x), uint32_t(p.y), same<float2>(p.uv), p.depth} : SurfaceRayPointCandidate{};
    return p.good;
}

const FlatReceivers& pair(const TemporalReceiverSource& a, const TemporalReceiverSource& b) {
    FlatReceivers& out = receivers();
    out.add(a), out.add(b);
    return out;
}

bool hasPatch(const TemporalReceiverSource& s) { return s.graphHistory.trianglePatch && s.graphHistory.planarProgram; }
bool hasPiece(const TemporalReceiverSource& s) { return s.graphHistory.planarChart && s.graphHistory.planarProgram; }

fl_arr_f32 flat(ReceiverMotionMappings& rows) { return view(std::span<const float>(rows[0].owners, rows.size() * 20)); }
fl_arr_f32 flat(const ReceiverMotionMappings& rows) { return view(std::span<const float>(rows[0].owners, rows.size() * 20)); }

} // namespace

ReliefPatch flatPatch(const SurfaceRayTrianglePatch& p) {
    ReliefPatch out{};
    out.mesh = most(p.mesh), out.primitive = most(p.primitive), out.first = most(p.firstIndex), out.count = most(p.indexCount);
    out.faces = int32_t(std::min(p.faces.size(), kMost));
    return out;
}

fl_arr_ReliefFace flatFaces(std::span<const SurfaceRayTriangleFacet> faces) { return items(faces); }

ReliefScale flatScale(const SurfaceRayProgram& p) {
    ReliefScale out{};
    out.finest = p.minFeature(), out.tile_u = p.metric().tileU, out.tile_v = p.metric().tileV;
    return out;
}

// ---- triangles of a model

bool certifySurfaceRayPlanarChart(const Model& model, uint32_t mesh, uint32_t primitive, SurfaceRayPlanarChart& out) noexcept {
    out = {};
    const auto a = ask(model, mesh, primitive);
    if (!a) return false;
    const SmallMemory memory;
    out = same<SurfaceRayPlanarChart>(nemi_fdg_piece_of(*a, vertices(model), view(model.indices)));
    return out.indexCount != 0;
}

bool certifySurfaceRayTrianglePatch(const Model& model, uint32_t mesh, uint32_t primitive, SurfaceRayTrianglePatch& out, uint32_t faceLimit) noexcept {
    out = {};
    const auto a = ask(model, mesh, primitive);
    if (!a || !faceLimit || faceLimit > maxSurfaceRayClusterSourceFaces || uint32_t(a->count) / 3u > faceLimit) return false;
    try {
        std::vector<SurfaceRayTriangleFacet> faces(size_t(a->count) / 3);
        const SmallMemory memory;
        if (!nemi_fdg_piece_faces(*a, vertices(model), view(model.indices), int32_t(faceLimit), room(faces))) return false;
        out = {mesh, primitive, uint32_t(a->first), uint32_t(a->count), std::move(faces)};
        return true;
    } catch (...) {
        return false;
    }
}

bool validSurfaceRayTrianglePatch(const SurfaceRayTrianglePatch& patch) noexcept {
    return nemi_fdg_piece_complete(flatPatch(patch), flatFaces(patch.faces), int32_t(maxSurfaceRayTriangleVirtualPatchFaces));
}

bool sameSurfaceRayTiles(std::span<const SurfaceRayTriangleFacet> faces, const SurfaceRayProgram& program) noexcept {
    return nemi_fdg_piece_tiles(flatFaces(faces), program.metric().tileU, program.metric().tileV);
}

std::shared_ptr<const SurfaceRayPlanarCatalog> captureSurfaceRayPlanarCatalog(const Model& m) noexcept {
    if (!surfaceRayPlanarOptIn() || !m.vb.valid() || !m.ib.valid() || m.hasPortableImageAlias() || m.geometry || m.vertices.empty() || m.indices.empty()) return {};
    try {
        std::vector<PieceAsk> asks;
        uint32_t visits = 0;
        size_t triangles = 0;
        for (uint32_t i = 0; i < m.meshes.size() && visits < maxSurfaceRayPlanarPrimitiveVisits; ++i) {
            ++visits; // empty meshes count too
            for (uint32_t j = 0; j < m.meshes[i].primitives.size() && visits < maxSurfaceRayPlanarPrimitiveVisits; ++j) {
                ++visits;
                const int32_t material = m.meshes[i].primitives[j].material;
                if (material < 0 || size_t(material) >= m.materials.size() || !m.materials[size_t(material)].macroSurfaceRay ||
                    !surfaceRayIdentityUv(m.materials[size_t(material)]))
                    continue;
                asks.push_back(*ask(m, i, j));
                triangles += size_t(asks.back().count) / 3;
            }
        }
        const bool many = surfaceRayTriangleVirtualOptIn();
        PieceWish wish{};
        wish.patches = surfaceRayTriangleReplayOptIn(), wish.sources = surfaceRayStrataReplayOptIn();
        wish.most_faces = int32_t(many ? maxSurfaceRayTriangleVirtualPatchFaces : maxSurfaceRayTrianglePatchFaces);
        wish.most_all = int32_t(many ? maxSurfaceRayTriangleVirtualCatalogFaces : maxSurfaceRayTriangleCatalogFaces);
        std::vector<SurfaceRayPlanarChart> pieces(std::min<size_t>(asks.size(), maxSurfaceRayPlanarCharts));
        std::vector<ReliefPatch> patches(asks.size()), sources(asks.size());
        std::vector<SurfaceRayTriangleFacet> faces(wish.patches ? std::min(triangles, size_t(wish.most_all)) : 0);
        std::vector<SurfaceRayTriangleFacet> sourceFaces(wish.sources ? std::min<size_t>(triangles, maxSurfaceRayClusterSourceCatalogFaces) : 0);
        const ThreadMemory memory;
        const PiecesFound n = nemi_fdg_piece_collect(items(std::span(asks)), vertices(m), view(m.indices), wish, items(std::span(pieces)), items(std::span(patches)), room(faces),
                                                     items(std::span(sources)), room(sourceFaces));
        if (n.pieces + n.patches + n.sources == 0) return {};
        auto result = std::make_shared<SurfaceRayPlanarCatalog>();
        result->geometryRevision = m.geometryRevision, result->vertex = m.vb, result->index = m.ib;
        result->gpuFirstIndex = m.gpuFirstIndex, result->gpuBaseVertex = m.gpuBaseVertex;
        pieces.resize(size_t(n.pieces));
        result->charts = std::move(pieces);
        for (int32_t i = 0; i < n.patches; ++i) result->trianglePatches.push_back(patchOf(patches[size_t(i)], faces));
        for (int32_t i = 0; i < n.sources; ++i) result->strataSources.push_back(patchOf(sources[size_t(i)], sourceFaces));
        return result;
    } catch (...) {
        return {};
    }
}

namespace {
// The catalog if it still belongs to what is drawn.
const SurfaceRayPlanarCatalog* live(const Model& m, const Material& material, uint32_t first, gfx::BufferHandle vertex, gfx::BufferHandle index, uint32_t gpuFirst, int32_t gpuBase) {
    const auto* c = m.macroSurfaceRayPlanarCatalog.get();
    const bool same = surfaceRayPlanarOptIn() && c && material.macroSurfaceRay && surfaceRayIdentityUv(material) && !m.hasPortableImageAlias() && !m.geometry &&
                      c->geometryRevision == m.geometryRevision && c->vertex == m.vb && c->index == m.ib && vertex == m.vb && index == m.ib &&
                      c->gpuFirstIndex == m.gpuFirstIndex && c->gpuBaseVertex == m.gpuBaseVertex && uint64_t(first) + m.gpuFirstIndex == gpuFirst && gpuBase >= 0 &&
                      uint32_t(gpuBase) == m.gpuBaseVertex;
    return same ? c : nullptr;
}
} // namespace

std::shared_ptr<const SurfaceRayPlanarChart> selectedSurfaceRayPlanarChart(const Model& m, const Material& material, uint32_t mesh, uint32_t primitive, uint32_t first,
                                                                           uint32_t count, gfx::BufferHandle vertex, gfx::BufferHandle index, uint32_t gpuFirst,
                                                                           int32_t gpuBase) noexcept {
    const auto* catalog = live(m, material, first, vertex, index, gpuFirst, gpuBase);
    if (!catalog) return {};
    const auto& metric = material.macroSurfaceRay->program.metric();
    for (const auto& chart : catalog->charts) {
        if (chart.mesh != mesh || chart.primitive != primitive || chart.firstIndex != first || chart.indexCount != count) continue;
        const SmallMemory memory;
        if (!nemi_fdg_piece_same_tile(value(chart.tileMetres), metric.tileU, metric.tileV)) return {};
        return {m.macroSurfaceRayPlanarCatalog, &chart};
    }
    return {};
}

std::shared_ptr<const SurfaceRayTrianglePatch> selectedSurfaceRayTrianglePatch(const Model& m, const Material& material, uint32_t mesh, uint32_t primitive, uint32_t first,
                                                                               uint32_t count, gfx::BufferHandle vertex, gfx::BufferHandle index, uint32_t gpuFirst,
                                                                               int32_t gpuBase) noexcept {
    const auto* catalog = live(m, material, first, vertex, index, gpuFirst, gpuBase);
    if (!catalog || !surfaceRayTriangleReplayOptIn()) return {};
    for (const auto& patch : catalog->trianglePatches) {
        if (patch.mesh != mesh || patch.primitive != primitive || patch.firstIndex != first || patch.indexCount != count) continue;
        if (!validSurfaceRayTrianglePatch(patch) || !sameSurfaceRayTiles(patch.faces, material.macroSurfaceRay->program)) return {};
        return {m.macroSurfaceRayPlanarCatalog, &patch};
    }
    return {};
}

// ---- triangles of clusters

bool SurfaceRayClusterIndexLookup::build(std::span<const SurfaceRayIndexTriangle> source) noexcept {
    static_assert(sizeof(Entry) == sizeof(SourceFace));
    count_ = 0;
    if (source.empty() || source.size() > entries_.size()) return false;
    if (nemi_fdg_piece_sort(items(std::span(source[0].data(), source.size() * 3)), items(std::span(entries_)))) count_ = uint32_t(source.size());
    return count_ != 0;
}

bool SurfaceRayClusterIndexLookup::match(std::span<const uint32_t> indices, SurfaceRayClusterIndexMatch& out) const noexcept {
    out.count = uint32_t(nemi_fdg_piece_find(items(std::span(entries_.data(), count_)), items(indices), view(std::span<const uint32_t>(out.sourceFaces))));
    if (!out.count) out = {};
    return out.count != 0;
}

bool buildSurfaceRayStrataLookup(const SurfaceRayTrianglePatch& source, SurfaceRayClusterIndexLookup& lookup) noexcept {
    std::array<SurfaceRayIndexTriangle, maxSurfaceRayClusterSourceFaces> corners;
    if (source.faces.empty() || source.faces.size() > corners.size() || source.indexCount != source.faces.size() * 3u) return false;
    for (size_t i = 0; i < source.faces.size(); ++i) corners[i] = source.faces[i].vertexIndices;
    return lookup.build(std::span<const SurfaceRayIndexTriangle>(corners.data(), source.faces.size()));
}

std::shared_ptr<const SurfaceRayTrianglePatch> buildSurfaceRayStrataPatch(const SurfaceRayTrianglePatch& source, const SurfaceRayClusterIndexLookup& lookup,
                                                                          std::span<const uint32_t> selected, uint32_t logicalFirst) noexcept {
    SurfaceRayClusterIndexMatch match;
    if (!lookup.match(selected, match)) return {};
    try {
        auto patch = std::make_shared<SurfaceRayTrianglePatch>(
            SurfaceRayTrianglePatch{source.mesh, source.primitive, logicalFirst, uint32_t(selected.size()), std::vector<SurfaceRayTriangleFacet>(match.count)});
        const SmallMemory memory;
        if (!nemi_fdg_piece_pick(flatFaces(source.faces), view(std::span<const uint32_t>(match.sourceFaces)), int32_t(match.count), int64_t(logicalFirst), room(patch->faces)))
            return {};
        const auto turned = [](SurfaceRayIndexTriangle t) {
            std::rotate(t.begin(), std::min_element(t.begin(), t.end()), t.end());
            return t;
        };
        for (size_t i = 0; i < match.count; ++i) // the lookup may be of another source
            if (turned(patch->faces[i].vertexIndices) != turned({selected[3 * i], selected[3 * i + 1], selected[3 * i + 2]})) return {};
        return validSurfaceRayTrianglePatch(*patch) ? patch : nullptr;
    } catch (...) {
        return {};
    }
}

// ---- a patch as a picture

bool surfaceRayVirtualExpandedBounds(const SurfaceRayVirtualFaceInput& f, SurfaceRayVirtualBounds& out) noexcept {
    const SmallMemory memory;
    const BoxMade made = nemi_fdg_piece_box(value(f));
    if (made.good) out = same<SurfaceRayVirtualBounds>(made.box);
    return made.good;
}

bool buildSurfaceRayVirtualBvh(std::span<const SurfaceRayVirtualBounds> faces, SurfaceRayVirtualBvh& out) noexcept {
    out = {};
    if (faces.empty() || faces.size() > maxSurfaceRayVirtualFaces) return false;
    const ThreadMemory memory;
    out.count = uint32_t(nemi_fdg_piece_tree(items(faces), items(std::span(out.nodes))));
    return out.count != 0;
}

bool surfaceRayVirtualLineCouldHit(const SurfaceRayVirtualBounds& b, VirtualVec3 middle, VirtualVec3 toward, double slack) noexcept {
    return nemi_fdg_piece_may_hit(value(b), middle[0], middle[1], middle[2], toward[0], toward[1], toward[2], slack);
}

bool packSurfaceRayVirtualPage(const SurfaceRayTrianglePatch& patch, SurfaceRayVirtualPage& out) noexcept {
    out = {};
    if (patch.faces.size() < 3 || patch.faces.size() > maxSurfaceRayVirtualFaces) return false;
    try {
        SurfaceRayVirtualPage page;
        const ThreadMemory memory;
        page.texels.resize(size_t(nemi_fdg_piece_page_room(int32_t(patch.faces.size()))));
        const PageMade made =
            nemi_fdg_piece_page(flatPatch(patch), flatFaces(patch.faces), view(std::span<const float>(&page.texels[0].x, page.texels.size() * 4)), items(std::span(page.bvh.nodes)));
        if (!made.nodes) return false;
        page.bvh.count = uint32_t(made.nodes);
        page.info = {float(patch.faces.size()), float(made.nodes), float(surfaceRayVirtualPageWidth), float(made.tall)};
        page.texels.resize(size_t(made.tall) * surfaceRayVirtualPageWidth);
        out = std::move(page);
        return true;
    } catch (...) {
        return false;
    }
}

// ---- pixels of a flat piece

bool validSurfaceRayPlanarSource(const TemporalReceiverSource& s) noexcept {
    if (!hasPiece(s)) return false;
    FlatReceivers& flat = receivers();
    flat.add(s);
    return nemi_fdg_pixel_is_piece(flat.all[0], value(*s.graphHistory.planarChart), s.graphHistory.planarProgram->minFeature());
}

bool sameSurfaceRayPlanarSource(const TemporalReceiverSource& previous, const TemporalReceiverSource& current) noexcept {
    if (!hasPiece(current)) return false;
    const FlatReceivers& flat = pair(previous, current);
    return nemi_fdg_pixel_same_piece(flat.all[0], flat.all[1], value(*current.graphHistory.planarChart), current.graphHistory.planarProgram->minFeature());
}

namespace {
bool replayView(const TemporalReceiverSource& source, const SurfaceRayPlanarChart* chart, SurfaceRayPlanarReplayView& out) {
    FlatReceivers& flat = receivers();
    flat.add(source);
    const SmallMemory memory;
    if (!take(nemi_fdg_pixel_view(flat.all[0]), out)) return false;
    out.chart = chart, out.program = source.graphHistory.planarProgram.get();
    return true;
}
} // namespace

bool makeSurfaceRayPlanarReplayView(const TemporalReceiverSource& source, SurfaceRayPlanarReplayView& out) noexcept {
    out = {};
    return validSurfaceRayPlanarSource(source) && replayView(source, source.graphHistory.planarChart.get(), out);
}

bool surfaceRayPlanarRasterQuery(const SurfaceRayPlanarReplayView& view, uint32_t x, uint32_t y, SurfaceRayPlanarRasterQuery& out) noexcept {
    out = {};
    if (!view.chart || !view.program) return false;
    const SmallMemory memory;
    return take(nemi_fdg_pixel_ray(flat(view), value(*view.chart), flatGraph(*view.program), most(x), most(y)), out);
}

bool surfaceRayPlanarRootDepth(const SurfaceRayPlanarReplayView& view, const SurfaceRayPlanarRasterQuery& q, const SurfaceRayResult& hit, float& depth) noexcept {
    if (!view.program) return false;
    const SmallMemory memory;
    return take(nemi_fdg_pixel_depth(flat(view), flatGraph(*view.program), flat(q), value(hit)), depth);
}

bool surfaceRayPlanarPreviousCandidate(const TemporalReceiverSource& current, const TemporalReceiverSource& previous, const SurfaceRayPlanarRasterSample& sample,
                                       SurfaceRayPointCandidate& out) noexcept {
    out = {};
    if (!sameSurfaceRayPlanarSource(previous, current)) return false;
    const FlatReceivers& list = pair(current, previous);
    const SmallMemory memory;
    return take(nemi_fdg_pixel_before(list.all[0], list.all[1], flat(sample)), out);
}

bool verifySurfaceRayPlanarReintersection(const TemporalReceiverSource& current, const TemporalReceiverSource& previous, const SurfaceRayPlanarRasterSample& a,
                                          const SurfaceRayPlanarRasterSample& b, SurfaceRayPairResult& out) noexcept {
    out = {};
    if (!hasPiece(current)) return false;
    const FlatReceivers& list = pair(current, previous);
    const auto& program = *current.graphHistory.planarProgram;
    const ThreadMemory memory;
    const PixelCheck r = nemi_fdg_pixel_check(list.all[0], list.all[1], value(*current.graphHistory.planarChart), flatGraph(program), flatSteps(program.instructions()), flat(a), flat(b));
    if (r.good) out = same<SurfaceRayPairResult>(r.pair);
    return r.good;
}

// ---- pixels of a patch

bool validSurfaceRayTriangleSource(const TemporalReceiverSource& s) noexcept {
    if (!hasPatch(s)) return false;
    FlatReceivers& flat = receivers();
    flat.add(s);
    const auto& patch = *s.graphHistory.trianglePatch;
    return nemi_fdg_pixel_is_patch(flat.all[0], flatPatch(patch), flatFaces(patch.faces), flatScale(*s.graphHistory.planarProgram));
}

bool sameSurfaceRayTriangleSource(const TemporalReceiverSource& previous, const TemporalReceiverSource& current) noexcept {
    if (!hasPatch(current)) return false;
    const FlatReceivers& flat = pair(previous, current);
    const auto& patch = *current.graphHistory.trianglePatch;
    return nemi_fdg_pixel_same_patch(flat.all[0], flat.all[1], flatPatch(patch), flatFaces(patch.faces), flatScale(*current.graphHistory.planarProgram));
}

bool makeSurfaceRayTriangleReplayView(const TemporalReceiverSource& source, SurfaceRayTriangleReplayView& out) noexcept {
    out = {};
    if (!validSurfaceRayTriangleSource(source) || !replayView(source, nullptr, out.raster)) return false;
    out.patch = source.graphHistory.trianglePatch.get();
    return true;
}

bool surfaceRayTriangleLocate(const SurfaceRayTriangleReplayView& view, uint32_t x, uint32_t y, uint32_t& faceIndex, float* uncertainty) noexcept {
    faceIndex = 0;
    if (uncertainty) *uncertainty = 0.f;
    if (!view.patch || !view.raster.program || !validSurfaceRayTrianglePatch(*view.patch)) return false;
    const SmallMemory memory;
    const FaceFound f = nemi_fdg_pixel_face(flat(view.raster), flatPatch(*view.patch), flatFaces(view.patch->faces), view.raster.program->minFeature(), most(x), most(y));
    if (f.face < 0) return false;
    faceIndex = uint32_t(f.face);
    if (uncertainty) *uncertainty = f.reserve;
    return true;
}

bool surfaceRayTriangleRasterQuery(const SurfaceRayTriangleReplayView& view, uint32_t x, uint32_t y, SurfaceRayTriangleRasterQuery& out) noexcept {
    out = {};
    if (!view.patch || !view.raster.program || !validSurfaceRayTrianglePatch(*view.patch)) return false;
    const SmallMemory memory;
    const PixelRay r = nemi_fdg_pixel_patch_ray(flat(view.raster), flatPatch(*view.patch), flatFaces(view.patch->faces), flatGraph(*view.raster.program), most(x), most(y));
    if (!take(r, out.ray)) return false;
    out.face = uint32_t(r.face);
    return true;
}

bool surfaceRayTriangleRootDepth(const SurfaceRayTriangleReplayView& view, const SurfaceRayTriangleRasterQuery& query, const SurfaceRayResult& hit, uint32_t x, uint32_t y,
                                 float& depth) noexcept {
    depth = 1.f;
    if (!view.patch || !view.raster.program) return false;
    const SmallMemory memory;
    return take(nemi_fdg_pixel_patch_depth(flat(view.raster), flatPatch(*view.patch), flatFaces(view.patch->faces), flatGraph(*view.raster.program), flat(query.ray, query.face),
                                           value(hit), most(x), most(y)),
                depth);
}

bool surfaceRayTrianglePreviousCandidate(const TemporalReceiverSource& current, const TemporalReceiverSource& previous, const SurfaceRayPlanarRasterSample& a,
                                         SurfaceRayPointCandidate& out) noexcept {
    out = {};
    if (!sameSurfaceRayTriangleSource(previous, current)) return false;
    const FlatReceivers& list = pair(current, previous);
    const SmallMemory memory;
    return take(nemi_fdg_pixel_before(list.all[0], list.all[1], flat(a)), out);
}

bool verifySurfaceRayTriangleReintersection(const TemporalReceiverSource& current, const TemporalReceiverSource& previous, const SurfaceRayPlanarRasterSample& a,
                                            const SurfaceRayPlanarRasterSample& b, SurfaceRayPairResult& out, uint32_t* faceIndex) noexcept {
    out = {};
    if (faceIndex) *faceIndex = 0;
    if (!hasPatch(current)) return false;
    const FlatReceivers& list = pair(current, previous);
    const auto& program = *current.graphHistory.planarProgram;
    const auto& patch = *current.graphHistory.trianglePatch;
    const ThreadMemory memory;
    const PixelCheck r = nemi_fdg_pixel_check_face(list.all[0], list.all[1], flatPatch(patch), flatFaces(patch.faces), flatGraph(program), flatSteps(program.instructions()), flat(a),
                                                   flat(b));
    if (!r.good) return false;
    out = same<SurfaceRayPairResult>(r.pair);
    if (faceIndex) *faceIndex = uint32_t(r.face);
    return true;
}

// ---- what the shader gets

uint32_t surfaceRayPlanarResolveStride(uint32_t w, uint32_t h) noexcept { return makeSurfaceRayPlanarSchedule(w, h, maxSurfaceRayPlanarResolveSites).stride; }

bool surfaceRayPlanarResolveSite(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t stride) noexcept {
    return stride == surfaceRayPlanarResolveStride(w, h) && surfaceRayPlanarScheduledSite(x, y, w, h, stride, 0);
}

uint32_t surfaceRayPlanarProjectedPixels(const SurfaceRayPlanarReplayView& v) noexcept {
    if (!v.chart) return 0;
    PixelView seen = flat(v);
    seen.good = true;
    const SmallMemory memory;
    return uint32_t(nemi_fdg_pixel_covers(seen, value(*v.chart)));
}

bool makeSurfaceRayPlanarResolvePlan(std::span<const TemporalReceiverSource> current, std::span<const TemporalReceiverSource> previous, const ReceiverMotionMappings& mappings,
                                     uint32_t w, uint32_t h, SurfaceRayPlanarResolvePlan& out, uint32_t skipOwner, bool preferCoverage) noexcept {
    out = {};
    if (current.empty() || previous.empty() || current.size() > maxTemporalReceiverSources || previous.size() > maxTemporalReceiverSources) return false;
    FlatReceivers& list = receivers();
    list.add(current), list.add(previous);
    std::vector<ReliefPiece> pieces;
    std::vector<float> finest;
    for (const auto* p : list.charts) pieces.push_back(value(*p->planarChart));
    for (const auto* p : list.programs) finest.push_back(p->planarProgram->minFeature());
    const SmallMemory memory;
    const PixelPlan plan = nemi_fdg_pixel_plan(items(std::span(list.all)), int32_t(current.size()), flat(mappings), most(w), most(h), items(std::span(pieces)), items(std::span(finest)),
                                               most(skipOwner), preferCoverage, floats(out.uniforms));
    if (plan.receiver < 0) return false;
    out.program = current[size_t(plan.receiver)].graphHistory.planarProgram.get();
    out.sites = uint32_t(plan.sites), out.estimatedPixels = uint32_t(plan.covers);
    return true;
}

bool makeSurfaceRayTriangleResolvePlan(std::span<const TemporalReceiverSource> current, std::span<const TemporalReceiverSource> previous, const ReceiverMotionMappings& mappings,
                                       uint32_t w, uint32_t h, SurfaceRayTriangleResolvePlan& out, uint32_t faceLimit) noexcept {
    out = {};
    if (current.empty() || previous.empty() || current.size() > maxTemporalReceiverSources || previous.size() > maxTemporalReceiverSources) return false;
    FlatReceivers& list = receivers();
    list.add(current), list.add(previous);
    // Only the triangles of receivers whose points are looked for: a patch without faces is not used.
    std::vector<ReliefPatch> patches(list.patches.size());
    std::vector<SurfaceRayTriangleFacet> faces;
    for (size_t i = 0; i < current.size(); ++i) {
        const int32_t which = list.all[i].patch;
        if (!which || patches[size_t(which - 1)].faces) continue;
        const auto& patch = *current[i].graphHistory.trianglePatch;
        const bool asked = std::any_of(mappings.begin(), mappings.end(), [&](const auto& row) { return row.owners[0] == float(current[i].owner) && row.owners[3] < 0.f; });
        if (!asked || patch.faces.size() > faceLimit) continue;
        patches[size_t(which - 1)] = flatPatch(patch);
        patches[size_t(which - 1)].from = int32_t(faces.size());
        faces.insert(faces.end(), patch.faces.begin(), patch.faces.end());
    }
    std::vector<ReliefScale> scales;
    for (const auto* p : list.programs) scales.push_back(flatScale(*p->planarProgram));
    const SmallMemory memory;
    const PixelPlan plan = nemi_fdg_pixel_patch_plan(items(std::span(list.all)), int32_t(current.size()), flat(mappings), most(w), most(h), items(std::span(patches)), flatFaces(faces),
                                                     items(std::span(scales)), most(faceLimit), floats(out.base.uniforms), floats(out.extra));
    if (plan.receiver < 0) return false;
    const auto& proof = current[size_t(plan.receiver)].graphHistory;
    out.patch = proof.trianglePatch.get(), out.base.program = proof.planarProgram.get();
    out.base.sites = uint32_t(plan.sites), out.base.estimatedPixels = uint32_t(plan.covers);
    return true;
}

bool packSurfaceRayTriangleLargePatch(const SurfaceRayTriangleResolvePlan& plan, SurfaceRayTriangleLargeExtra& out) noexcept {
    out = {};
    if (!plan.base.program || !plan.patch) return false;
    return nemi_fdg_pixel_put_patch(flatPatch(*plan.patch), flatFaces(plan.patch->faces), floats(out));
}

bool applySurfaceRayPlanarResolveSchedule(SurfaceRayPlanarResolvePlan& plan, uint32_t w, uint32_t h, uint32_t cap, uint64_t ordinal, bool rotating) noexcept {
    if (!plan.program || plan.uniforms.gate.w != float(w) || plan.uniforms.metric.w != float(h)) return false;
    const auto schedule = makeSurfaceRayPlanarSchedule(w, h, cap, ordinal, rotating);
    if (!schedule.stride) return false;
    plan.uniforms.gate.z = float(schedule.stride), plan.uniforms.n.w = float(schedule.phaseCode), plan.sites = schedule.sites;
    return true;
}

bool disableSurfaceRayPlanarResolveRow(const SurfaceRayPlanarResolvePlan& plan, ReceiverMotionMappings& mappings) noexcept {
    return plan.program && nemi_fdg_pixel_drop_row(flat(mappings), plan.uniforms.gate.x, plan.uniforms.gate.y);
}

namespace {
float ownerOf(const SurfaceRayPlanarResolvePlan& p) { return p.program ? p.uniforms.gate.x : 0.f; }
} // namespace

uint32_t restrictSurfaceRayPlanarPointRows(ReceiverMotionMappings& mappings, const SurfaceRayPlanarResolvePlan& a, const SurfaceRayPlanarResolvePlan& b) noexcept {
    return uint32_t(nemi_fdg_pixel_keep_planned(flat(mappings), ownerOf(a), a.uniforms.gate.y, ownerOf(b), b.uniforms.gate.y));
}

uint32_t restrictSurfaceRayStrataPointRows(ReceiverMotionMappings& mappings, std::span<const TemporalReceiverSource> sources, const SurfaceRayPlanarResolvePlan& selected) noexcept {
    std::vector<uint32_t> clusters;
    for (const auto& s : sources)
        if (s.graphHistory.strataPairedOnly && temporalReceiverByOwner(sources, s.owner) == &s) clusters.push_back(s.owner);
    return uint32_t(nemi_fdg_pixel_keep_clusters(flat(mappings), items(std::span(clusters)), ownerOf(selected), selected.uniforms.gate.y));
}
} // namespace nemi::render::macro
