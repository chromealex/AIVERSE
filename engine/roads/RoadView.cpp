#include "RoadView.h"
#include "RoadKit.h"
#include "RoadModel.h"
#include "engine/render/FailedModelUpload.h"
#include "engine/platform/Platform.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <map>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace nemi::roads {

using namespace render;

namespace {

float f(Real v) { return float(v.toDouble()); }

} // namespace

void RoadView::init(gfx::Device& dev, const Json& roadTypes, FileReader reader) {
    if(dev_) {
        shutdown(*dev_);
        if(dev_)throw std::runtime_error(
            "road View cannot rebind before verified GPU retirement");
    }
    dev_ = &dev;
    ++stateRevision_;
    read_ = std::move(reader);
    warnings_.clear();
    dirty_ = true;
    try { types_ = loadRoadTypes(roadTypes); }
    catch (const std::exception& e) { warnings_.push_back(e.what()); types_ = loadRoadTypes(Json()); }
    cellMeters_ = float(roadCellMeters(roadTypes).toDouble());
    // The kit textures and paint atlases are made by ensureKit() before the
    // first road or ghost is built: maps without roads never generate them.
    materials_.clear();
    if (!decalBatch_.init(dev)) warnings_.push_back("road paint: decal pipeline: " + dev.lastError());
    paintTex_.init(dev);
    if (hasNet_ && netJson_.isObject()) {   // reparse serialized type IDs
        try { net_ = parseRoadNetwork(netJson_, types_); }
        catch (const std::exception& e) { warnings_.push_back(e.what()); net_ = RoadNetwork{}; }
    }
}

void RoadView::ensureKit(gfx::Device& dev) {
    // Runs on the published owner before a candidate copies the kit. New
    // kit handles are not drawn by anything published, so no revision bump.
    if(materials_.empty()) {
        // A kit left by an earlier failed attempt never reached a draw.
        if(buildingKit_)retirement_.retireModel(dev,buildingKit_);
        // Own all partially uploaded GPU kit textures even if addImage or
        // material creation throws; shutdown() releases them idle-gated.
        buildingKit_=std::make_unique<Model>();
        std::vector<Material> materials;
        materials.reserve(kMatCount);
        std::vector<int> tex(kMatCount,-1);
        for(int m=0;m<kMatCount;++m) {
            Image img=roadkit::texture(m);
            if(!img.rgba.empty()) {
                tex[size_t(m)]=addImage(dev,*buildingKit_,std::move(img));
                if(tex[size_t(m)]<0)
                    throw std::runtime_error("road View: GPU kit texture allocation failed");
            }
            Material mt=roadkit::material(m);
            mt.baseTex=tex[size_t(m)];
            materials.push_back(mt);
        }
        images_=std::move(buildingKit_->images);
        buildingKit_.reset();
        for (auto& img : images_) img.borrowedTexture = false;   // owned here, released in shutdown
        materials_=std::move(materials);
    }
    // road paint: decals (lines, zebras, arrows, text) from one generated atlas
    if (!paint_.valid()) {
        // the paint atlas: the game's roads/markings.png, else the engine's (tools/roads/make_markings.py), else drawn here
        std::string probe;
        for (const char* path : {"roads/markings.png", "engine/roads/markings.png"})
            if (platform::readContentFile(path, probe)) { paint_ = paintTex_.resolve(path, false, "", true); if (paint_.valid()) break; }
        if (!paint_.valid()) paint_ = paintTex_.addGenerated("builtin:road-paint", 1024, 1024, roadkit::markingAtlas(256), false);
    }
    if (!verge_.valid())
        verge_ = paintTex_.addGenerated("builtin:road-verges", 256 * roadkit::kVergeSlots, 256, roadkit::vergeAtlas(256), false);
    if(!paint_.valid() || !verge_.valid())
        throw std::runtime_error("road View: GPU paint atlas allocation failed");
}

void RoadView::inheritRuntimeStateForReload(const RoadView& old) {
    // No GPU handles or derived mesh caches are copied. In particular a
    // different ruleset may assign different road type IDs.
    hasNet_=old.hasNet_;
    netJson_=old.netJson_;
    net_=old.net_;
    replaces_=old.replaces_;
    wet_=old.wet_; puddles_=old.puddles_;
    mapWet_=old.mapWet_; mapPuddles_=old.mapPuddles_;
    weatherSet_=old.weatherSet_;
    ghost_=old.ghost_;
    dirty_=true; ghostDirty_=true;
}

namespace {
constexpr float kSurfScale = 2048.0f;
int64_t surfKey(int tx, int tz) { return (int64_t(tx) << 32) ^ (int64_t(tz) & 0xffffffff); }
int floorDiv(int a, int b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }
} // namespace

float RoadView::surfaceSample(int sx, int sz, bool& ok) const {
    const int tx = floorDiv(sx, kSurfSide), tz = floorDiv(sz, kSurfSide);
    auto it = surface_.find(surfKey(tx, tz));
    if (it == surface_.end()) { ok = false; return 0; }
    const int16_t q = it->second.h[size_t(sz - tz * kSurfSide) * kSurfSide + size_t(sx - tx * kSurfSide)];
    ok = q != INT16_MIN;
    return float(q) / kSurfScale;
}

