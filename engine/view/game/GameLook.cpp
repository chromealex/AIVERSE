#include "ModelPlacement.h"
#include "engine/view/MaterialLibraryFiles.h"
// "view" blocks of types: model loading (with shape fallback), placement fix-up, material
// overrides, clip mapping and procedural animation presets. Problems become warnings with the
// type id, never errors: a broken model must not stop a game from starting.
#include "GameView.h"
#include "ModelLodOverride.h"
#include "Game2DView.h"
#include "engine/animation/ModelPoseRetarget.h"
#include "engine/view/ModelPublicationEpoch.h"
#include "GameModelStreaming.h"
#include "engine/view/AppearanceAuthoringService.h"
#include "engine/render/MacroResidentNormalBake.h"
#include "engine/view/AppearanceChoiceAuthoring.h"
#include "engine/view/TextureGraphGpuOwner.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <iterator>
#include <stdexcept>
#include <unordered_set>

namespace nemi::game {

using namespace render;

namespace {
// Prevent synchronous native callbacks from recursively mutating this host.
// This does not lock the GPU/cache or certify arbitrary external raw roots.
struct NativeGraphCallbackScope final {
    bool& active;
    explicit NativeGraphCallbackScope(bool& flag):active(flag){
        if(active)throw std::logic_error("nested native graph callback");
        active=true;
    }
    NativeGraphCallbackScope(const NativeGraphCallbackScope&)=delete;
    NativeGraphCallbackScope& operator=(const NativeGraphCallbackScope&)=delete;
    ~NativeGraphCallbackScope(){active=false;}
};
float num(const Json& j, float def) { return j.isNumber() ? float(j.toDouble(def)) : def; }
} // namespace

Json GameView::resolveMaterial(const UnitType& t, const Json& ref, int depth) {
    return view::AppearanceAuthoringService::resolveMaterial(
        materialLib_,ref,[this,&t](const std::string& message) {
            warn(t,message);
        },depth);
}

void GameView::applyMaterial(gfx::Device& dev, const UnitType& t,
                            Model& model, Material& material,const Json& ref) {
    // Resolve the existing shared authoring layer once. Optional normal
    // relief preparation is an asset operation, never a renderer draw.
    auto resolved=view::AppearanceAuthoringService::resolveMaterial(
        materialLib_,ref,[this,&t](const std::string& message){warn(t,message);});
    resolved.erase("base");resolved.erase("use");
    const auto normalPath=resolved.getStr("normalMap");
    macro::MaterialProfile profile;
    const bool prepareRelief=resolved.has("aiverseMacro")&&
        macro::validMacroLibraryTexturePath(normalPath)&&
        macro::validateLibraryMacroProfile(resolved["aiverseMacro"],profile)&&
        (profile.mode==macro::MaterialMode::Normal||profile.mode==macro::MaterialMode::Granular)&&
        profile.maxDetail>=2;
    view::AppearanceAuthoringService::applyMaterial(
        material,Json::object(),resolved,
        [&](const std::string& path) {
            return loadTexture(dev,t,model,path,prepareRelief&&path==normalPath);
        },
        [this,&t](const std::string& message) {warn(t,message);});
    if(!prepareRelief||!macro::residentNormalReliefRequested(material))return;
    std::string reason;
    if(activeImageTransaction_){
        if(!macro::stageResidentNormalRelief(dev,*activeImageTransaction_,model,material,normalPath,&reason))
            warn(t,reason+"; retaining MACRO fallback");
    }else{
        render::ModelImageUploadTransaction images(dev,imageRollback_,gpuDeviceLease_);
        // The material is a local choice under construction, not a live
        // draw snapshot. Publish its derived index only after commit.
        auto prepared=material;
        if(macro::stageResidentNormalRelief(dev,images,model,prepared,normalPath,&reason)){
            images.commit();
            material.macroDerivedHeightTex=prepared.macroDerivedHeightTex;
        }else warn(t,reason+"; retaining MACRO fallback");
    }
}

void GameView::warn(const UnitType& t, const std::string& msg) {
    std::string w = "type '" + t.id + "': " + msg;
    if (std::find(warnings_.begin(), warnings_.end(), w) != warnings_.end()) return;
    std::fprintf(stderr, "view: %s\n", w.c_str());
    warnings_.push_back(std::move(w));
}

render::ModelReadLease GameView::readModelOf(uint16_t type, size_t choice) const {
    if(nativeGraphCallbackActive_ || strictAppearanceReload_)return {};
    // Validate the cache owner before reading choice storage. The temporary
    // coarse scope is released on return; only the exact lease survives.
    const auto scope=resources_.acquireFrameReadScope();
    if(!scope)return {};
    return resources_.acquireModelRead(modelOf(type,choice));
}

const Model* GameView::modelOf(uint16_t type, size_t choice) const {
    return type < looks_.size() && choice < looks_[type].models.size() ? looks_[type].models[choice].model : nullptr;
}

const Model* GameView::projectileModelOf(uint16_t type,size_t weapon) const {
    if(type>=looks_.size()||weapon>=looks_[type].projectiles.size())return nullptr;
    return looks_[type].projectiles[weapon].model;
}

void GameView::buildLook(gfx::Device& dev, const UnitType& t, TypeLook& L) {
    const Json& v = t.view;
    L.structure = t.structure;
    L.air = t.layer & kLayerAir;
    // a flyer gets a shadow blob to read its height by; a prop that only uses the air layer to stay out of the way
    // (it never moves: a stop marker, a support) gets none - it showed as a black ring on the ground
    L.flyer = L.air && t.speed > Real{};
    const LookWarning say = [&](const std::string& message) { warn(t, message); };
    if (!readLook(t, L, say) && strictAppearanceReload_) throw std::runtime_error("invalid impactHeight");
    L.sx = t.structure ? float(t.footprintW) : 1.0f;
    L.sz = t.structure ? float(t.footprintH) : 1.0f;
    // Projectile models borrow the same cache and retirement owner as unit models.
    if (v.has("projectiles")) {
        if (!v["projectiles"].isObject()) {
            warn(t,"projectiles: expected object keyed by weapon ID");
            if(strictAppearanceReload_)throw std::runtime_error("invalid projectiles appearance");
        } else {
            L.projectiles.resize(t.weapons.size());
            for (const auto& [id, authored] : v["projectiles"].members()) {
                try {
                    const auto it=std::find_if(t.weapons.begin(),t.weapons.end(),
                        [&](const WeaponDef& weapon){return weapon.id==id;});
                    if(it==t.weapons.end())throw std::runtime_error("unknown weapon '"+id+"'");
                    auto& shot=L.projectiles[size_t(it-t.weapons.begin())];
                    shot.config=view_adapter::parseProjectileAppearance(authored);
                    shot.model=loadModelCached(dev,t,shot.config.model);
                    if(!shot.model)throw std::runtime_error("could not load model '"+shot.config.model+"'");
                    if(!shot.config.clip.empty()) {
                        shot.clip=shot.model->findClip(shot.config.clip);
                        if(shot.clip<0) {
                            warn(t,"projectiles."+id+": missing clip '"+shot.config.clip+"'; using bind pose");
                            if(strictAppearanceReload_)throw std::runtime_error("projectile clip not found");
                        }
                    }
                } catch(const std::exception& error) {
                    warn(t,"projectiles."+id+": "+error.what());
                    if(strictAppearanceReload_)throw;
                }
            }
        }
    }
    L.unitSpeed = float(t.speed.toDouble());
    // "model": "a.glb" | ["a.glb", "b.vox"] (one picked per object) | entries {"file": "b.vox", ...}
    // whose other keys replace the view keys for that model (different nodes, materials, height)
    std::vector<std::pair<std::string, Json>> entries;
    // A choice needs appearance defaults, not a copy of the entire variant list.
    // Large character palettes otherwise duplicate O(choices squared) JSON data.
    Json choiceDefaults = v;
    choiceDefaults.erase("model");
    if (v["model"].isString()) entries.emplace_back(v["model"].str(), v);
    const auto initialChoices = firstModels(v);
    for (size_t index = 0; index < v["model"].items().size(); ++index) {
        if (deferredLoading_ && deferAppearanceVariants_ && std::find(initialChoices.begin(), initialChoices.end(), index) == initialChoices.end()) {
            L.pendingVariants.push_back(index); continue;
        }
        const auto& p = v["model"][index];
        if (p.isString()) entries.emplace_back(p.str(), choiceDefaults);
        else if (p.isObject()) {
            Json merged = choiceDefaults;
            for (const auto& [k, val] : p.members()) if (k != "file") merged.set(k, val);
            if (p.getStr("file").empty()) warn(t, "model entry without \"file\"");
            else entries.emplace_back(p.getStr("file"), std::move(merged));
        }
    }
    std::vector<Json> views;   // the view block of each loaded model
    for (const auto& [p, view] : entries) {
        ModelChoice ch;
        if (loadChoice(dev, t, view, p, ch)) { L.models.push_back(std::move(ch)); views.push_back(view); }
    }
    L.shape = L.models.empty();
    if (L.shape) {
        std::string shape = v.getStr("shape", t.structure ? (t.resourceNode >= 0 ? "mine" : "structure") : "generic");
        if (!resources_.contains("shape:" + shape)) {
            warn(t, "unknown shape '" + shape + "'");
            shape = t.structure ? "structure" : "generic";
        }
        ModelChoice ch;
        ch.model = resources_.find("shape:" + shape);
        ch.materials = ch.model->materials;
        configureChoice(dev, t, v, ch, true);
        L.models.push_back(std::move(ch));
    }
    auto procedural = [&](ModelChoice& ch, const Json& vv) { configureMotions(t, vv, L, ch, say); };
    for (size_t i = 0; i < L.models.size(); ++i) {
        const Json& vv = i < views.size() ? views[i] : v;
        procedural(L.models[i], vv);
        configureExtras(dev, t, vv, L.models[i]);
        finishChoice(t, L.models[i]);
    }
    // ---- LOD: farther models share the clips (by name) and nodes (by name) of models[0]
    if (!L.shape) {
        for (const auto& lj : v["lod"].items()) {
            ModelChoice lc;
            if (!loadChoice(dev, t, v, lj.getStr("model"), lc)) continue;
            lc.lodDistance = num(lj["distance"], 30) * modelLodOverride(1.f);
            const Model& base = *L.models[0].model;
            for (const auto& c0 : base.clips) lc.clipMap.push_back(lc.model->findClip(c0.name));
            // Every game uses the same name-based authoring helper;
            // the resulting explicit source-to-visual map is compiled once.
            auto retarget=std::make_shared<view::ModelPoseRetarget>(
                view::makeNamedModelPoseRetarget(base,*lc.model));
            lc.nodeMap=retarget->sourceNodeForVisual; // historical fallback only
            if(auto plan=view::compileModelPoseRetarget(
                   base,*lc.model,*retarget,
                   L.models[0].modelGeneration,lc.modelGeneration)) {
                lc.poseRetarget=std::move(retarget);
                lc.compiledPoseRetarget=std::move(plan);
            }else {
                // Only author-time failure diagnostics, never per crowd draw.
                // Keep the older, uncompiled LOD behavior for compatibility
                // until the editor's model visual parity suite is verified.
                const auto report=view::describeModelPoseRetarget(
                    base,*lc.model,*retarget,
                    L.models[0].modelGeneration,lc.modelGeneration);
                warn(t,"LOD '" + lc.model->path + "' retarget rejected: " +
                    view::modelPoseRetargetIssueName(report.issue) +
                    " (visual node " + std::to_string(report.targetNode) +
                    ", matched " + std::to_string(report.mappedNodes) +
                    ", unbound " + std::to_string(report.unboundNodes) + ")");
            }
            std::copy(std::begin(L.models[0].clips), std::end(L.models[0].clips), lc.clips);
            lc.clipNumbers = L.models[0].clipNumbers; lc.clipEvents = L.models[0].clipEvents;
            procedural(lc, v);
            configureExtras(dev, t, v, lc);
            lc.attach.clear(); lc.fx.clear(); lc.legs.clear(); lc.additive.clear(); // far away: no sockets, effects, IK
            finishChoice(t, lc);
            L.lods.push_back(std::move(lc));
        }
        std::sort(L.lods.begin(), L.lods.end(), [](const ModelChoice& x, const ModelChoice& y) { return x.lodDistance < y.lodDistance; });
    }
    // ---- stages: construction progress or damage swap the model / material variant
    bool buildStages = false;
    for (const auto& sj : v["stages"].items()) {
        Stage st;
        st.build = sj.has("build") ? num(sj["build"], 0) : -1;
        st.hp = sj.has("hp") ? num(sj["hp"], 1) : -1;
        if (st.build < 0 && st.hp < 0) { warn(t, "stages: each stage needs \"build\" or \"hp\""); continue; }
        if (sj.has("model")) {
            if (!loadChoice(dev, t, v, sj.getStr("model"), st.choice)) continue;
            procedural(st.choice, v);
        } else {
            st.choice = L.models[0];
        }
        if (sj.has("variant")) {
            st.choice.variant = st.choice.model->findVariant(sj.getStr("variant"));
            if (st.choice.variant < 0) warn(t, "stages: variant '" + sj.getStr("variant") + "' not found in " + st.choice.model->path);
        }
        if (sj.has("model")) { // another model: node-specific parts of the type's view do not apply to it
            auto& pr = st.choice.procs;
            pr.erase(std::remove_if(pr.begin(), pr.end(), [&](const ProcAnim& pa) { return !pa.nodeName.empty() && st.choice.model->findNode(pa.nodeName) < 0; }), pr.end());
        } else {
            configureExtras(dev, t, v, st.choice);
        }
        configureExtras(dev, t, sj, st.choice);
        finishChoice(t, st.choice);
        buildStages |= st.build >= 0;
        L.stages.push_back(std::move(st));
    }
    if (buildStages && !v["construction"].isString()) L.construction = Construction::Stages;
}

bool GameView::prepareType(uint16_t type, bool allVariants) {
    // Do not consume a ready CPU result or advance its publication cursor
    // while an owner-thread Model reader is alive. Retry on the next tick.
    if(modelMutationBlocked())return false;
#ifndef __EMSCRIPTEN__
    if (!asyncReader_ || !rules_ || type >= loadedTypes_.size() || (typeCurrent(type) && !allVariants)) return true;
    const auto& original = rules_->types[type];
    UnitType coarse; const UnitType* selected=&original;
    const auto path=requestedModels_[type].empty()?original.view["streaming"].getStr("detailModel"):requestedModels_[type];
    if(!path.empty()){coarse=original;coarse.view.set("model",Json::string(path));selected=&coarse;}
    const auto& t = *selected;
    GeometryPolicy policy;
    try { policy = parseGeometryPolicy(t.view["geometry"]); } catch (const std::exception&) {}
    const bool geometry = policy.clusters || policy.shadowClusters || policy.occluder;
    if (!resources_.preparation().matches(int(type),allVariants)) {
        resources_.preparation().begin(int(type),allVariants);
        const auto discover=[&](const Json& authored) {
            view_adapter::discoverModelPaths(authored,geometry,
                [&](const std::string& key) {
                    return resources_.contains(key);
                },
                [&](const std::string& path,const std::string& key) {
                    resources_.preparation().appendPath(path,key);
                });
        };
        if (!allVariants && deferredLoading_ && deferAppearanceVariants_ && t.view["model"].isArray() && t.view["streaming"].getInt("initialModels", 0) > 0) {
            Json initialView = t.view, choices = Json::array();
            for (size_t index : firstModels(t.view)) choices.push(t.view["model"][index]);
            initialView.set("model", std::move(choices));
            discover(initialView);
        } else discover(t.view);
    }
    if (resources_.preparation().busy()) {
        if (!resources_.preparation().ready()) return false;
        auto result = resources_.preparation().take();
        for (const auto& message : result.warnings) warn(t, message);
        // A runtime spawn can have synchronously cached the same file while the worker ran.
        const auto& key = resources_.preparation().current().second;
        try {
            const bool published=resources_.publishPrepared(
                *dev_,key,std::move(result));
            if(!published && !resources_.contains(key))
                warn(t,"async Model upload failed for "+key);
        }catch(const std::exception& e) {
            // publishPrepared has already queued any partially uploaded
            // Model for GPU-safe retirement; do not retry the same worker
            // result or leave preparation stalled on its failed key.
            warn(t,std::string("async Model publish: ")+e.what());
        }
        resources_.preparation().advance();
    }
    if (resources_.preparation().hasRemaining()) {
        const auto path = resources_.preparation().current().first;
        const auto reader = modelReader(asyncReader_);
        const auto textures = resources_.textures();
        const bool prepareSkin = t.view.getStr("skinning", "auto") != "palette" && !t.view.has("animationGraph") && !t.view.getBool("programmableAnimation");
        resources_.preparation().launch(path,[path, reader, geometry, prepareSkin, textures] {
            return view_adapter::prepareModelCpu(
                path,reader,textures,{geometry,prepareSkin});
        });
        return false;
    }
    resources_.preparation().clearResource();
#else
    (void)type; (void)allVariants;
#endif
    return true;
}

size_t GameView::pendingModelVariants() const {
    size_t n = 0;
    for (const auto& look : looks_) n += look.pendingVariants.size() - look.nextVariant;
    return n;
}

void GameView::streamModelVariants(double budgetMs) {
    if (!rules_ || !dev_ || budgetMs <= 0 || modelMutationBlocked()) return;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::microseconds(int64_t(budgetMs * 1000));
    for (size_t type = 0; type < looks_.size(); ++type) {
        auto& look = looks_[type];
        if (!typeLoaded(uint16_t(type)) || look.nextVariant == look.pendingVariants.size()) continue;
        if (!prepareType(uint16_t(type), true)) return;
        const auto& t = rules_->types[type];
        Json defaults = t.view; defaults.erase("model");
        while (look.nextVariant < look.pendingVariants.size()) {
            const auto index = look.pendingVariants[look.nextVariant++];
            const auto& entry = t.view["model"][index];
            const auto path = entry.isString() ? entry.str() : entry.getStr("file");
            Json view = defaults;
            if (entry.isObject()) for (const auto& [key, value] : entry.members()) if (key != "file") view.set(key, value);
            ModelChoice choice;
            if (loadChoice(*dev_, t, view, path, choice)) {
                configureMotions(t, view, look, choice, [&](const std::string& message) { warn(t, message); });
                configureExtras(*dev_, t, view, choice);
                finishChoice(t, choice);
                // Append only: EntityAnim::choice, its graph and model stay valid for existing people.
                look.models.push_back(std::move(choice));
            }
            if (look.nextVariant < look.pendingVariants.size() && std::chrono::steady_clock::now() >= deadline) return;
        }
        look.pendingVariants.clear(); look.nextVariant = 0;
#ifndef __EMSCRIPTEN__
        for (const auto& path : resources_.preparation().paths()) {
            auto it = resources_.models().find(path.second);
            if (it != resources_.models().end() && it->second) std::vector<float>().swap(it->second->baked.pending);
        }
        resources_.preparation().reset();
#endif
        if (std::chrono::steady_clock::now() >= deadline) return;
    }
}

bool GameView::warmPipelines(render::Renderer3D& renderer, uint16_t type) {
    if (!typeLoaded(type)) return false;
    bool ready=true;
    const auto& look=looks_[type];
    for(const auto& choice:look.models) if(choice.model) ready=renderer.warmModelPipelines(*choice.model,&choice.materials) && ready;
    for(const auto& choice:look.lods) if(choice.model) ready=renderer.warmModelPipelines(*choice.model,&choice.materials) && ready;
    for(const auto& shot:look.projectiles) if(shot.model) ready=renderer.warmModelPipelines(*shot.model,&shot.model->materials) && ready;
    return ready;
}

void GameView::trimTypes(const std::vector<bool>& keep, bool compact) {
    // Refuse before clearing TypeLooks or animation sources; the cache
    // itself also rejects eviction while a scoped reader is active.
    if (!dev_ || keep.size()!=looks_.size() || modelMutationBlocked()) return;
#ifndef __EMSCRIPTEN__
    if (resources_.preparation().active()) return; // prepared models do not yet have looks
#endif
    bool changed=compact;
    for (size_t t=0;t<keep.size();++t) if (!keep[t] && loadedTypes_[t]) {
        looks_[t]=TypeLook{}; loadedTypes_[t]=false; changed=true;
    }
    if (!changed) return;
    // Detach MotionWeave presentation sources of unloaded types BEFORE their
    // Models are released below: MotionWeaveSourceBridge::sync would
    // otherwise snapshot the player of a retired Model on the next frame.
    std::vector<uint64_t> sourceIds;
    for (const auto& [id,handle] : anims_) {
        const auto& animation = anims_.at(handle);
        (void)id;
        if (animation.type<keep.size() && !keep[animation.type] &&
            animation.genericViewId!=0)
            sourceIds.push_back(animation.genericViewId);
    }
    if (genericView_ && !sourceIds.empty())
        genericView_->forgetSources(sourceIds);
    for (auto it=anims_.begin();it!=anims_.end();) {
        const auto& state = anims_.at(it->second);
        if (state.type>=keep.size() || !keep[state.type]) it=anims_.erase(it); else ++it;
    }
    // Large projects can keep hundreds of model assets. A hash set makes
    // reclamation linear instead of repeatedly scanning the entire keep list.
    std::unordered_set<const render::Model*> used;
    used.reserve(resources_.models().size());
    auto visit=[&](const ModelChoice& c){
        if(c.model)used.insert(c.model);
        for(const auto& a:c.attach)if(a.model)used.insert(a.model);
    };
    for(const auto& look:looks_) {
        for(const auto& c:look.models)visit(c);
        for(const auto& c:look.lods)visit(c);
        for(const auto& s:look.stages)visit(s.choice);
        for(const auto& shot:look.projectiles)if(shot.model)used.insert(shot.model);
    }
    const size_t released=resources_.trimUnused(*dev_,used,
        [this](const render::Model* model) {
            animationCache_.erase(model);
        });
    if(std::getenv("NEMI_STREAM_TRACE"))std::fprintf(stderr,"[residency] released=%zu models=%zu textures=%zu\n",released,resources_.models().size(),resources_.textures()->gpuCount());
}

// A hot reload is a new GPU/Model publication, not a new gameplay spawn.
// Capture only named playback clocks and presentation event ages; old
// Graph, Animator, pose, rig and Model* must be destroyed before eviction.
// Bounded even if the host repeatedly reloads sources for unseen entities.
void GameView::rememberReloadPlayback(uint64_t key,const EntityAnim& state) noexcept {
    // State preservation is best-effort, never a prerequisite for a safe
    // source/graph transaction. Allocation failure falls back to restart
    // rather than interrupting committed GPU/publication cleanup.
    try {
    if (!appearanceHistory_.acceptsReload(key, frame_)) return;
    ReloadPlayback snapshot;
    snapshot.type=state.type;
    snapshot.choice=state.choice;
    snapshot.capturedFrame=frame_;
    if(!state.genericViewPose && !state.wasGenericViewPose) {
        snapshot.graph=state.graph.snapshotPlayback();
        // Legacy Animator publishes no independent ECS graph clock.
        // Capture ONLY a stable, unblended base clip; cross-fades and
        // secondary layers must restart safely on different model rigs.
        const auto* oldModel=state.anim.model();
        const int oldClip=state.anim.clip(0);
        const auto sampled=state.anim.baseSample();
        if(oldModel && state.baseKind>=0 && state.baseKind<kAnimCount &&
           oldClip>=0 && size_t(oldClip)<oldModel->clips.size() &&
           sampled.clipA==oldClip && sampled.clipB<0 &&
           oldModel->clips[size_t(oldClip)].duration>0.f &&
           std::isfinite(state.anim.time(0))) {
            snapshot.baseClip=oldModel->clips[size_t(oldClip)].name;
            snapshot.basePhase=std::clamp(
                state.anim.time(0)/
                    oldModel->clips[size_t(oldClip)].duration,
                0.f,1.f);
            snapshot.baseLoop=sampled.loopA;
            snapshot.baseKind=state.baseKind;
        }
    }
    std::copy(std::begin(state.eventAge),std::end(state.eventAge),
              std::begin(snapshot.eventAge));
    snapshot.castAge=state.castAge;
    snapshot.deathAge=state.deathAge;
    snapshot.phase=state.phase;
    snapshot.yaw=state.yaw;
    snapshot.speed=state.speed;
    snapshot.lastPos=state.lastPos;
    snapshot.dead=state.dead;
    appearanceHistory_.put(key, std::move(snapshot));
    }catch(...) {
        // Graph/Model source invalidation remains safe with no snapshot.
    }
}

// Invalidate model-source dependencies as one render-thread transaction.
// No affected Model/Graph pointers may survive the release barrier. Keep
// unaffected TypeLooks and MotionWeave players alive to preserve their clocks.
std::vector<std::string> GameView::modelSourcesOf(size_t type) const {
    std::vector<std::string> out;
    if (!rules_ || type >= rules_->types.size()) return out;
    view_adapter::discoverModelPaths(rules_->types[type].view, false, [](const std::string&) { return false; },
        [&](const std::string& path, const std::string&) {
            if (std::find(out.begin(), out.end(), path) == out.end()) out.push_back(path);
        });
    // model:TYPE (index 0) is the type's own model whatever the authoring key order: a portrait, LOD or
    // stage model listed before it in the JSON must not take index 0.
    const std::string main = rules_->types[type].view.getStr("model");
    if (const auto it = std::find(out.begin(), out.end(), main); !main.empty() && it != out.end())
        std::rotate(out.begin(), it, it + 1);
    return out;
}

bool GameView::setModelSourceOverride(const std::string& path, std::shared_ptr<const std::string> bytes) {
    if (path.empty() || modelMutationBlocked()) return false;
    bool known = false;
    for (size_t t = 0; rules_ && t < rules_->types.size() && !known; ++t)
        for (const auto& source : modelSourcesOf(t)) if (source == path) { known = true; break; }
    if (!known) return false;
    auto next = modelOverrides_ ? std::make_shared<std::map<std::string, std::shared_ptr<const std::string>>>(*modelOverrides_)
                                : std::make_shared<std::map<std::string, std::shared_ptr<const std::string>>>();
    if (bytes) (*next)[path] = std::move(bytes);
    else next->erase(path);
    modelOverrides_ = std::move(next);
    return true;
}

size_t GameView::reloadModelSources(const std::vector<std::string>& sources) {
    if(!dev_ || !rules_ || sources.empty() || modelMutationBlocked())return 0;
    std::unordered_set<std::string> changed;
    for(const auto& source:sources)
        if(!source.empty())
            changed.insert(view_adapter::GameModelResourceCache::sourceForKey(source));
    std::vector<uint16_t> rebuild;
    const size_t invalidated=resources_.invalidateSources(*dev_,sources,
        [&](const std::vector<view_adapter::GameModelResourceCache::AffectedModel>& affected) {
            std::unordered_set<const render::Model*> stale;
            for(const auto& resource:affected)
                if(resource.model)stale.insert(resource.model);
            const auto choiceUsesStale=[&](const ModelChoice& choice) {
                if(stale.contains(choice.model))return true;
                for(const auto& attachment:choice.attach)
                    if(stale.contains(attachment.model))return true;
                return false;
            };
            std::vector<bool> typeAffected(looks_.size(),false);
            for(size_t i=0;i<looks_.size();++i) {
                if(!loadedTypes_[i])continue;
                const auto& look=looks_[i];
                bool hit=false;
                for(const auto& choice:look.models)hit |= choiceUsesStale(choice);
                for(const auto& choice:look.lods)hit |= choiceUsesStale(choice);
                for(const auto& stage:look.stages)hit |= choiceUsesStale(stage.choice);
                for(const auto& shot:look.projectiles)hit |= stale.contains(shot.model);
                // A failed/null load may currently render a built-in shape.
                // Source dependencies are also read from the authored tree,
                // including LODs, stages and attachments not currently loaded.
                view_adapter::discoverModelPaths(rules_->types[i].view,false,
                    [](const std::string&){return false;},
                    [&](const std::string& path,const std::string&){
                        if(changed.contains(
                            view_adapter::GameModelResourceCache::sourceForKey(path)))
                            hit=true;
                    });
                const auto& streaming=rules_->types[i].view["streaming"];
                hit |= changed.contains(
                    view_adapter::GameModelResourceCache::sourceForKey(
                        streaming.getStr("coarseModel")));
                hit |= changed.contains(
                    view_adapter::GameModelResourceCache::sourceForKey(
                        streaming.getStr("detailModel")));
                if(!requestedModels_[i].empty())
                    hit |= changed.contains(
                        view_adapter::GameModelResourceCache::sourceForKey(
                            requestedModels_[i]));
                typeAffected[i]=hit;
                if(hit)rebuild.push_back(uint16_t(i));
            }
            // Destroy selective ECS pose sources BEFORE the model GPU buffers.
            std::vector<uint64_t> sourceIds;
            for(const auto& [id,handle]:anims_) {
                const auto& animation = anims_.at(handle);
                (void)id;
                if(animation.type<typeAffected.size() &&
                   typeAffected[animation.type] &&
                   (animation.genericViewPose || animation.wasGenericViewPose ||
                    animation.genericViewId!=0))
                    sourceIds.push_back(animation.genericViewId);
            }
            if(genericView_ && !sourceIds.empty())
                genericView_->forgetSourcesForReimport(sourceIds);
            for(auto it=anims_.begin();it!=anims_.end();) {
                const auto& state = anims_.at(it->second);
                if(state.type<typeAffected.size() &&
                   typeAffected[state.type]) {
                    rememberReloadPlayback(it->first,state);
                    it=anims_.erase(it);
                } else ++it;
            }
            appearanceHistory_.forgetChoices([&](uint16_t type) {
                return type < typeAffected.size() && typeAffected[type];
            });
            // Ghost previews are transient and may reference any choice.
            ghostAnim_=EntityAnim{};
            for(const auto* model:stale)animationCache_.erase(model);
            for(const auto type:rebuild) {
                looks_[type]=TypeLook{};
                loadedTypes_[type]=false;
            }
        });
    // Rebind only previously resident appearances. Unloaded editor types
    // continue to load on demand from fresh sources.
    for(const auto type:rebuild)loadType(type);
    if(invalidated)bindings_.clear<EntityMaterials>();   // per-object materials rebuild for the new models
    return invalidated;
}

// Rebuild authored appearances for external graph/material-library changes.
// Keep GPU Model resources resident and stage all replacement looks BEFORE
// unlinking any old animation state, so malformed edits preserve last-good.
bool GameView::reloadAppearanceTypes(const std::set<size_t>& types,
                                    bool reloadMaterialLibrary,
                                    size_t* refreshed,
                                    bool stageOnly) {
    if(refreshed)*refreshed=0;
    // Preserve last-good materials, pending shader state and CPU preparation.
    if(modelMutationBlocked())return false;
    gpuAppearancePending_=false;
    if(!dev_ || !rules_)return false;
#ifndef __EMSCRIPTEN__
    resources_.preparation().reset(); // no worker may publish during staging
#endif
    Json previousLibrary=materialLib_;
    if(reloadMaterialLibrary) {
        try {
            std::string text;
            Json next=Json::object();
            if(read_ && read_("materials.json",text)) {
                next=view::materialLibraryFromIndex(Json::parse(text),read_);
                if(!next.isObject())
                    throw std::runtime_error("materials.json must have a materials object");
            }
            materialLib_=std::move(next);
        } catch(const std::exception& e) {
            warnings_.push_back(std::string("material reload: ")+e.what());
            return false;
        }
    }

    // A successful appearance may use proposed future texture indices,
    // but neither new images nor entire newly imported Models may appear
    // in the live resource cache until ALL authored choices have passed.
    render::ModelImageUploadTransaction imageTransaction(
        *dev_,imageRollback_,gpuDeviceLease_);
    render::ModelResourceCache::ModelMap stagedModels;
    struct StagedModelRollback final {
        render::ModelResourceCache& resources;
        gfx::Device& device;
        render::ModelResourceCache::ModelMap& models;
        ~StagedModelRollback() {
            for(auto& [key,model]:models) {
                (void)key;
                resources.retireUnpublished(device,model);
            }
        }
    } scratchRollback{resources_,*dev_,stagedModels};
    std::map<size_t,TypeLook> staged;
    std::set<size_t> preserveAnimation;
    // Local registry is published only into the replacement TypeLooks after
    // ALL selected type choices successfully stage; old snapshots remain live.
    view::AppearanceAssetRegistry preparedSnapshots;
    struct StrictReloadScope final {
        bool& enabled;
        render::ModelImageUploadTransaction*& activeImages;
        render::ModelResourceCache::ModelMap*& activeModels;
        StrictReloadScope(bool& flag,
                          render::ModelImageUploadTransaction*& targetImages,
                          render::ModelResourceCache::ModelMap*& targetModels,
                          render::ModelImageUploadTransaction& images,
                          render::ModelResourceCache::ModelMap& models)
            :enabled(flag),activeImages(targetImages),activeModels(targetModels) {
            if(enabled || activeImages || activeModels)
                throw std::logic_error("nested unit appearance transaction");
            enabled=true;
            activeImages=&images;
            activeModels=&models;
        }
        ~StrictReloadScope() {
            activeModels=nullptr;
            activeImages=nullptr;
            enabled=false;
        }
    };
    try {
        StrictReloadScope strict(strictAppearanceReload_,activeImageTransaction_,
                                 activeStagedModels_,imageTransaction,stagedModels);
        for(const size_t index:types) {
            if(index>=loadedTypes_.size() || !loadedTypes_[index])continue;
            const auto& authored=rules_->types[index];
            TypeLook candidate;
            const std::string path=requestedModels_[index].empty()
                ?authored.view["streaming"].getStr("detailModel")
                :requestedModels_[index];
            if(path.empty())
                buildLook(*dev_,authored,candidate);
            else {
                auto selected=authored;
                selected.view.set("model",Json::string(path));
                buildLook(*dev_,selected,candidate);
            }
            // If a previously working graph fails compilation, leave every
            // old TypeLook and its running players intact. This applies to
            // original choices, LODs and stage-specific appearances.
            const auto invalidGraph=[](const ModelChoice& oldChoice,
                                       const ModelChoice& nextChoice) {
                return bool(oldChoice.graph) && !nextChoice.graph;
            };
            const auto& previous=looks_[index];
            bool invalid=false;
            for(size_t i=0;i<previous.models.size() && i<candidate.models.size();++i)
                invalid|=invalidGraph(previous.models[i],candidate.models[i]);
            for(size_t i=0;i<previous.lods.size() && i<candidate.lods.size();++i)
                invalid|=invalidGraph(previous.lods[i],candidate.lods[i]);
            for(size_t i=0;i<previous.stages.size() && i<candidate.stages.size();++i)
                invalid|=invalidGraph(previous.stages[i].choice,candidate.stages[i].choice);
            if(candidate.models.size()<previous.models.size() ||
               candidate.lods.size()<previous.lods.size() ||
               candidate.stages.size()<previous.stages.size() || invalid)
                throw std::runtime_error(
                    "appearance reload declined: a model/graph was lost");

            // Every unchanged runtime graph/model keeps its existing program
            // pointer and ECS source clock. Shader/material-only changes must
            // not replay attack, locomotion, montage or death animations.
            const auto sameRuntime=[](const ModelChoice& oldChoice,
                                      const ModelChoice& nextChoice) {
                return oldChoice.model==nextChoice.model &&
                    oldChoice.graphSignature==nextChoice.graphSignature &&
                    oldChoice.programmableAnimation==nextChoice.programmableAnimation &&
                    oldChoice.needsPose==nextChoice.needsPose &&
                    oldChoice.baked==nextChoice.baked &&
                    oldChoice.procs.size()==nextChoice.procs.size() &&
                    oldChoice.legs.size()==nextChoice.legs.size() &&
                    oldChoice.attach.size()==nextChoice.attach.size() &&
                    oldChoice.additive.size()==nextChoice.additive.size() &&
                    oldChoice.weaponPoses.size()==nextChoice.weaponPoses.size() &&
                    oldChoice.weaponClipSets==nextChoice.weaponClipSets;
            };
            bool canPreserve=reloadMaterialLibrary &&
                candidate.models.size()==previous.models.size() &&
                candidate.lods.size()==previous.lods.size() &&
                candidate.stages.size()==previous.stages.size();
            if(canPreserve) {
                for(size_t i=0;i<candidate.models.size();++i)
                    canPreserve &= sameRuntime(previous.models[i],candidate.models[i]);
                for(size_t i=0;i<candidate.lods.size();++i)
                    canPreserve &= sameRuntime(previous.lods[i],candidate.lods[i]);
                for(size_t i=0;i<candidate.stages.size();++i)
                    canPreserve &= sameRuntime(previous.stages[i].choice,
                                               candidate.stages[i].choice);
            }
            if(canPreserve) {
                for(size_t i=0;i<candidate.models.size();++i)
                    candidate.models[i].graph=previous.models[i].graph;
                for(size_t i=0;i<candidate.lods.size();++i)
                    candidate.lods[i].graph=previous.lods[i].graph;
                for(size_t i=0;i<candidate.stages.size();++i)
                    candidate.stages[i].choice.graph=previous.stages[i].choice.graph;
                preserveAnimation.insert(index);
            }
            // The host renderer is the only owner of GPU shader/pipeline
            // caches. Prewarm all candidate model/LOD/stage materials before
            // publishing either Model GPU residency or TypeLook snapshots.
            // Pending asynchronous jobs retain last-good visuals and ask the
            // host watcher to retry. Failed backend programs reject the edit.
            if(appearancePipelineValidator_) {
                bool pending=false;
                const auto warm=[&](const ModelChoice& choice) {
                    if(!choice.model)return;
                    const NativeGraphCallbackScope callback(nativeGraphCallbackActive_);
                    const auto status=appearancePipelineValidator_(
                        *choice.model,choice.materials);
                    if(status==render::Renderer3D::PipelineWarmStatus::Failed)
                        throw std::runtime_error(
                            "appearance GPU shader/pipeline compilation failed");
                    pending|=status==
                        render::Renderer3D::PipelineWarmStatus::Pending;
                };
                for(const auto& choice:candidate.models)warm(choice);
                for(const auto& choice:candidate.lods)warm(choice);
                for(const auto& stage:candidate.stages)warm(stage.choice);
                for(const auto& shot:candidate.projectiles)if(shot.model) {
                    const auto status=appearancePipelineValidator_(*shot.model,shot.model->materials);
                    if(status==render::Renderer3D::PipelineWarmStatus::Failed)
                        throw std::runtime_error("projectile GPU pipeline compilation failed");
                    pending|=status==render::Renderer3D::PipelineWarmStatus::Pending;
                }
                if(pending) {
                    gpuAppearancePending_=true;
                    throw std::runtime_error(
                        "appearance GPU shader compilation still pending");
                }
            }
            // The prepared snapshot publishes copies of EXACTLY the
            // material/node/variant data already authored for the unit choice.
            // It performs no second texture upload or graph compilation.
            size_t packetOrdinal=0;
            const auto stageChoice=[&](ModelChoice& choice,const std::string& kind) {
                view::AppearanceAssetRegistry::Asset prepared;
                prepared.model=choice.model;
                prepared.materials=choice.materials;
                prepared.nodeMaterial=choice.nodeMaterial;
                prepared.graph=choice.graph;
                prepared.geometry=choice.geometry;
                prepared.variant=choice.variant;
                prepared.graphDefinition=choice.graphSignature;
                prepared.modelSource=choice.model?choice.model->path:std::string{};
                prepared.sources={prepared.modelSource,"materials.json"};
                ++packetOrdinal;
                prepared.sourceId=choice.graph ?
                    ((uint64_t(index+1)<<32) | uint64_t(packetOrdinal)) : 0;
                const std::string key=std::to_string(index)+"/"+kind+"/"+
                                      std::to_string(packetOrdinal);
                std::string error;
                if(!preparedSnapshots.publishPrepared(key,prepared,&error))
                    throw std::runtime_error("appearance snapshot "+key+": "+error);
                choice.appearanceSnapshot=preparedSnapshots.find(key);
            };
            for(auto& choice:candidate.models)stageChoice(choice,"model");
            for(auto& choice:candidate.lods)stageChoice(choice,"lod");
            for(auto& stage:candidate.stages)stageChoice(stage.choice,"stage");
            staged.emplace(index,std::move(candidate));
        }
    } catch(const std::exception& e) {
        materialLib_=std::move(previousLibrary);
        warnings_.push_back(std::string("appearance reload: ")+e.what());
        return false;
    }
    if(staged.empty()||stageOnly)return true;   // stageOnly: staged models and images are retired unpublished
    bindings_.clear<EntityMaterials>();   // per-object materials rebuild against the published looks
    try {
        // Check all cache keys and prepare shared GPU cache map nodes
        // BEFORE the first live Model image vector is modified. This
        // preflights allocations and duplicate scratch texture aliases.
        std::vector<render::Model*> scratch;
        scratch.reserve(stagedModels.size());
        for(const auto& [key,model]:stagedModels) {
            if(resources_.models().contains(key))
                throw std::logic_error("staged Model key became resident: "+key);
            if(model)scratch.push_back(model.get());
        }
        const auto refs=imageTransaction.pendingImageReferences();
        std::vector<render::ModelTextureCache::PendingImage> proposed;
        proposed.reserve(refs.size());
        for(const auto& ref:refs)
            proposed.push_back({ref.model,ref.appendIndex,ref.staged});
        auto shared=resources_.textures()->prepareGpuPromotion(
            scratch,proposed);
        // Reserve capacity for ALL affected Model vectors before publishing
        // the first Image. Failure preserves Model image counts and TypeLooks;
        // the transaction destructor queues staged GPU handles for retirement.
        imageTransaction.commit();
        // Model ownership moves by preallocated std::map node handles;
        // original Model* pointers inside staged TypeLooks remain stable.
        resources_.publishStagedModels(*dev_,stagedModels);
        // Shared-cache hits have already been borrowed during import.
        // Promote only missing keys from accepted scratch Models without
        // uploading them again. Duplicate dedicated GPU handles are not
        // destroyed here: they retire on the image GPU-fence queue.
        auto duplicates=shared.commit();
        imageRollback_.retire(*dev_,std::move(duplicates));
    }catch(const std::exception& e) {
        materialLib_=std::move(previousLibrary);
        warnings_.push_back(std::string("appearance image commit: ")+e.what());
        return false;
    }
    std::set<size_t> affected;
    for(const auto& [index,look]:staged)
        if(!preserveAnimation.contains(index))
            affected.insert(index);
    std::vector<uint64_t> graphSources;
    for(const auto& [entity,handle]:anims_) {
        const auto& state = anims_.at(handle);
        (void)entity;
        if(affected.contains(state.type) && state.genericViewId!=0)
            graphSources.push_back(state.genericViewId);
    }
    if(genericView_ && !graphSources.empty())
        genericView_->forgetSourcesForReimport(graphSources);
    for(auto it=anims_.begin();it!=anims_.end();) {
        const auto& state = anims_.at(it->second);
        if(affected.contains(state.type)) {
            rememberReloadPlayback(it->first,state);
            it=anims_.erase(it);
        } else ++it;
    }
    appearanceHistory_.forgetChoices([&](uint16_t type) { return affected.contains(type); });
    if(affected.contains(ghostAnim_.type))ghostAnim_=EntityAnim{};
    for(auto& [index,look]:staged)
        looks_[index]=std::move(look);
    if(refreshed)*refreshed=staged.size();
    return true;
}

// Compatibility adapter only. It never owns the graph request or textures.
// No implicit load, type replacement, material asset write or animation reset.
std::optional<GameView::GraphMaterialTargetInfo> GameView::graphMaterialTarget(
        size_t type,size_t choice,size_t material) const {
    if(!dev_||!gpuDeviceLease_.validFor(*dev_)||!dev_->gpuHealthy()||
       !resources_.boundToResourceDevice(*dev_)||resources_.activeModelReaders()!=0||
       nativeGraphCallbackActive_||strictAppearanceReload_||activeImageTransaction_||
       type>std::numeric_limits<uint16_t>::max()||type>=looks_.size()||
       !typeCurrent(uint16_t(type))||choice>=looks_[type].models.size())return {};
    const auto& live=looks_[type].models[choice];
    if(!live.model||!live.modelGeneration)return {};
    bool owned=false;
    for(const auto& [key,model]:resources_.models()){
        (void)key;if(model.get()==live.model){owned=true;break;}
    }
    if(!owned)return {};
    const auto& snapshot=live.appearanceSnapshot;
    if(snapshot&&snapshot->model!=live.model)return {};
    const auto& materials=snapshot?snapshot->materials:live.materials;
    const uint64_t publication=snapshot?snapshot->modelPublicationGeneration:live.modelGeneration;
    const uint64_t version=snapshot?snapshot->version:1;
    const view::LiveAppearanceMaterialTarget identity{publication,version,material};
    if(!identity.matches(publication,version,materials.size()))return {};
    const auto stats=render::texture_graph::graphImageStats(*live.model,imageRollback_);
    return GraphMaterialTargetInfo{identity,live.model->path,materials[material].name,live.variant,
        stats.live,stats.tombstones,stats.pendingRetirement};
}

render::texture_graph::NativeGraphImageRead GameView::readGraphMaterialImage(
        size_t type,size_t choice,const view::LiveAppearanceMaterialTarget& target,
        std::string_view output)const{
    using namespace render::texture_graph;
    const auto slot=materialSlot(output);
    if(!slot||activeStagedModels_||cameraPreparedCapture_)return {};
    const auto current=graphMaterialTarget(type,choice,target.material);
    if(!current||target.publication!=current->identity.publication||
       target.version!=current->identity.version)return {};
    const auto& live=looks_[type].models[choice];
    const auto& materials=live.appearanceSnapshot?live.appearanceSnapshot->materials:live.materials;
    const auto reference=referenceGraphMaterialImage(materials[target.material],slot);
    return NativeGraphImageRead::acquire(resources_,live.model,reference,*dev_,gpuDeviceLease_);
}

bool GameView::applyGraphMaterial(size_t type,size_t choice,const view::LiveAppearanceMaterialTarget& target,
        const GraphMaterialApply& apply,std::string* error){
    if(error)error->clear();
    try{
        const auto current=graphMaterialTarget(type,choice,target.material);
        if(!apply||!current||!target.matches(current->identity.publication,current->identity.version,
                looks_[type].models[choice].materials.size()))
            throw std::runtime_error("live appearance target missing, stale or busy");
        auto& live=looks_[type].models[choice];
        // Initial choices may predate snapshot publication. Prepare the
        // exact already-authored state locally; publish only on success.
        auto snapshot=live.appearanceSnapshot;
        if(!snapshot){
            auto prepared=std::make_shared<view::AppearanceAssetRegistry::Asset>();
            prepared->model=live.model;prepared->materials=live.materials;
            prepared->nodeMaterial=live.nodeMaterial;prepared->geometry=live.geometry;
            prepared->variant=live.variant;prepared->graph=live.graph;
            prepared->graphDefinition=live.graphSignature;
            prepared->modelSource=live.model->path;
            prepared->modelPublicationGeneration=current->identity.publication;
            prepared->version=current->identity.version;
            // Existing animation players and their own generation stay
            // untouched; this snapshot only supplies appearance metadata.
            prepared->sourceId=live.graph?live.modelGeneration:0;
            prepared->generation=live.graph?live.modelGeneration:0;
            snapshot=std::move(prepared);
        }
        const NativeGraphCallbackScope callback(nativeGraphCallbackActive_);
        if(!apply(snapshot,live.materials,*live.model,*dev_,gpuDeviceLease_,imageRollback_,error))
            return false;
        live.appearanceSnapshot=std::move(snapshot);
        return true;
    }catch(const std::exception& e){
        if(error)*error=e.what();return false;
    }
}

#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
std::optional<GameView::ScalarPbrState> GameView::scalarPbrState(
        size_t type,size_t choice,size_t material) const {
    if(activeStagedModels_||cameraPreparedCapture_)return {};
    const auto target=graphMaterialTarget(type,choice,material);
    if(!target)return {};
    const auto& live=looks_[type].models[choice];
    const auto& materials=live.appearanceSnapshot?live.appearanceSnapshot->materials:live.materials;
    const auto& m=materials[material];
    // Shader graph / non-PBR effects can override the scalar parameters.
    // Do not claim an editable plain PBR target in those cases.
    if(m.shading!=render::ShadingModel::Pbr||m.shaderGraph||m.macroSurfaceRay)return {};
    return ScalarPbrState{target->identity,{m.baseColor.x,m.baseColor.y,m.baseColor.z},m.roughness,m.metallic};
}

std::optional<render::Material> GameView::livePatchMaterialCopy(size_t type,size_t choice,
        const view::LiveAppearanceMaterialTarget& target) const {
    const auto state=scalarPbrState(type,choice,target.material);
    if(!state||state->identity.publication!=target.publication||
       state->identity.version!=target.version)return {};
    const auto& live=looks_[type].models[choice];
    const auto& materials=live.appearanceSnapshot?live.appearanceSnapshot->materials:live.materials;
    return materials[target.material];
}

bool GameView::publishLivePatchCpuTextures(size_t type,size_t choice,
        const view::LiveAppearanceMaterialTarget& target,const render::texture_graph::Program& program,
        const std::vector<render::Image>& images,std::string_view generation) {
    if(!livePatchMaterialCopy(type,choice,target))return false;
    return applyGraphMaterial(type,choice,target,[&](auto& live,auto& mirror,auto& model,
            auto& device,const auto& lease,auto& rollback,std::string* why) {
        return view::AppearanceAssetRegistry::publishCpuTextureGraphSnapshot(live,target,
            model,device,lease,rollback,program,images,generation,&mirror,why);
    });
}

std::optional<render::Material> GameView::livePatchShaderMaterialCopy(size_t type,size_t choice,
        const view::LiveAppearanceMaterialTarget& target) const {
    if(activeStagedModels_||cameraPreparedCapture_)return {};
    const auto current=graphMaterialTarget(type,choice,target.material);
    if(!current||current->identity.publication!=target.publication||
       current->identity.version!=target.version)return {};
    const auto& live=looks_[type].models[choice];
    const auto& materials=live.appearanceSnapshot?live.appearanceSnapshot->materials:live.materials;
    const auto& m=materials[target.material];
    if(m.shading!=render::ShadingModel::Pbr||m.alpha!=render::AlphaMode::Opaque||
       m.transparent||m.coverageFringe||m.macroSurfaceRay)return {};
    return m;
}

render::Renderer3D::PipelineWarmStatus GameView::warmLivePatchShaderMaterial(size_t type,size_t choice,
        const view::LiveAppearanceMaterialTarget& target,const render::Material& candidate) {
    using Status=render::Renderer3D::PipelineWarmStatus;
    try {
        if(!appearancePipelineValidator_||!livePatchShaderMaterialCopy(type,choice,target))
            return Status::Failed;
        const auto& live=looks_[type].models[choice];
        auto materials=live.appearanceSnapshot?live.appearanceSnapshot->materials:live.materials;
        materials[target.material]=candidate;
        const NativeGraphCallbackScope callback(nativeGraphCallbackActive_);
        return appearancePipelineValidator_(*live.model,materials);
    }catch(...){return Status::Failed;}
}

bool GameView::restoreLivePatchMaterial(size_t type,size_t choice,
        const view::LiveAppearanceMaterialTarget& target,const render::Material& original) {
    if((!livePatchMaterialCopy(type,choice,target)&&!livePatchShaderMaterialCopy(type,choice,target))||
       !target.nextVersion())return false;
    return applyGraphMaterial(type,choice,target,[&](auto& live,auto& mirror,auto& model,
            auto& device,const auto& lease,auto&,std::string*) {
        if(!live||live->model!=&model||!lease.validFor(device)||!device.gpuHealthy()||
           !target.matches(live->modelPublicationGeneration,live->version,live->materials.size())||
           &mirror==&model.materials)return false;
        // A retained Material owns its existing procedural generation pins.
        // Validate non-negative slots against this exact resident Model.
        for(int index:{original.baseTex,original.mrTex,original.normalTex,original.occlusionTex,
                      original.emissiveTex,original.teamTex})
            if(index>=0&&(size_t(index)>=model.images.size()||
                         model.images[size_t(index)].proceduralGraphRetired))return false;
        for(int index:original.graphTextures)
            if(index>=0&&(size_t(index)>=model.images.size()||
                         model.images[size_t(index)].proceduralGraphRetired))return false;
        auto next=std::make_shared<view::AppearanceAssetRegistry::Asset>(*live);
        next->version=target.nextVersion();
        next->materials[target.material]=original;
        auto nextMirror=next->materials;
        model.markMaterialChanged();
        mirror.swap(nextMirror);
        live=std::move(next);
        return true;
    });
}

bool GameView::publishScalarPbr(size_t type,size_t choice,const view::LiveAppearanceMaterialTarget& target,
        const std::array<float,3>& color,float roughness,float metallic) {
    const auto unit=[](float v){return std::isfinite(v)&&v>=0&&v<=1;};
    if(!std::all_of(color.begin(),color.end(),unit)||!unit(roughness)||!unit(metallic))return false;
    const auto current=scalarPbrState(type,choice,target.material);
    if(!current||current->identity.publication!=target.publication||
       current->identity.version!=target.version||!target.nextVersion())return false;
    return applyGraphMaterial(type,choice,target,[&](auto& live,auto& mirror,auto& model,
            auto& device,const auto& lease,auto&,std::string*) {
        if(!live||live->model!=&model||!lease.validFor(device)||!device.gpuHealthy()||
           !target.matches(live->modelPublicationGeneration,live->version,live->materials.size())||
           &mirror==&model.materials)return false;
        // Allocate everything before publishing. Retain all texture/pin
        // indices, alpha, shader configuration, graph epoch and Model.
        auto next=std::make_shared<view::AppearanceAssetRegistry::Asset>(*live);
        next->version=target.nextVersion();
        auto& m=next->materials[target.material];
        m.baseColor.x=color[0];m.baseColor.y=color[1];m.baseColor.z=color[2];
        m.roughness=roughness;m.metallic=metallic;
        auto nextMirror=next->materials;
        model.markMaterialChanged();
        mirror.swap(nextMirror);
        live=std::move(next);
        return true;
    });
}
#endif

bool GameView::applyCompletedGraphMaterial(size_t type,size_t choice,const view::LiveAppearanceMaterialTarget& target,
        render::texture_graph::TextureGraphGpuOwner& owner,const std::string& scope,const std::string& request,std::string* error){
    return applyGraphMaterial(type,choice,target,[&](auto& live,auto& mirror,auto& model,auto& device,
            const auto& lease,auto& rollback,std::string* why){
        return owner.publishCompletedGpuSnapshot(scope,request,live,target,model,device,lease,rollback,&mirror,why);
    },error);
}

render::texture_graph::GraphImageReclaimResult GameView::collectGraphMaterialImages(size_t type,size_t choice,size_t material,
        const view::LiveAppearanceMaterialTarget& target,const render::texture_graph::GraphImageRoots& external,
        const GraphImageRootProvider& inspectHost){
    const auto current=graphMaterialTarget(type,choice,material);
    if(!current||target.material!=material||target.publication!=current->identity.publication||target.version!=current->identity.version||
       !external.complete||external.activeReaders!=0||cameraPreparedCapture_||activeStagedModels_)
        throw std::runtime_error("graph reclamation target or external root proof unavailable");
    auto& model=*looks_[type].models[choice].model;
    std::vector<std::span<const render::Material>> roots(external.extra.begin(),external.extra.end());
    const NativeGraphCallbackScope callback(nativeGraphCallbackActive_);
    if(inspectHost&&!inspectHost(model,roots))
        throw std::runtime_error("graph reclamation has unresolved host material roots");
    appendGraphImageRoots(model,roots);
    return render::texture_graph::reclaimGraphImages(model,*dev_,gpuDeviceLease_,imageRollback_,
        {true,resources_.activeModelReaders(),roots,external.trackedOnly,external.recycleSlots});
}

void GameView::appendGraphImageRoots(const render::Model& model,std::vector<std::span<const render::Material>>& roots)const{
    auto scan=[&](const ModelChoice& item){
        if(item.model==&model)roots.emplace_back(item.materials);
        if(item.appearanceSnapshot&&item.appearanceSnapshot->model==&model)roots.emplace_back(item.appearanceSnapshot->materials);
        // An attachment may use the same resident Model as another type's
        // main choice. Its independent material indices remain roots even
        // when the main choice no longer references those image slots.
        for(const auto& attachment:item.attach)
            if(attachment.model==&model)roots.emplace_back(attachment.materials);
    };
    for(const auto& look:looks_){
        for(const auto& item:look.models)scan(item);
        for(const auto& item:look.lods)scan(item);
        for(const auto& stage:look.stages)scan(stage.choice);
    }
}

bool GameView::collectAutomaticGraphImages(){
    if(!graphImageRootProvider_||!dev_||!gpuDeviceLease_.validFor(*dev_)||!dev_->gpuHealthy()||
       !resources_.boundToResourceDevice(*dev_)||resources_.activeModelReaders()||
       nativeGraphCallbackActive_||strictAppearanceReload_||activeImageTransaction_||activeStagedModels_||cameraPreparedCapture_)return false;
    // At most one resident model per owner frame. No borrowed Model pointer
    // is retained across frames, and no GPU wait is explicitly added here.
    if(imageRollback_.unrecoverableBatches()||imageRollback_.pendingImages()>=render::texture_graph::maxLiveProceduralImages)return false;
    try{
        const auto& models=resources_.models();if(models.empty()){graphImageSweepCursor_.clear();return false;}
        auto it=models.upper_bound(graphImageSweepCursor_);if(it==models.end())it=models.begin();
        graphImageSweepCursor_=it->first;
        if(!it->second)return false;
        auto& model=*it->second;++graphImageSweepStats_.inspected;
        bool possible=false;
        for(const auto& image:model.images)if(image.proceduralGraphImage&&!image.proceduralGraphRetired&&
            render::graphImageUnpinned(image.proceduralGraphPin)){possible=true;break;}
        if(!possible)return false;
        std::vector<std::span<const render::Material>> roots;
        const NativeGraphCallbackScope callback(nativeGraphCallbackActive_);
        if(!graphImageRootProvider_(model,roots)){++graphImageSweepStats_.deferred;return false;}
        appendGraphImageRoots(model,roots);
        const auto result=render::texture_graph::reclaimGraphImages(model,*dev_,gpuDeviceLease_,imageRollback_,
            {true,resources_.activeModelReaders(),roots,true,graphImageRecycleSlots_});
        graphImageSweepStats_.detached+=result.detached;return result.detached!=0;
    }catch(const std::exception&){
        // Optional collection cannot fail a frame on backpressure or refusal.
        ++graphImageSweepStats_.deferred;return false;
    }
}

void GameView::requestDetail(uint16_t type, bool detailed) {
    if(!rules_ || type>=requestedModels_.size() || modelMutationBlocked())return;
    const auto& t=rules_->types[type];const auto coarse=t.view["streaming"].getStr("coarseModel");
    if(coarse.empty() || t.speed != Real{})return;
#ifndef __EMSCRIPTEN__
    if(resources_.preparation().active())return; // never replace an in-flight publication
#endif
    requestedModels_[type]=detailed ? std::string{} : coarse;
}
void GameView::loadType(uint16_t type) {
    if (!rules_ || type >= loadedTypes_.size() || typeCurrent(type) || modelMutationBlocked()) return;
    const bool replacing=loadedTypes_[type];
    TypeLook ready;
    const auto path=requestedModels_[type].empty()?rules_->types[type].view["streaming"].getStr("detailModel"):requestedModels_[type];
    if(path.empty())buildLook(*dev_,rules_->types[type],ready);
    else {auto selected=rules_->types[type];selected.view.set("model",Json::string(path));buildLook(*dev_,selected,ready);}
    if(std::getenv("NEMI_STREAM_TRACE") && rules_->types[type].view["streaming"].has("detailModel"))
        std::fprintf(stderr,"[lod-residency] type=%u level=%s\n",unsigned(type),requestedModels_[type].empty()?"detail":"coarse");
    if(!(replacing && ready.shape && !looks_[type].shape))looks_[type]=std::move(ready);
    loadedModels_[type]=requestedModels_[type];
    if(replacing) {
        // The old Models stay CPU-readable until trimTypes() below; detach
        // their MotionWeave sources now (with portable playback) so the
        // bridge never snapshots a player of a released Model.
        std::vector<uint64_t> sourceIds;
        for(const auto& [id,handle]:anims_) {
            const auto& animation = anims_.at(handle);
            (void)id;
            if(animation.type==type && animation.genericViewId!=0)
                sourceIds.push_back(animation.genericViewId);
        }
        if(genericView_ && !sourceIds.empty())
            genericView_->forgetSourcesForReimport(sourceIds);
    }
    if(replacing)for(auto it=anims_.begin();it!=anims_.end();) {
        const auto& state = anims_.at(it->second);
        if(state.type==type) {
            rememberReloadPlayback(it->first,state);
            it=anims_.erase(it);
        } else ++it;
    }
    if (twoD_) twoD_->loadType(type);
    loadedTypes_[type] = true;
#ifndef __EMSCRIPTEN__
    if (resources_.preparation().type() == int(type)) {
        for (const auto& path : resources_.preparation().paths()) {
            auto it = resources_.models().find(path.second);
            if (it != resources_.models().end() && it->second) std::vector<float>().swap(it->second->baked.pending);
        }
        resources_.preparation().reset();
    }
#endif
    if(replacing)trimTypes(std::vector<bool>(looks_.size(),true),true);
}

std::string GameView::typeResource(uint16_t type) const {
    if (!rules_ || type >= rules_->types.size()) return {};
    const auto& t = rules_->types[type];
    return t.view.getStr("model", t.view["sprite"].getStr("sheet", t.name));
}

Model* GameView::loadModelCached(gfx::Device& dev, const UnitType& t, const std::string& path) {
    GeometryPolicy policy;
    try { policy = parseGeometryPolicy(t.view["geometry"]); }
    catch (const std::exception& e) { warn(t, e.what()); }
    const bool deformable=t.view["deformation"].isObject();
    auto prepareDeformation=[&](Model& model){
        if(!deformable)return;
        model.batching.allowGeometryPool=false;
        model.batching.mergeRigid=false;
        model.batching.autoLod=false;
        model.batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
        for(auto& node:model.nodes)node.runtimeMutable=true;
    };
    const std::string key = path + (deformable?"#deform":"") + ((policy.clusters || policy.shadowClusters || policy.occluder) ? "#geometry" : "");
    if(activeStagedModels_) {
        // Return a speculative Model for repeated choices/attachments in
        // this transaction without creating a resident cache entry.
        const auto pending=activeStagedModels_->find(key);
        if(pending!=activeStagedModels_->end())
            return pending->second.get();
    }
    auto it = resources_.models().find(key);
    if (it == resources_.models().end()) {
        if(activeStagedModels_) {
            std::unique_ptr<Model> m;
            try {
                std::vector<std::string> warnings;
                // CPU decode can read the shared decoded cache; speculative
                // GPU upload may BORROW resident texture leases, but never
                // insert a new key into ModelTextureCache::gpu_.
                m=loadModel(path,modelReader(read_),&warnings,resources_.textures());
                if(!m)throw std::runtime_error("appearance Model import failed: "+path);
                for(const auto& message:warnings)warn(t,message);
                prepareDeformation(*m);
                if(!deformable&&(policy.clusters||policy.shadowClusters||policy.occluder))
                    prepareGeometry(*m);
                if(!uploadModel(dev,*m,false,false,deformable||resources_.retainPickingGeometry()))
                    throw std::runtime_error("appearance Model GPU upload failed: "+path);
                auto [staged,inserted]=activeStagedModels_->try_emplace(
                    key,std::move(m));
                (void)inserted;
                return staged->second.get();
            }catch(...) {
                // Failed/partially uploaded scratch Models still own GPU
                // geometry, imported images and morph targets. They must be
                // retired behind a token, never freed by unique_ptr reset.
                if(m)resources_.retireUnpublished(dev,m);
                throw;
            }
        }
        std::unique_ptr<Model> m;
        try {
            std::vector<std::string> w;
            m = loadModel(path, modelReader(read_), &w, resources_.textures());
            for (auto& s : w) warn(t, s);
            if (!m)throw std::runtime_error("Model load failed: "+path);
            prepareDeformation(*m);
            if (!deformable&&(policy.clusters || policy.shadowClusters || policy.occluder)) prepareGeometry(*m);
            if (!uploadModel(dev,*m,false,true,deformable||resources_.retainPickingGeometry()))
                throw std::runtime_error("Model GPU upload failed: "+path);
        } catch (const std::exception& e) {
            warn(t, e.what());
            // Upload may have allocated geometry or earlier images before a
            // later texture/morph allocation failed. Never call m.reset()
            // while those handles may still be in flight on the GPU.
            if(m)resources_.retireUnpublished(dev,m);
        }
        // Preserve the existing failed-load tombstone (null Model) so this
        // authored type can choose a safe fallback instead of a broken draw.
        return resources_.insertIfAbsent(key,std::move(m));
    }
    return it->second.get();
}

void GameView::configureExtras(gfx::Device& dev, const UnitType& t, const Json& v, ModelChoice& c) {
    fasten(v, *rules_, c, [&](const std::string& message) { warn(t, message); }, [&](const std::string& file) { return loadModelCached(dev, t, file); });
}

void GameView::finishChoice(const UnitType& t, ModelChoice& c) {
    for (auto& p : c.procs) {
        p.resolve(c.model);
        if (!p.nodeName.empty() && p.node < 0) warn(t, "procedural: node '" + p.nodeName + "' not found in " + c.model->path);
    }
    bool skinned = false;
    for (const auto& n : c.model->nodes) skinned |= n.skin >= 0 && n.mesh >= 0;
    bool anyClip = false, nodeProcs = false, overlays = false;
    for (const ClipSpec& s : c.clips) anyClip |= s.clips > 0;
    for (auto& p : c.procs) nodeProcs |= p.node >= 0;
    for (int k = 0; k < kAnimCount; ++k) overlays |= c.hasClip(k) && c.clips[k].layer > 0 && c.clips[k].mask >= 0;
    // Baked skinning draws crowds instanced; per-object bone edits (masked overlays, node
    // modifiers, additive clips, IK) need the CPU palette path.
    const std::string mode = t.view.getStr("skinning", "auto");
    if (mode != "auto" && mode != "baked" && mode != "palette") warn(t, "skinning must be auto, baked or palette");
    const bool palette = c.programmableAnimation || bool(c.graph) || mode == "palette" || (mode == "auto" && (overlays || nodeProcs || !c.additive.empty() || !c.legs.empty()));
    c.baked = skinned && !palette && dev_ && bakeAnimations(*dev_, *c.model);
    if (c.baked) for (auto& cs : c.clips) { if (cs.layer > 0) { cs.layer = 0; cs.mask = -1; } } // one-shots on the base layer
    c.needsPose = c.programmableAnimation || bool(c.graph) || (!c.baked && (anyClip || nodeProcs)) || !c.attach.empty() || c.muzzle >= 0 || !c.legs.empty();
    for (auto& f : c.fx) c.needsPose |= f.node >= 0;
    // Derived once when the model choice is built/reloaded. Dynamic state,
    // FX overrides, movement and the live Animator are checked per frame.
    c.staticPlacementEligible = !c.graph && !c.needsPose && !c.baked &&
        c.procs.empty() && c.attach.empty() && c.fx.empty();
    c.staticAnimateEligible = c.staticPlacementEligible &&
        c.model && c.model->clips.empty();
}

std::vector<std::string> GameView::modelFiles() const {
    return resources_.modelFiles();
}

bool GameView::loadChoice(gfx::Device& dev, const UnitType& t, const Json& view, const std::string& path, ModelChoice& out) {
    const bool known = resources_.models().count(path) > 0;
    out.model = loadModelCached(dev, t, path);
    if (!out.model) {
        if (!known) warn(t, path + ": using the built-in shape");
        return false;
    }
    out.materials = out.model->materials;
    configureChoice(dev, t, view, out, false);
    out.modelGeneration=view::ModelPublicationEpoch::next();
    return true;
}

int GameView::loadTexture(gfx::Device& dev, const UnitType& t, Model& m, const std::string& path,
                          bool macroNormalSource) {
    // Runtime publications are not authored file assets. Never mint a raw
    // imported binding to a procedural generation by its internal name.
    if(path.rfind("#texture-graph/",0)==0||path.rfind("#macro-normal-relief/",0)==0){
        if(activeImageTransaction_)throw std::runtime_error("runtime procedural image is not an authored texture path");
        warn(t,"runtime procedural image is not an authored texture path");
        return -1;
    }
    for(size_t i=0;i<m.images.size();++i)
        if(!m.images[i].proceduralGraphImage&&!m.images[i].proceduralGraphRetired&&
           !m.images[i].macroNormalRelief&&m.images[i].name==path)return int(i);
    Image img;
    img.name=path;
    if(activeImageTransaction_) {
        // Reuse the shared decoded CPU image cache, but do not publish
        // a GPU cache entry until the entire authored transaction succeeds.
        // Its image keeps textureKey/textureCache for the shared promotion plan.
        if(!read_ || !resources_.textures()->read(path,read_,img))
            throw std::runtime_error("appearance texture not found/unsupported: "+path);
        return activeImageTransaction_->stage(m,std::move(img));
    }
    if(macroNormalSource&&read_&&resources_.textures()->read(path,read_,img)){
        // Use the existing bounded CPU decode cache for this authored
        // normal only. The standalone GPU allocation remains Model-owned.
        img.textureCache.reset();img.textureKey.clear();
        const size_t before=m.images.size();
        const int index=addImage(dev,m,std::move(img));
        if(index>=0&&size_t(index)>=before)m.images[size_t(index)].sharedRgba.reset();
        return index;
    }
    std::string bytes;
    if(!read_ || !read_(path,bytes)) {
        warn(t,"texture '"+path+"' not found");
        return -1;
    }
    if(!decodeMaterialImage(bytes,img)) {
        warn(t,"texture '"+path+"': unsupported format (PNG, JPEG, TGA, linear EXR/RGBE)");
        return -1;
    }
    return addImage(dev,m,std::move(img));
}

void GameView::configureChoice(gfx::Device& dev, const UnitType& t, const Json& v, ModelChoice& c, bool isShape) {
    Model& m = *c.model;
    c.programmableAnimation=v.getBool("programmableAnimation")||v.has("animationGraph");
    if(v.has("animationGraph")) {
        try {
            Json definition=v["animationGraph"];
            // Resolve external JSON exactly once so a graph's hot-reload
            // signature describes the compiled bytes, not just its path.
            if(definition.isString()) {
                std::string source;
                if(!read_ || !read_(definition.str(),source))
                    throw std::runtime_error("animationGraph file not found: "+
                                             definition.str());
                definition=render::parseAnimationAsset(source);
            }
            c.graph=view::AppearanceAuthoringService::compileGraph(
                m,definition,{},animationOperations_,animationTraits_);
            c.graphSignature=definition.dump(0);
        }catch(const std::exception& e) {
            if(strictAppearanceReload_)throw;
            warn(t,e.what());
        }
    }
    try { c.geometry = parseGeometryPolicy(t.view["geometry"]); }
    catch (const std::exception& e) { warn(t, e.what()); }
    // ---- placement: centre on the ground, rotate the model's forward axis to +X, fit, offset
    const std::string fwd = v.getStr("forward", isShape ? "+x" : "+z");
    if (fwd != "+x" && fwd != "-x" && fwd != "+z" && fwd != "-z") warn(t, "forward must be +x, -x, +z or -z");
    c.fix = modelPlacement(t,v,m,isShape);

    // ---- team colour: "team": "all" | "none" | [material names]; default: names containing "team"
    const Json& team = v["team"];
    for (auto& mt : c.materials) {
        bool on = mt.team != TeamMode::None;
        if (team.isString()) on = team.str() == "all";
        else if (team.isArray()) { on = false; for (const auto& n : team.items()) on |= n.str() == mt.name; }
        else if (!isShape && saysTeam(mt.name)) on = true;
        if (on && mt.team == TeamMode::None) mt.team = TeamMode::Tint;
        if (!on) mt.team = TeamMode::None;
    }
    for (const auto& n : team.items())
        if (m.findMaterial(n.str()) < 0) warn(t, "team: material '" + n.str() + "' not found in " + m.path);

    // Shared game-independent CPU policy preserves authored "*" then
    // named material layering, descendant node assignments and variants.
    // GPU texture loading and warnings remain owned by this unit host.
    const auto appearance=view::AppearanceChoiceAuthoring::resolve(
        m,v,[this,&t](const std::string& message) {warn(t,message);});
    if(strictAppearanceReload_) {
        // CPU preflight rejects invalid authored graphs and references before
        // texture loader callbacks add more GPU-backed Model images.
        const auto verify=[&](const Json& ref) {
            const auto resolved=view::AppearanceAuthoringService::resolveMaterial(
                materialLib_,ref,[](const std::string& message) {
                    throw std::runtime_error(message);
                });
            if(resolved.has("shaderGraph"))
                (void)render::graph::compile(resolved["shaderGraph"],"material");
        };
        for(const auto& layers:appearance.materialLayers)
            for(const auto& layer:layers)verify(layer);
        for(const auto& extra:appearance.extraMaterials)
            verify(extra.reference);
    }
    auto apply=[&](Material& material,const Json& ref) {
        applyMaterial(dev,t,m,material,ref);
    };
    for(size_t i=0;i<appearance.materialLayers.size();++i)
        for(const auto& layer:appearance.materialLayers[i])
            apply(c.materials[i],layer);
    for(const auto& extra:appearance.extraMaterials) {
        Material material;
        material.name=extra.name;
        // Name/reference defaults and GPU texture side effects match the
        // pre-existing unit choice path; only the rule resolution moved.
        const Json resolved=resolveMaterial(t,extra.reference);
        apply(material,resolved);
        c.materials.push_back(std::move(material));
    }
    c.nodeMaterial=appearance.nodeMaterial;
    c.variant=appearance.variant;

    configureClips(t, v["animations"], c, [&](const std::string& message) { warn(t, message); });
}

} // namespace nemi::game
