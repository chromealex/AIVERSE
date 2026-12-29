#include "GameShoreView.h"
#include "../../roads/RoadKit.h"
#include "../../roads/RoadView.h"
#include "../../render/FailedModelUpload.h"
#include <cmath>
#include <map>
#include <stdexcept>

namespace nemi::game {

using namespace render;
using namespace water;

namespace {

using RV = roads::RoadView;

Image texture(int mat, int size) {
    Image img;
    img.rgba = fledge::shoreTile(mat, size);
    if (img.rgba.empty()) return img;
    img.width = img.height = size;
    img.repeat = true;
    img.name = "builtin:shore-" + std::to_string(mat);
    return img;
}
Material material(int mat) {
    Material m;
    m.vertexColors = true;
    switch (mat) {
    case GameShoreView::kStone: m.name = "shore_stone"; m.roughness = 0.9f; break;
    case GameShoreView::kRock: m.name = "shore_rock"; m.roughness = 0.95f; break;
    case GameShoreView::kSand: m.name = "shore_sand"; m.roughness = 1.0f; break;
    case GameShoreView::kFoam: m.name = "shore_foam"; m.alpha = AlphaMode::Blend; m.transparent = true; m.castShadow = false; m.roughness = 0.4f; break;
    case GameShoreView::kCanvas: m.name = "shore_canvas"; m.baseColor = {0.80f, 0.10f, 0.08f, 1}; m.doubleSided = true; m.roughness = 0.8f; break;
    case GameShoreView::kPaint: m.name = "shore_paint"; m.baseColor = {0.86f, 0.86f, 0.84f, 1}; m.roughness = 0.6f; break;
    default: break;
    }
    return m;
}
fledge::BankShores shoresOf(const ShoreTypes& T, const Network& N, const Geometry& G) {
    fledge::BankShores out;
    out.metre = 1.0f / T.cellMeters;
    for (auto& t : T.list) {
        auto look = shoreLook(t);
        look.thingsFrom = int(out.things.size());
        look.things = int(t.props.size());
        for (auto& p : t.props) {
            out.things.push_back({p.spacing, p.phase, p.offset, p.scale, !p.model.empty()});
            out.shapes.push_back(p.shape);
        }
        out.looks.push_back(look);
    }
    std::vector<std::pair<int, int>> spans;
    for (auto& B : N.bodies) {
        spans.push_back({int(out.segments.size()), int(B.shores.size())});
        for (auto& s : B.shores) out.segments.push_back({s.from, s.to, T.find(s.type), s.side});
    }
    for (auto& b : G.banks) {
        const auto [first, count] = spans[size_t(b.body)];
        out.banks.push_back({int(out.points.size()), int(b.pts.size()), first, count, N.bodies[size_t(b.body)].id, b.side, b.length});
        out.points.insert(out.points.end(), b.pts.begin(), b.pts.end());
    }
    return out;
}
const std::string& thingModel(const ShoreTypes& T, int thing) {
    size_t at = 0, i = size_t(thing);
    while (i >= T.list[at].props.size()) i -= T.list[at++].props.size();
    return T.list[at].props[i].model;
}

std::unique_ptr<Model> toModel(const std::string& name, fledge::BankPiece& piece, const std::vector<Image>& images, const std::vector<Material>& materials) {
    auto m = std::make_unique<Model>();
    m->path = name;
    m->materials = materials;
    for (auto& img : images) { Image b; b.name = img.name; b.tex = img.tex; b.borrowedTexture = true; b.repeat = true; b.width = img.width; b.height = img.height; m->images.push_back(b); }
    Node root; root.name = name; root.mesh = 0;
    MeshDef md; md.name = name;
    m->vertices = std::move(piece.vertices);
    m->indices = std::move(piece.corners);
    uint32_t vertex = 0, index = 0;
    for (auto& part : piece.parts) {
        Primitive p;
        p.firstIndex = index;
        p.indexCount = uint32_t(part.corners);
        p.firstVertex = vertex;
        p.vertexCount = uint32_t(part.vertices);
        p.material = part.material;
        p.boundsMin = part.low; p.boundsMax = part.high;
        for (uint32_t i = 0; i < p.indexCount; ++i) m->indices[index + i] += vertex;
        vertex += p.vertexCount;
        index += p.indexCount;
        md.primitives.push_back(p);
    }
    m->meshes.push_back(md);
    m->nodes.push_back(root);
    m->finalize();
    return m;
}

} // namespace

void GameShoreView::init(gfx::Device& dev, const Json& shoreTypes, FileReader reader) {
    if(dev_) {
        shutdown(*dev_);
        if(dev_)throw std::runtime_error(
            "shore View cannot rebind before verified GPU retirement");
    }
    dev_ = &dev;
    ++stateRevision_;
    read_ = std::move(reader);
    warnings_.clear();
    dirty_ = true;
    try { types_ = loadShoreTypes(shoreTypes); }
    catch (const std::exception& e) { warnings_.push_back(e.what()); types_ = loadShoreTypes(Json()); }
    // ensureKit() makes the kit for these types before the first shore is built
    materials_.clear();
    if (netJson_.isObject()) {   // new types: parse the network again
        try { net_ = parseNetwork(netJson_, types_); }
        catch (const std::exception& e) { warnings_.push_back(e.what()); net_ = Network{}; }
    }
}

void GameShoreView::ensureKit(gfx::Device& dev) {
    // Runs on the published owner before a candidate copies the kit. New
    // kit handles are not drawn by anything published, so no revision bump.
    if (!materials_.empty()) return;
    // A kit left by an earlier failed attempt never reached a draw.
    if (buildingKit_) retirement_.retireModel(dev, buildingKit_);
    // materials: the road kit's, then the shore kit's; the game's textures replace a surface's
    std::map<int, std::string> custom;
    for (auto& t : types_.list) for (auto& [surface, path] : t.textures) if (!custom.count(fledge::shoreMaterial(surface))) custom[fledge::shoreMaterial(surface)] = path;
    buildingKit_=std::make_unique<Model>();
    std::vector<Material> materials(size_t(kShoreMatEnd), Material{});
    for (int m = 0; m < kShoreMatEnd; ++m) {
        if (m >= RV::kMatCount && m < kStone) continue;
        Image img;
        if (auto it = custom.find(m); it != custom.end()) {
            std::string bytes;
            if (read_ && read_(it->second, bytes) && decodeImage(bytes, img)) { img.repeat = true; img.name = it->second; }
            else { warnings_.push_back("shore texture '" + it->second + "': cannot read"); img = Image{}; }
        }
        if (img.rgba.empty() && !img.compressed) img = m < RV::kMatCount ? roads::roadkit::texture(m) : (m == kStone || m == kRock || m == kSand || m == kFoam ? texture(m, m == kRock ? 512 : 256) : Image{});
        const bool upload=!img.rgba.empty() || img.compressed;
        const int tex=upload?addImage(dev,*buildingKit_,std::move(img)):-1;
        if(upload && tex<0)
            throw std::runtime_error("shore View: GPU kit texture allocation failed");
        Material mt = m < RV::kMatCount ? roads::roadkit::material(m) : material(m);
        if (m != kFoam) { mt.alpha = AlphaMode::Opaque; mt.transparent = false; }   // the road kit's verge grass is blended; shores are solid
        if (custom.count(m)) mt.baseColor = {1, 1, 1, mt.baseColor.w};
        mt.baseTex = tex;
        materials[size_t(m)] = mt;
    }
    images_=std::move(buildingKit_->images);
    buildingKit_.reset();
    for(auto& img:images_)img.borrowedTexture=false;
    materials_=std::move(materials);
}

void GameShoreView::inheritRuntimeStateForReload(const GameShoreView& old) {
    // The old GPU meshes and materials are never copied. Parsing the new
    // shore type kit will rebuild the water network against the new rules.
    netJson_=old.netJson_;
    net_=old.net_;
    dirty_=true;
}

void GameShoreView::release(gfx::Device& dev) {
    // Retain old cliff/beach/foam GPU allocations until an actual RHI
    // completion token proves that the last submitted frame is finished.
    for (auto& c : chunks_) retirement_.retireModel(dev,c);
    for (auto& c : transparent_) retirement_.retireModel(dev,c);
    chunks_.clear(); transparent_.clear(); props_.clear();
}

void GameShoreView::shutdown(gfx::Device& dev) {
    if(!dev_)return;
    if(dev_!=&dev)throw std::logic_error("shore View GPU owner mismatch");
    ++stateRevision_;
    sunVsmBuildComplete_=false;sunVsmReceipt_.reset();
    release(dev);
    for (auto& p : propModels_) retirement_.retireModel(dev,p.model);
    propModels_.clear();
    // A single explicit full GPU idle check at shutdown also protects
    // host-owned kit textures. Never destroy them if completion fails.
    if(!retirement_.completeForShutdown(dev)) {
        warnings_.push_back(
            "shore View shutdown: GPU idle unproven, resources held fail-closed");
        // Do not let GameView::shutdown() continue and tear down other GPU
        // owners after this host failed to establish a completion barrier.
        throw std::runtime_error("shore View GPU retirement barrier failed");
    }
    if(buildingKit_) {
        releaseModel(dev,*buildingKit_);
        buildingKit_.reset();
    }
    for (auto& img : images_) if (img.tex.valid()) {
        dev.destroyTexture(img.tex); img.tex = {};
    }
    images_.clear();
    dev_ = nullptr;
}

void GameShoreView::setMap(const Json& map) {
    ++stateRevision_;
    net_ = Network{};
    dirty_ = true;
    netJson_ = map["waterNetwork"];
    if (!netJson_.isObject()) { netJson_ = Json(); return; }
    try { net_ = parseNetwork(netJson_, types_); }
    catch (const std::exception& e) { warnings_.push_back(e.what()); net_ = Network{}; }
}

int GameShoreView::propModel(gfx::Device& dev, const std::string& path) {
    for (size_t i = 0; i < propModels_.size(); ++i) if (propModels_[i].path == path) return propModels_[i].model ? int(i) : -1;
    // Make publication allocation-safe BEFORE the GPU Model is created.
    propModels_.reserve(propModels_.size()+1);
    PropModel pm; pm.path = path;
    bool uploadStarted=false;
    try {
        pm.model=loadModel(path,read_);
        if(!pm.model)throw std::runtime_error("Model import returned no data");
        uploadStarted=true;
        if(!uploadModel(dev,*pm.model))
            throw std::runtime_error("GPU Model upload returned false");
    } catch(const std::exception& e) {
        if(uploadStarted) {
            const auto status=abortFailedModelUpload(dev,pm.model);
            if(status==FailedModelUploadDisposition::OrphanedWithoutGpuProof)
                warnings_.push_back("shore prop "+path+
                    ": GPU completion unavailable; partial Model quarantined");
        } else pm.model.reset();
        warnings_.push_back("shore prop "+path+": "+e.what());
    }
    propModels_.push_back(std::move(pm));
    return propModels_.back().model ? int(propModels_.size() - 1) : -1;
}

void GameShoreView::buildUnpublished(gfx::Device& dev, const std::function<float(float, float)>& heightAt, float waterY, int w, int h) {
    // Invoked ONLY on a private candidate owner whose published containers
    // are empty. Do not retire or mutate the live ShoreView here.
    dirty_ = false;
    sunVsmBuildComplete_=true;
    builtWaterY_ = waterY; builtW_ = w; builtH_ = h;
    if (net_.empty()) return;
    Geometry geom = buildGeometry(net_, w, h, types_.cellMeters);
    markOpen(geom, waterCells(net_, geom, w, h, types_.cellMeters), w, h);
    if(!geom.issues.empty())sunVsmBuildComplete_=false;
    for (auto& i : geom.issues) warnings_.push_back(i);
    auto shores = shoresOf(types_, net_, geom);
    shores.ground = &heightAt;
    shores.water = waterY;
    auto mesh = fledge::shoreMesh(shores);
    for (auto& p : mesh.models) {
        const int k = propModel(dev, thingModel(types_, p.thing));
        if (k >= 0) props_.push_back({k, p.at}); else sunVsmBuildComplete_=false;
    }
    chunks_.reserve(chunks_.size()+mesh.pieces.size());
    for (auto& piece : mesh.pieces) {
        if (piece.foam) continue;
        auto m = toModel("shores", piece, images_, materials_);
        try {
            if(!uploadModel(dev,*m))
                throw std::runtime_error("GPU Model upload returned false");
            chunks_.push_back(std::move(m));
        } catch(const std::exception& e) {
            const auto status=abortFailedModelUpload(dev,m);
            if(status==FailedModelUploadDisposition::OrphanedWithoutGpuProof)
                warnings_.push_back("shore chunk: GPU completion unavailable; partial Model quarantined");
            warnings_.push_back(std::string("shore chunk: ")+e.what());
            throw; // one late upload must cancel the entire candidate
        }
    }
    if (!mesh.pieces.empty() && mesh.pieces.back().foam) {
        auto m = toModel("shore-foam", mesh.pieces.back(), images_, materials_);
        transparent_.reserve(transparent_.size()+1);
        try {
            if(!uploadModel(dev,*m))
                throw std::runtime_error("GPU foam Model upload returned false");
            transparent_.push_back(std::move(m));
        } catch(const std::exception& e) {
            const auto status=abortFailedModelUpload(dev,m);
            if(status==FailedModelUploadDisposition::OrphanedWithoutGpuProof)
                warnings_.push_back("shore foam: GPU completion unavailable; partial Model quarantined");
            warnings_.push_back(std::string("shore foam: ")+e.what());
            throw; // never publish partial foam/bank scenery
        }
    }
}

struct GameShoreView::PreparedRebuild {
    gfx::Device* device=nullptr;
    uint64_t sourceRevision=0;
    std::unique_ptr<GameShoreView> staged;
    bool committed=false;
    ~PreparedRebuild() noexcept {
        if(!device || !staged)return;
        // These replacements never reached a submitted camera. The borrowed
        // shore material textures continue to belong to the active kit.
        for(auto& model:staged->chunks_)
            if(model)releaseModel(*device,*model);
        for(auto& model:staged->transparent_)
            if(model)releaseModel(*device,*model);
        for(auto& prop:staged->propModels_)
            if(prop.model)releaseModel(*device,*prop.model);
    }
};

std::shared_ptr<GameShoreView::PreparedRebuild> GameShoreView::prepareRebuild(
        gfx::Device& dev,const std::function<float(float,float)>& heightAt,
        float waterY,int w,int h,bool forceGround) {
    if(dev_!=&dev)
        throw std::logic_error("GameShoreView prepare: GPU owner mismatch");
    if(!needsVisualPreparation(waterY,w,h) && !forceGround)return {};
    // Only a water network draws with the kit; it stays with this owner.
    if(!net_.empty())ensureKit(dev);
    auto candidate=std::make_shared<PreparedRebuild>();
    candidate->device=&dev;
    candidate->sourceRevision=stateRevision_;
    candidate->staged=std::make_unique<GameShoreView>();
    GameShoreView& staged=*candidate->staged;
    staged.dev_=&dev;
    staged.read_=read_;
    staged.types_=types_;
    staged.net_=net_;
    staged.images_=images_;
    staged.materials_=materials_;
    staged.warnings_=warnings_;
    staged.dirty_=true;
    staged.buildUnpublished(dev,heightAt,waterY,w,h);
    return candidate;
}

void GameShoreView::commitRebuild(std::shared_ptr<PreparedRebuild> candidate) noexcept {
    if(!candidate || candidate->committed)return;
    ++stateRevision_;
    candidate->committed=true;
    GameShoreView& staged=*candidate->staged;
    release(*dev_);
    for(auto& p:propModels_)retirement_.retireModel(*dev_,p.model);
    propModels_.swap(staged.propModels_);
    chunks_.swap(staged.chunks_);
    sunVsmBuildComplete_=staged.sunVsmBuildComplete_;
    transparent_.swap(staged.transparent_);
    props_.swap(staged.props_);
    warnings_.swap(staged.warnings_);
    builtWaterY_=staged.builtWaterY_;
    builtW_=staged.builtW_;
    builtH_=staged.builtH_;
    dirty_=false;
}

void GameShoreView::rebuild(gfx::Device& dev,
        const std::function<float(float,float)>& heightAt,
        float waterY,int w,int h) {
    auto prepared=prepareRebuild(dev,heightAt,waterY,w,h);
    commitRebuild(std::move(prepared));
}

void GameShoreView::drawCandidate(const std::shared_ptr<PreparedRebuild>& c,Renderer3D& r) {
    if(!c){drawPrepared(r);return;}
    if(r.wantsSunVsmCasterSources())r.rejectSunVsmCasterSource();
    if(c->committed || c->device!=dev_)throw std::logic_error("Shore: stale candidate draw");
    c->staged->drawPrepared(r);
}

void GameShoreView::draw(Renderer3D& r, const std::function<float(float, float)>& heightAt, float waterY, int w, int h) {
    if (!dev_) return;
    if (dirty_ || waterY != builtWaterY_ || w != builtW_ || h != builtH_) rebuild(*dev_, heightAt, waterY, w, h);
    drawPrepared(r);
}
bool GameShoreView::captureSunVsmSurface(SunVsmSurfaceReceipt& proof,const Renderer3D& r,
        uint64_t expectedRevision)const{
    if(!dev_||!r.modelPacketDeviceMatches(*dev_)||!dev_->gpuHealthy()||
       !sunVsmBuildComplete_||dirty_||
       (active()&&chunks_.empty()&&props_.empty()))return false;
    proof.renderer=&r;proof.device=dev_;proof.revision=expectedRevision;
    proof.fence=dev_->gpuSubmissionFence();
    if(!proof.fence)return false;
    for(const auto& c:chunks_)if(!proof.add(c.get(),mat4{}))return false;
    for(const auto& c:transparent_)if(!proof.addNoncastingBlend(c.get(),mat4{}))return false;
    for(const auto& p:props_){
        if(p.model<0||size_t(p.model)>=propModels_.size()||
           !proof.add(propModels_[size_t(p.model)].model.get(),p.xf))return false;
    }
    return true;
}
bool GameShoreView::appendSunVsmBounds(SunVsmEnvelopeBuilder& envelope,const Renderer3D& r,
        const std::shared_ptr<PreparedRebuild>& candidate)const{
    sunVsmReceipt_.reset();
    try{
        const GameShoreView* source=this;
        uint64_t expected=stateRevision_;
        if(candidate){
            if(candidate->device!=dev_||candidate->committed||!candidate->staged||
               candidate->sourceRevision!=stateRevision_||
               expected==std::numeric_limits<uint64_t>::max())return envelope.reject();
            source=candidate->staged.get();++expected;
        }
        SunVsmSurfaceReceipt proof;
        if(!source->captureSunVsmSurface(proof,r,expected)||!proof.append(envelope))return envelope.reject();
        sunVsmReceipt_=std::move(proof);return true;
    }catch(...){return envelope.reject();}
}
void GameShoreView::drawPrepared(Renderer3D& r) {
    if(r.wantsSunVsmCasterSources()){
        auto receipt=std::exchange(sunVsmReceipt_,{});
        try{
            SunVsmSurfaceReceipt current;
            if(!receipt||!captureSunVsmSurface(current,r,stateRevision_)||!receipt->matches(current))
                r.rejectSunVsmCasterSource();
        }catch(...){r.rejectSunVsmCasterSource();}
    }
    for (auto& c : chunks_) { ModelDraw d; d.model = c.get(); d.flags = kDrawStatic; r.drawModel(d); }
    for (auto& p : props_) { ModelDraw d; d.model = propModels_[size_t(p.model)].model.get(); d.world = p.xf; d.flags = kDrawStatic; r.drawModel(d); }
    for (auto& c : transparent_) { ModelDraw d; d.model = c.get(); d.flags = kDrawNoCastShadow | kDrawTransparent; r.drawModel(d); }
}

} // namespace nemi::game