float RoadView::surfaceAt(float x, float z, float terrain) const {
    if (surface_.empty()) return terrain;
    const float gx = x * float(kSurfRes) - 0.5f, gz = z * float(kSurfRes) - 0.5f;
    const int sx = int(std::floor(gx)), sz = int(std::floor(gz));
    const float fx = gx - float(sx), fz = gz - float(sz);
    float h[4];
    int found = 0;
    for (int k = 0; k < 4; ++k) {
        bool ok = false;
        h[k] = surfaceSample(sx + (k & 1), sz + (k >> 1), ok);
        if (ok) ++found; else h[k] = terrain;
    }
    if (!found) return terrain;
    const float top = (h[0] * (1 - fx) + h[1] * fx) * (1 - fz) + (h[2] * (1 - fx) + h[3] * fx) * fz;
    return top;
}

void RoadView::release(gfx::Device& dev) {
    // These resource handles may still be referenced by the previous
    // frame. Queue them instead of invoking immediate GPU destruction.
    retireSpriteBuffer(dev,decalMesh_);
    retireSpriteBuffer(dev,vergeMesh_);
    retireSpriteBuffer(dev,filmMesh_);
    retireSpriteBuffer(dev,puddleMesh_);
    wetStep_ = puddleStep_ = -1;
    for (auto& c : chunks_) retirement_.retireModel(dev,c.model);
    chunks_.clear();
    batchStats_ = {};
    surface_.clear();
    props_.clear();
    retirement_.retireModel(dev,ghostModel_);
}

void RoadView::shutdown(gfx::Device& dev) {
    if(!dev_)return;
    if(dev_!=&dev)throw std::logic_error("road View GPU owner mismatch");
    ++stateRevision_;
    sunVsmBuildComplete_=false;sunVsmReceipt_.reset();
    release(dev);
    for (auto& p : propModels_) retirement_.retireModel(dev,p.model);
    propModels_.clear();
    // A single full-GPU-idle proof at shutdown protects all remaining
    // kit images, SpriteBatch pipelines, paint cache and retired assets.
    // If the Device cannot prove completion, DO NOT destroy any handle.
    if(!retirement_.completeForShutdown(dev)) {
        warnings_.push_back(
            "road View shutdown: GPU idle unproven, resources held fail-closed");
        // Do not let GameView::shutdown() continue and tear down other GPU
        // owners after this host failed to establish a completion barrier.
        throw std::runtime_error("road View GPU retirement barrier failed");
    }
    if(buildingKit_) {
        releaseModel(dev,*buildingKit_);
        buildingKit_.reset();
    }
    for (auto& img : images_) if (img.tex.valid()) {
        dev.destroyTexture(img.tex); img.tex = {};
    }
    images_.clear();
    painted_.clear();
    decalBatch_.shutdown();
    paintTex_.shutdown();
    paint_ = {}; verge_ = {};
    dev_ = nullptr;
}

void RoadView::setMap(const Json& map) {
    ++stateRevision_;
    hasNet_ = map["roadNetwork"].isObject();
    net_ = RoadNetwork{};
    dirty_ = true;
    if(!hasNet_) {
        netJson_=Json();
        replaces_.clear();
        return;
    }
    netJson_ = map["roadNetwork"];
    replaces_.clear();
    for (auto& v : netJson_["replaces"].items()) if (v.isString()) replaces_.push_back(v.str());
    const Json& w = netJson_["weather"];   // a fixed rain look for the map (the game's weather overrides it)
    mapWet_ = w.isObject() ? std::clamp(float(w["wet"].toDouble()), 0.0f, 1.0f) : 0.0f;
    mapPuddles_ = w.isObject() ? std::clamp(float(w["puddles"].toDouble()), 0.0f, 1.0f) : 0.0f;
    if (!weatherSet_) { wet_ = mapWet_; puddles_ = mapPuddles_; }
    try { net_ = parseRoadNetwork(netJson_, types_); }
    catch (const std::exception& e) { warnings_.push_back(e.what()); net_ = RoadNetwork{}; }
}

int RoadView::paintedMaterial(gfx::Device& dev, int type, int variant) {
    // type kDrivewaySurface: a driveway's apron, `variant` its width in thousandths of a cell — the same asphalt as
    // the roads (grain, tint), without lines or tracks, dust and grime along both its edges
    RoadTypeDef drive;
    if (type == kDrivewaySurface) {
        drive.id = "driveway";
        drive.surface = RoadSurface::Asphalt;
        drive.centre = RoadMarking::None;
        drive.laneLines = false;
        RoadLaneDef l;
        l.width = Real::fromRatio(std::max(variant, 1), 1000);
        drive.forward.push_back(l);
    } else if (type < 0 || size_t(type) >= types_.size() || !roadkit::roadSurfacePainted(types_[size_t(type)])) return -1;
    const RoadTypeDef& tdef = type == kDrivewaySurface ? drive : types_[size_t(type)];
    const auto key = std::pair{type, variant};
    if (auto it = painted_.find(key); it != painted_.end()) return it->second;
    Model holder;
    const int img = addImage(dev, holder, roadkit::roadSurface(tdef, type == kDrivewaySurface ? (4 | 8) : variant));
    int mat = -1;
    if (img >= 0) {
        images_.push_back(std::move(holder.images[size_t(img)]));
        images_.back().borrowedTexture = false;
        Material m = roadkit::material(kAsphalt);
        m.vertexColors = true;   // the large-scale tint (largeScaleTint)
        m.name = "road_paint_" + tdef.id;
        m.baseTex = int(images_.size() - 1);
        materials_.push_back(m);
        mat = int(materials_.size() - 1);
    }
    if(strictStaging_ && mat<0)
        throw std::runtime_error("road staged painted material: GPU image allocation failed");
    painted_[key] = mat;
    return mat;
}

std::vector<int> RoadView::paintedMaterials(gfx::Device& dev, const std::vector<std::pair<int, int>>& paints) {
    std::vector<int> out;
    for (const auto& [type, variant] : paints) out.push_back(std::max(paintedMaterial(dev, type, variant), int(kAsphalt)));
    return out;
}

int RoadView::propModel(gfx::Device& dev, const std::string& path) {
    for (size_t i = 0; i < propModels_.size(); ++i) if (propModels_[i].path == path) return propModels_[i].get() ? int(i) : -1;
    // Reserve before GPU allocation so inserting the successful prop cannot
    // throw and discard a Model that now owns native resources.
    propModels_.reserve(propModels_.size()+1);
    // A staged rebuild reuses the published owner's already uploaded prop.
    if (propSource_)
        for (const auto& source : *propSource_)
            if (source.path == path && source.model) {
                PropModel pm;
                pm.path = path;
                pm.borrowed = source.model.get();
                propModels_.push_back(std::move(pm));
                return int(propModels_.size() - 1);
            }
    PropModel pm;
    pm.path = path;
    bool uploadStarted=false;
    try {
        pm.model = loadModel(path, read_);
        if (!pm.model)throw std::runtime_error("Model import returned no data");
        uploadStarted=true;
        if (!uploadModel(dev,*pm.model))
            throw std::runtime_error("GPU Model upload returned false");
    } catch (const std::exception& e) {
        if(uploadStarted) {
            const auto status=abortFailedModelUpload(dev,pm.model);
            if(status==FailedModelUploadDisposition::OrphanedWithoutGpuProof)
                warnings_.push_back("road prop " + path +
                    ": GPU completion unavailable; partial Model quarantined");
        } else pm.model.reset(); // CPU-only load, no GPU handles created
        warnings_.push_back("road prop " + path + ": " + e.what());
        if(strictStaging_ && uploadStarted)throw;
    }
    propModels_.push_back(std::move(pm));
    return propModels_.back().model ? int(propModels_.size() - 1) : -1;
}

namespace {

// `parts` is one part of the map: pieces with one material each.
std::unique_ptr<Model> toModel(const std::string& name, std::span<const fledge::RoadPiece> parts, const std::vector<int>& paints,
                               const std::vector<Image>& images, const std::vector<Material>& materials) {
    auto m = std::make_unique<Model>();
    m->path = name;
    m->materials = materials;
    for (auto& img : images) { Image b; b.name = img.name; b.tex = img.tex; b.borrowedTexture = true; b.repeat = true; b.width = img.width; b.height = img.height; m->images.push_back(b); }
    Node root; root.name = "roads"; root.mesh = 0;
    MeshDef md; md.name = name;
    for (const fledge::RoadPiece& piece : parts) {
        const uint32_t count = uint32_t(piece.corners.size() / 8);
        if (!count) continue;
        Primitive p;
        p.firstIndex = uint32_t(m->indices.size());
        p.indexCount = count;
        p.firstVertex = uint32_t(m->vertices.size());
        p.vertexCount = count;
        p.material = piece.material < fledge::kRoadPainted ? piece.material : paints[size_t(piece.material - fledge::kRoadPainted)];
        float3 lo{1e30f, 1e30f, 1e30f}, hi{-1e30f, -1e30f, -1e30f};
        for (uint32_t k = 0; k < count; ++k) {
            const float* c = &piece.corners[k * 8];
            ModelVertex v;
            v.pos = {c[0], c[1], c[2]};
            v.nrm = {c[3], c[4], c[5]};
            v.uv = {c[6], c[7]};
            if (!piece.colors.empty()) v.color = piece.colors[k];
            lo = {std::min(lo.x, v.pos.x), std::min(lo.y, v.pos.y), std::min(lo.z, v.pos.z)};
            hi = {std::max(hi.x, v.pos.x), std::max(hi.y, v.pos.y), std::max(hi.z, v.pos.z)};
            m->indices.push_back(p.firstVertex + k);
            m->vertices.push_back(v);
        }
        generateTangents(m->vertices, m->indices, p.firstIndex, p.indexCount);
        p.boundsMin = lo; p.boundsMax = hi;
        md.primitives.push_back(p);
    }
    if (md.primitives.empty()) return nullptr;
    m->meshes.push_back(md);
    m->nodes.push_back(root);
    m->finalize();
    return m;
}

std::vector<SpriteVertex> toSprites(const fledge::RoadPaper& paper) {
    std::vector<SpriteVertex> out(paper.colors.size());
    for (size_t i = 0; i < out.size(); ++i) {
        const float* c = &paper.corners[i * 5];
        SpriteVertex& v = out[i];
        v.pos = {c[0], c[1], c[2]};
        v.uv = {c[3], c[4]};
        v.color = paper.colors[i];
        v.team = 0;
        v.rpos = {c[0], c[1], c[2], 0};
    }
    return out;
}

mat4 toMatrix(const fledge::RoadThing& t) {
    mat4 m;
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) m.at(row, col) = t.axes[col * 3 + row];
        m.at(row, 3) = t.at[row];
    }
    return m;
}

// NEMI_RTS_ROAD_CHUNK_MERGE: off, 0 or 1 keep the parts of the map as they are, 2 and 4 merge as many along each side. Without
// it small networks merge by 2: fewer draws there are worth more than culling.
int roadPartGroup() {
    const char* value = std::getenv("NEMI_RTS_ROAD_CHUNK_MERGE");
    if (!value) return 0;
    const std::string_view v = value;
    return v == "off" || v == "0" || v == "1" ? 1 : v == "2" ? 2 : v == "4" ? 4 : 0;
}

} // namespace

void RoadView::buildUnpublished(gfx::Device& dev,
        const std::function<float(float, float)>& heightAt) {
    // Build only on a private candidate; the currently published road GPU
    // models, materials, surface samples and decals must remain untouched.
    dirty_ = false;
    ghostDirty_ = true;
    sunVsmBuildComplete_=true;
    if (net_.empty()) return;
    RoadModel made = buildRoadModel(net_, types_, {.cellMetres = cellMeters_, .heightAt = heightAt, .group = roadPartGroup()});
    fledge::RoadParts& parts = made.parts;
    geom_ = std::move(made.geometry);
    const std::vector<int> paints = paintedMaterials(dev, parts.paints);
    for (const fledge::RoadThing& t : parts.things) {
        const int k = propModel(dev, t.model);
        if (k >= 0) props_.push_back({k, toMatrix(t)});
        else sunVsmBuildComplete_ = false;
    }
    if (!parts.marks.colors.empty()) {
        decalMesh_ = decalBatch_.buildMesh(dev, toSprites(parts.marks));
        if(!decalMesh_.vb.valid())
            throw std::runtime_error("road staged decal buffer upload failed");
    }
    if (!parts.verges.colors.empty()) {
        vergeMesh_ = decalBatch_.buildMesh(dev, toSprites(parts.verges));
        if(!vergeMesh_.vb.valid())
            throw std::runtime_error("road staged verge buffer upload failed");
    }
    film_ = toSprites(parts.film);
    for (size_t i = 0; i + 9 <= parts.puddles.size(); i += 9) {
        const float* p = &parts.puddles[i];
        spots_.push_back({{p[0], p[1], p[2]}, {p[3], p[4]}, p[5], p[6], p[7], p[8] != 0});
    }
    surface_.clear();
    for (const fledge::RoadHeights& h : parts.heights)
        std::copy(h.steps.begin(), h.steps.end(), surface_[surfKey(h.x, h.z)].h);
    batchStats_.sourceChunks = size_t(parts.parts);
    batchStats_.mergeGroup = parts.group;
    std::vector<std::span<const fledge::RoadPiece>> chunks;
    for (size_t from = 0, to = 0; from < parts.pieces.size(); from = to) {
        while (to < parts.pieces.size() && parts.pieces[to].part == parts.pieces[from].part) ++to;
        chunks.push_back(std::span(parts.pieces).subspan(from, to - from));
    }
    if (parts.group > 1)
        std::fprintf(stderr, "[rts-road-merge] group=%d source-chunks=%d merged-chunks=%zu\n", parts.group, parts.parts, chunks.size());
    // Reserve before any GPU upload: successful publication into the chunk
    // vector cannot then throw on growth and strand GPU resources.
    chunks_.reserve(chunks_.size()+chunks.size());
    for (const auto& chunk : chunks) {
        auto m = toModel("roads", chunk, paints, images_, materials_);
        if (!m){sunVsmBuildComplete_=false;continue;}
        try {
            if (!uploadModel(dev,*m))
                throw std::runtime_error("GPU Model upload returned false");
            chunks_.push_back({std::move(m)});
        } catch (const std::exception& e) {
            const auto status=abortFailedModelUpload(dev,m);
            if(status==FailedModelUploadDisposition::OrphanedWithoutGpuProof)
                warnings_.push_back("road chunk: GPU completion unavailable; partial Model quarantined");
            warnings_.push_back(std::string("road chunk: ")+e.what());
            sunVsmBuildComplete_=false;
            if(strictStaging_)throw; // no partially published batch
        }
    }
    batchStats_.uploadedChunks = chunks_.size();
    // These counts describe uploaded road surfaces, not shadow/reflection
    // replays, viewport culling, or the separate custom decal draw callback.
    batchStats_.materials.resize(materials_.size());
    for (size_t i = 0; i < materials_.size(); ++i) {
        auto& dst = batchStats_.materials[i];
        const auto& material = materials_[i];
        dst.name = material.name;
        if (material.baseTex >= 0 && size_t(material.baseTex) < images_.size())
            dst.textureId = images_[size_t(material.baseTex)].tex.id;
    }
    for (const auto& chunk : chunks_) {
        if (!chunk.model) continue;
        std::vector<bool> touched(batchStats_.materials.size(), false);
        for (const auto& roadMesh : chunk.model->meshes) {
            for (const auto& p : roadMesh.primitives) {
                if (!p.indexCount) continue;
                ++batchStats_.primitives;
                batchStats_.triangles += size_t(p.indexCount) / 3;
                if (p.material < 0 || size_t(p.material) >= batchStats_.materials.size()) continue;
                auto& material = batchStats_.materials[size_t(p.material)];
                ++material.primitives;
                material.triangles += size_t(p.indexCount) / 3;
                touched[size_t(p.material)] = true;
            }
        }
        for (size_t i = 0; i < touched.size(); ++i)
            if (touched[i]) ++batchStats_.materials[i].chunks;
    }
}

struct RoadView::PreparedRebuild {
    gfx::Device* device=nullptr;
    uint64_t sourceRevision=0;
    std::unique_ptr<RoadView> staged;
    size_t priorImageCount=0;
    bool replaceGeometry=false,replaceFilm=false,replacePuddles=false,replaceGhost=false;
    bool committed=false;
    // The candidate is never submitted by a camera. It owns new Models and
    // generated images only; the previous kit's textures are borrowed.
    ~PreparedRebuild() noexcept {
        if(!device || !staged)return;
        auto& owner=*staged;
        for(auto& chunk:owner.chunks_)
            if(chunk.model)releaseModel(*device,*chunk.model);
        for(auto& prop:owner.propModels_)
            if(prop.model)releaseModel(*device,*prop.model);
        if(owner.ghostModel_)releaseModel(*device,*owner.ghostModel_);
        for(auto* mesh:{&owner.decalMesh_,&owner.vergeMesh_,
                        &owner.filmMesh_,&owner.puddleMesh_}) {
            if(mesh->vb.valid()) {
                device->destroyBuffer(mesh->vb);
                *mesh={};
            }
        }
        for(size_t i=priorImageCount;i<owner.images_.size();++i) {
            auto& img=owner.images_[i];
            if(img.tex.valid() && !img.borrowedTexture) {
                device->destroyTexture(img.tex);
                img.tex={};
            }
        }
    }
};

std::shared_ptr<RoadView::PreparedRebuild> RoadView::prepareRebuild(
        gfx::Device& dev,const std::function<float(float,float)>& heightAt,
        bool forceGround) {
    if(dev_!=&dev)
        throw std::logic_error("RoadView prepare: GPU owner mismatch");
    if(!needsVisualPreparation() && !forceGround)return {};
    // The road kit is needed only to build a network or a ghost; it stays
    // with this owner, and the candidate borrows it like any older kit.
    if(!net_.empty() || (ghost_.on && !ghost_.net.empty()))ensureKit(dev);
    auto candidate=std::make_shared<PreparedRebuild>();
    candidate->device=&dev;
    candidate->sourceRevision=stateRevision_;
    candidate->priorImageCount=images_.size();
    // Full map topology requires resampling the road and wheel surface
    // even when the authored road network itself is unchanged.
    candidate->replaceGeometry=dirty_ || forceGround;
    candidate->replaceFilm=candidate->replaceGeometry ||
        int(std::lround(wet_*32.f))!=wetStep_;
    candidate->replacePuddles=candidate->replaceGeometry ||
        int(std::lround(puddles_*32.f))!=puddleStep_;
    candidate->replaceGhost=candidate->replaceGeometry || ghostDirty_;
    candidate->staged=std::make_unique<RoadView>();
    RoadView& staged=*candidate->staged;
    staged.dev_=&dev;
    staged.strictStaging_=true;
    staged.read_=read_;
    staged.types_=types_;
    staged.cellMeters_=cellMeters_;
    staged.net_=net_;
    staged.hasNet_=hasNet_;
    staged.shift_=shift_;
    staged.ghost_=ghost_;
    staged.ghostDirty_=candidate->replaceGhost;
    staged.wet_=wet_;
    staged.puddles_=puddles_;
    staged.weatherSet_=weatherSet_;
    staged.mapWet_=mapWet_;
    staged.mapPuddles_=mapPuddles_;
    // Borrow live immutable overlay texture refs; the candidate owns no cache.
    staged.paint_=paint_;staged.verge_=verge_;
    staged.images_=images_;
    staged.materials_=materials_;
    staged.painted_=painted_;
    staged.warnings_=warnings_;
    // An exception from any of the CPU copies above still leaves the old
    // GPU kit in the original owner; the candidate destructor only releases
    // resources that it subsequently generated.
    for(auto& img:staged.images_)img.borrowedTexture=true;
    if(candidate->replaceGeometry) {
        staged.propSource_=&propModels_;
        struct ClearSource {
            RoadView& view;
            ~ClearSource(){view.propSource_=nullptr;}
        } clearSource{staged};
        staged.buildUnpublished(dev,heightAt);
    }else {
        // Weather/preview edits do not change lane geometry, wheel-surface
        // samples, decal paint, or the road presentation generation.
        staged.film_=film_;
        staged.spots_=spots_;
        staged.wetStep_=wetStep_;
        staged.puddleStep_=puddleStep_;
    }
    staged.buildWeather(dev);
    if(candidate->replaceGhost && staged.ghost_.on)
        staged.buildGhost(dev,heightAt);
    return candidate;
}

void RoadView::commitRebuild(std::shared_ptr<PreparedRebuild> candidate) noexcept {
    if(!candidate || candidate->committed)return;
    ++stateRevision_;
    candidate->committed=true;
    RoadView& staged=*candidate->staged;
    // The candidate copied old kit handles with borrowed flags. Transfer
    // their original ownership policy back to the live owner at publication.
    for(size_t i=0;i<candidate->priorImageCount;++i)
        staged.images_[i].borrowedTexture=images_[i].borrowedTexture;
    if(!candidate->replaceGeometry) {
        if(candidate->replaceFilm) {
            retireSpriteBuffer(*dev_,filmMesh_);
            filmMesh_=std::exchange(staged.filmMesh_,SpriteMesh{});
            wetStep_=staged.wetStep_;
        }
        if(candidate->replacePuddles) {
            retireSpriteBuffer(*dev_,puddleMesh_);
            puddleMesh_=std::exchange(staged.puddleMesh_,SpriteMesh{});
            puddleStep_=staged.puddleStep_;
        }
        if(candidate->replaceGhost) {
            retirement_.retireModel(*dev_,ghostModel_);
            ghostModel_=std::move(staged.ghostModel_);
            ghostDirty_=false;
        }
        images_.swap(staged.images_);
        materials_.swap(staged.materials_);
        painted_.swap(staged.painted_);
        warnings_.swap(staged.warnings_);
        return; // unchanged road geometry/surface generation
    }
    release(*dev_);
    // Borrowed props change owner (no GPU work); the rest retire as before.
    for(auto& p:staged.propModels_) {
        if(!p.borrowed)continue;
        for(auto& owned:propModels_)
            if(owned.model && owned.model.get()==p.borrowed) {
                p.model=std::move(owned.model);
                break;
            }
        p.borrowed=nullptr; // never publish a pointer the owner no longer holds
    }
    for(auto& p:propModels_)retirement_.retireModel(*dev_,p.model);
    propModels_.clear();
    chunks_.swap(staged.chunks_);
    sunVsmBuildComplete_=staged.sunVsmBuildComplete_;
    props_.swap(staged.props_);
    propModels_.swap(staged.propModels_);
    images_.swap(staged.images_);
    materials_.swap(staged.materials_);
    painted_.swap(staged.painted_);
    using std::swap;
    swap(geom_,staged.geom_);
    surface_.swap(staged.surface_);
    film_.swap(staged.film_);
    spots_.swap(staged.spots_);
    swap(batchStats_,staged.batchStats_);
    decalMesh_=std::exchange(staged.decalMesh_,SpriteMesh{});
    vergeMesh_=std::exchange(staged.vergeMesh_,SpriteMesh{});
    filmMesh_=std::exchange(staged.filmMesh_,SpriteMesh{});
    puddleMesh_=std::exchange(staged.puddleMesh_,SpriteMesh{});
    ghostModel_=std::move(staged.ghostModel_);
    wetStep_=staged.wetStep_;
    puddleStep_=staged.puddleStep_;
    ghostDirty_=false;
    warnings_.swap(staged.warnings_);
    dirty_=false;
    ++surfaceGeneration_;
}

void RoadView::rebuild(gfx::Device& dev,
        const std::function<float(float,float)>& heightAt) {
    // Legacy direct draw path remains supported outside GameView's global
    // prepare/commit frame phase.
    auto prepared=prepareRebuild(dev,heightAt);
    commitRebuild(std::move(prepared));
}

void RoadView::buildGhost(gfx::Device& dev, const std::function<float(float, float)>& heightAt) {
    if (!ghost_.on || ghost_.net.empty()) {
        ghostDirty_=false;
        retirement_.retireModel(dev,ghostModel_);
        return;
    }
    std::unique_ptr<Model> next;
    try {
        const RoadModel made = buildRoadModel(ghost_.net, types_, {.cellMetres = cellMeters_, .heightAt = heightAt, .single = true, .group = 1});
        const std::vector<int> paints = paintedMaterials(dev, made.parts.paints);
        next = toModel("road-ghost", made.parts.pieces, paints, images_, materials_);
        if (next && !uploadModel(dev,*next))
            throw std::runtime_error("road ghost GPU upload returned false");
    } catch (const std::exception& e) {
        const auto status=abortFailedModelUpload(dev,next);
        if(status==FailedModelUploadDisposition::OrphanedWithoutGpuProof)
            warnings_.push_back("road ghost: GPU completion unavailable; partial Model quarantined");
        warnings_.push_back(std::string("road ghost: ")+e.what());
        if(strictStaging_)throw;
        return;
    }
    retirement_.retireModel(dev,ghostModel_);
    ghostModel_=std::move(next);
    ghostDirty_=false;
}

void RoadView::setWeather(float wet, float puddles) {
    ++stateRevision_;
    weatherSet_ = true;
    wet_ = std::clamp(wet, 0.0f, 1.0f);
    puddles_ = std::clamp(puddles, 0.0f, 1.0f);
}

float RoadView::puddleScale(const PuddleSpot& p, float puddles) {
    if (puddles <= p.from) return 0.0f;
    return std::sqrt(std::clamp((puddles - p.from) / std::max(1.0f - p.from, 0.05f), 0.0f, 1.0f));   // grows fast, then slowly
}

void RoadView::buildWeather(gfx::Device& dev) {
    const int ws=int(std::lround(wet_*32)),ps=int(std::lround(puddles_*32));
    const bool updateFilm=ws!=wetStep_,updatePuddles=ps!=puddleStep_;
    if(!updateFilm && !updatePuddles)return;
    SpriteMesh stagedFilm{},stagedPuddles{};
    try {
        if(updateFilm && ws>0 && !film_.empty()) {
            std::vector<SpriteVertex> vertices=film_;
            const uint32_t alpha=uint32_t(std::lround(
                0.55f*float(ws)/32.0f*255.0f));
            for(auto& v:vertices)
                v.color=(v.color&0xffffffu)|(alpha<<24);
            stagedFilm=decalBatch_.buildMesh(dev,vertices);
            if(!stagedFilm.vb.valid())
                throw std::runtime_error("RoadView: wet film GPU upload failed");
        }
        if(updatePuddles) {
            const float level=float(ps)/32.0f;
            std::vector<SpriteVertex> vertices;
            const float u0=float(roadkit::kVergePuddleSlot)/
                float(roadkit::kVergeSlots)+0.001f;
            const float u1=float(roadkit::kVergePuddleSlot+1)/
                float(roadkit::kVergeSlots)-0.001f;
            for(size_t i=0;i<spots_.size() && ps>0;++i) {
                const PuddleSpot& p=spots_[i];
                const float k=puddleScale(p,level);
                if(k<=0.02f)continue;
                const float3 dl{p.dir.x*p.len*0.5f*k,0,
                                p.dir.y*p.len*0.5f*k};
                const float3 dw{-p.dir.y*p.width*0.5f*k,0,
                                  p.dir.x*p.width*0.5f*k};
                float3 c=p.c;
                c.y+=0.0025f;
                const float3 q[4]={c-dl-dw,c+dl-dw,c+dl+dw,c-dl+dw};
                const bool fu=(i&1)!=0,fv=(i&2)!=0;
                const float a0=fu?u1:u0,a1=fu?u0:u1;
                const float b0=fv?1.0f:0.0f,b1=fv?0.0f:1.0f;
                const float2 uv[4]={{a0,b0},{a1,b0},{a1,b1},{a0,b1}};
                const uint32_t alpha=uint32_t(std::lround(
                    std::min(1.0f,0.35f+k)*255.0f));
                const uint32_t tint=p.dirt?0xd2e2f0u:0xffffffu;
                for(int j=0;j<4;++j) {
                    SpriteVertex v{};
                    v.pos=q[j];
                    v.uv=uv[j];
                    v.color=tint|(alpha<<24);
                    v.team=0;
                    v.rpos={v.pos.x,v.pos.y,v.pos.z,0};
                    vertices.push_back(v);
                }
            }
            if(!vertices.empty()) {
                stagedPuddles=decalBatch_.buildMesh(dev,vertices);
                if(!stagedPuddles.vb.valid())
                    throw std::runtime_error("RoadView: puddle GPU upload failed");
            }
        }
    }catch(...) {
        // All candidates are never submitted, so no RHI fence is required.
        if(stagedFilm.vb.valid())dev.destroyBuffer(stagedFilm.vb);
        if(stagedPuddles.vb.valid())dev.destroyBuffer(stagedPuddles.vb);
        throw;
    }
    // Commit both replacements only when every requested GPU upload
    // succeeded, preserving the former film/puddles on late failures.
    if(updateFilm) {
        retireSpriteBuffer(dev,filmMesh_);
        filmMesh_=stagedFilm;
        wetStep_=ws;
    }
    if(updatePuddles) {
        retireSpriteBuffer(dev,puddleMesh_);
        puddleMesh_=stagedPuddles;
        puddleStep_=ps;
    }
}

float RoadView::candidateSurfaceAt(const std::shared_ptr<PreparedRebuild>& c,
        float x,float z,float terrain) const {
    return c && c->replaceGeometry ? c->staged->surfaceAt(x,z,terrain):surfaceAt(x,z,terrain);
}
void RoadView::drawCandidate(const std::shared_ptr<PreparedRebuild>& c,Renderer3D& r) {
    if(!c){drawPrepared(r);return;}
    if(r.wantsSunVsmCasterSources())r.rejectSunVsmCasterSource();
    if(c->committed || c->device!=dev_)throw std::logic_error("Road: stale candidate draw");
    auto& n=*c->staged;
    const auto exchange=[&]() noexcept {
        using std::swap;
        if(c->replaceGeometry) {
            swap(chunks_,n.chunks_);swap(props_,n.props_);swap(propModels_,n.propModels_);
            swap(decalMesh_,n.decalMesh_);swap(vergeMesh_,n.vergeMesh_);
        }
        if(c->replaceFilm)swap(filmMesh_,n.filmMesh_);
        if(c->replacePuddles)swap(puddleMesh_,n.puddleMesh_);
        if(c->replaceGhost)swap(ghostModel_,n.ghostModel_);
    };
    exchange();try {drawPrepared(r);}catch(...) {exchange();throw;}exchange();
}

void RoadView::draw(Renderer3D& r, const std::function<float(float, float)>& heightAt) {
    if (!dev_) return;
    if (dirty_) rebuild(*dev_, heightAt);
    if (ghostDirty_) {
        if (ghost_.on && !ghost_.net.empty()) ensureKit(*dev_);
        buildGhost(*dev_, heightAt);
    }
    buildWeather(*dev_);
    drawPrepared(r);
}
bool RoadView::captureSunVsmSurface(SunVsmSurfaceReceipt& proof,const Renderer3D& r,
        uint64_t expectedRevision,const PreparedRebuild* weatherCandidate)const{
    const RoadView* weather=weatherCandidate?weatherCandidate->staged.get():nullptr;
    if(weatherCandidate&&(!weather||weatherCandidate->replaceGeometry||
       (weatherCandidate->replaceGhost&&weather->ghostModel_)))return false;
    if(!dev_||!r.modelPacketDeviceMatches(*dev_)||!dev_->gpuHealthy()||
       !sunVsmBuildComplete_||dirty_||ghost_.on||
       (weatherCandidate&&weatherCandidate->replaceGhost?bool(weather->ghostModel_):bool(ghostModel_))||
       !sunVsmFinitePoint(shift_)||
       (active()&&chunks_.empty()&&props_.empty()))return false;
    proof.renderer=&r;proof.device=dev_;proof.revision=expectedRevision;
    proof.fence=dev_->gpuSubmissionFence();
    if(!proof.fence)return false;
    const auto overlay=[&](const SpriteMesh& mesh,const TextureRef& tex,size_t slot){
        if(!mesh.vb.valid())return mesh.quads==0;
        gfx::BufferInfo vb{};gfx::TextureInfo image{};
        if(!mesh.quads||!tex.valid()||!dev_->bufferInfo(mesh.vb,vb)||
           uint64_t(mesh.quads)*4*sizeof(SpriteVertex)>vb.logicalBytes||
           !dev_->textureInfo(tex.tex,image)||image.sampleCount!=1)return false;
        proof.overlays[slot]=mesh.vb.id;proof.overlays[slot+1]=mesh.quads;return true;
    };
    const auto& film=weatherCandidate&&weatherCandidate->replaceFilm?weather->filmMesh_:filmMesh_;
    const auto& puddle=weatherCandidate&&weatherCandidate->replacePuddles?weather->puddleMesh_:puddleMesh_;
    if(!overlay(decalMesh_,paint_,0)||!overlay(vergeMesh_,verge_,2)||
       !overlay(film,verge_,4)||!overlay(puddle,verge_,6))return false;
    proof.overlays[8]=paint_.tex.id;proof.overlays[9]=verge_.tex.id;
    const mat4 shift=mat4::translate(shift_);
    for(const auto& c:chunks_)if(!proof.add(c.model.get(),shift))return false;
    for(const auto& p:props_){
        if(p.model<0||size_t(p.model)>=propModels_.size()||
           !proof.add(propModels_[size_t(p.model)].get(),shift*p.xf))return false;
    }
    return true;
}
bool RoadView::appendSunVsmBounds(SunVsmEnvelopeBuilder& envelope,const Renderer3D& r,
        const std::shared_ptr<PreparedRebuild>& candidate)const{
    sunVsmReceipt_.reset();
    try{
        const RoadView* source=this;
        uint64_t expected=stateRevision_;
        if(candidate){
            if(candidate->device!=dev_||candidate->committed||!candidate->staged||
               candidate->sourceRevision!=stateRevision_||
               expected==std::numeric_limits<uint64_t>::max())return envelope.reject();
            if(candidate->replaceGeometry)source=candidate->staged.get();
            ++expected;
        }
        SunVsmSurfaceReceipt proof;
        const auto* weather=candidate&&!candidate->replaceGeometry?candidate.get():nullptr;
        if(!source->captureSunVsmSurface(proof,r,expected,weather)||!proof.append(envelope))return envelope.reject();
        sunVsmReceipt_=std::move(proof);return true;
    }catch(...){return envelope.reject();}
}
void RoadView::drawPrepared(Renderer3D& r) {
    bool qualified=false;
    auto receipt=std::exchange(sunVsmReceipt_,{});
    if(r.wantsSunVsmCasterSources()){
        try{
            SunVsmSurfaceReceipt current;
            qualified=receipt&&captureSunVsmSurface(current,r,stateRevision_)&&receipt->matches(current);
        }catch(...){qualified=false;}
        if(!qualified)r.rejectSunVsmCasterSource();
    }
    const bool shifted = shift_.x != 0 || shift_.y != 0 || shift_.z != 0;   // floating-origin hosts (setWorldShift)
    const mat4 shift = mat4::translate(shift_);
    for (auto& c : chunks_) {
        ModelDraw d;
        d.model = c.model.get();
        d.flags = kDrawStatic;
        if (shifted) d.world = shift;
        r.drawModel(d);
    }
    if ((decalMesh_.vb.valid() && paint_.valid()) ||
        (vergeMesh_.vb.valid() && verge_.valid()) ||
        filmMesh_.vb.valid() || puddleMesh_.vb.valid()) {
        // Each queued camera pass retains the exact handles selected by
        // this frame. Never re-read live RoadView SpriteMesh fields after
        // the host has published another road/weather generation.
        const SpriteMesh decal=decalMesh_,verge=vergeMesh_;
        const SpriteMesh film=filmMesh_,puddle=puddleMesh_;
        const TextureRef paint=paint_,vergeTexture=verge_;
        const mat4 projection=shifted?r.viewProj()*shift:r.viewProj();
        const bool receivesShadows=r.shadowQuality()>=ShadowQuality::Medium;
        SpriteBatch* spriteBatch=&decalBatch_; // pipeline owner, stable until idle-safe shutdown
        auto colour=[&r,spriteBatch,decal,verge,film,puddle,
                      paint,vergeTexture,projection,receivesShadows](gfx::Device& d) {
            SpriteLighting lighting;
            lighting.bind=[&r]{r.bindLitFrame();};
            lighting.receiveShadows=receivesShadows;
            lighting.bindReflection=[&r](int slot){r.lights.bind(2,1,slot);};
            if(verge.vb.valid() && vergeTexture.valid())
                spriteBatch->drawMesh(d,verge,vergeTexture.tex,projection,&lighting,true);
            if(film.vb.valid() && vergeTexture.valid())
                spriteBatch->drawMesh(d,film,vergeTexture.tex,projection,&lighting,true);
            if(decal.vb.valid() && paint.valid())
                spriteBatch->drawMesh(d,decal,paint.tex,projection,&lighting,true);
            if(puddle.vb.valid() && vergeTexture.valid())
                spriteBatch->drawWater(d,puddle,vergeTexture.tex,projection,lighting);
        };
        // Overlay receives ordinary shadows. It never writes VSM pages.
        if(!qualified||!r.queueSunVsmRoadOverlay(colour)){
            if(qualified)r.rejectSunVsmCasterSource();
            r.drawCustom(std::move(colour));
        }
    }
    for (auto& p : props_) {
        ModelDraw d;
        d.model = propModels_[size_t(p.model)].get();
        if (!d.model) continue;
        d.world = shifted ? shift * p.xf : p.xf;
        d.flags = kDrawStatic;
        r.drawModel(d);
    }
    if (ghostModel_) {
        ModelDraw d;
        d.model = ghostModel_.get();
        d.tint = ghost_.ok ? float4{1, 1, 1, 0.75f} : float4{1.0f, 0.35f, 0.3f, 0.7f};
        d.flags = kDrawNoCastShadow | kDrawFadeDepth;
        if (shifted) d.world = shift;
        r.drawModel(d);
    }
}

} // namespace nemi::roads
