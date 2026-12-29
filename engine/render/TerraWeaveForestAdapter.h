// TerraWeave Arbor/Flora -> existing Renderer3D submission path.
// Pure placement transforms are CPU-only. Model GPU upload/release MUST run on
// the owning gfx::Device thread; the caller owns renderer frame/scene lifetime.
// This adapter intentionally creates ONE near model + ONE impostor per species,
// not unique models per tree.
#pragma once
#include <functional>

#include "engine/render/TerraWeaveGrownTreeModel.h"
#include "engine/render/TerraWeaveModelAdapter.h"
#include "engine/render/TerraWeaveRootModel.h"
#include "engine/render/TerraWeaveImpostorAtlas.h"
#include "engine/render/TerraWeaveVertexWind.h"
#include "engine/render/TerraWeaveArborWind.h"
#include "engine/render/TerraWeaveForestDraw.h"
#include "engine/render/SunShadowWindPose.h"
#include "engine/render/SunShadowImpostorSource.h"
#include "engine/world/TerraWeaveWindField.h"
#include "engine/render/Renderer3D.h"
#include "engine/world/TerraWeaveFlora.h"
#include "engine/world/TerraWeavePhenology.h"
#include "engine/world/TerraWeaveWind.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

enum class ArborTreeGeometry : uint8_t { Auto, PerBranch, Merged };

class ArborForestAdapter {
public:
    // Build a shared procedural geometry prototype off the render thread.
    // Mesh seeds are per species: an individual FoliageInstance varies only
    // in position/yaw/scale, so the GPU can instance identical geometry.
    // Opt-in GPU hierarchical wind (engine/render/WindRig*.h): every near
    // tree sways trunk -> branches -> twigs -> leaves in ONE draw, with masks
    // shared by all species and a WindProfile per species. Replaces the CPU
    // per-branch pose arena and whole-tree lean for near trees; impostors keep
    // the cheap crown wind. Call before the first addPrototype.
    void enableHierarchicalWind(render::wind::WindMaskLibrary masks = {},
                                render::wind::WindProfile defaultProfile = {}) {
        if(!models_.empty())
            throw std::logic_error("TerraWeave hierarchical wind: enable before addPrototype");
        hierarchicalWind_=true;
        windMasks_=std::move(masks);
        windAtlas_=render::wind::WindMaskAtlas::fromLibrary(windMasks_);
        defaultWindProfile_=std::move(defaultProfile);
    }
    bool hierarchicalWind() const {return hierarchicalWind_;}
    void setSpeciesWindProfile(uint32_t speciesId,render::wind::WindProfile profile) {
        if(models_.contains(speciesId))
            throw std::logic_error("TerraWeave species wind profile must precede addPrototype");
        windProfiles_[speciesId]=std::move(profile);
    }
    // Displacement (m) at mask 1 / flex 1 per m/s of wind, before the
    // ForestWindState lean and flex scaling.
    void setHierarchicalWindScale(float metresPerMps) {
        if(!std::isfinite(metresPerMps)||metresPerMps<0||metresPerMps>0.5f)
            throw std::invalid_argument("TerraWeave hierarchical wind scale");
        hierarchicalWindScale_=metresPerMps;
    }

    // Near-tree geometry. PerBranch: one render node per branch with its own
    // screen-size LOD (needed for CPU per-branch wind poses), but one draw
    // per branch node. Merged: whole-tree Full/Reduced/Minimal meshes, one
    // instanced draw per species, tier and material. Auto (default) = Merged
    // when GPU hierarchical wind is on (it bends branches in the shader),
    // otherwise PerBranch. Call before the first addPrototype.
    void setTreeGeometry(ArborTreeGeometry geometry,TreeLodSettings lod={}) {
        if(!models_.empty())
            throw std::logic_error("TerraWeave tree geometry: set before addPrototype");
        treeGeometry_=geometry;
        treeLod_=lod;
    }
    ArborTreeGeometry treeGeometry() const {
        if(treeGeometry_!=ArborTreeGeometry::Auto)return treeGeometry_;
        return hierarchicalWind_?ArborTreeGeometry::Merged:ArborTreeGeometry::PerBranch;
    }

    // Optional host hook (editor / native presentation): assign textures or
    // material tweaks to each near-tree prototype right after mesh build,
    // before GPU upload. Called once per species, never per instance.
    using PrototypeDecorator=std::function<void(uint32_t speciesId,render::Model& model)>;
    void setPrototypeDecorator(PrototypeDecorator decorator) {decorator_=std::move(decorator);}
    // Far impostor atlas: rasterized from the near tree mesh and textures
    // (default) or the legacy skeleton disk/line silhouette. Before addPrototype.
    void setImpostorFromNearModel(bool on) {impostorFromNearModel_=on;}
    // Override automatic shape selection for subsequently added prototypes.
    void setImpostorContourBands(int bands) {
        if (bands != 0 && bands != 1 && bands != 3 && bands != 8)
            throw std::invalid_argument("expected 0, 1, 3 or 8 tree impostor bands");
        impostorContourBands_ = bands;
    }
    bool impostorFromNearModel() const {return impostorFromNearModel_;}

    void addPrototype(const TreeProfile& profile, uint64_t meshSeed,
                      ArborMeshSettings mesh = {8, true}) {
        if (profile.speciesId == 0 || models_.contains(profile.speciesId))
            throw std::invalid_argument("TerraWeave duplicate/zero forest species");
        std::vector<int32_t> owners;
        // Grown trees are one merged mesh a tier, in every geometry mode.
        const bool merged=treeGeometry()==ArborTreeGeometry::Merged||profile.grownForm;
        std::unique_ptr<render::Model> model;
        if(profile.grownForm) {
            model=makeGrownTreeModel(profile,meshSeed,{},hierarchicalWind_ ? &owners : nullptr);
        } else if(merged) {
            TreeLodSettings settings=treeLod_;
            settings.mesh=mesh;
            model=makeArborTreeLodModel(profile,meshSeed,settings,
                                        hierarchicalWind_ ? &owners : nullptr);
        } else {
            BranchLodSettings settings;
            settings.mesh = mesh;
            model = makeArborBranchLodModel(profile, meshSeed, settings,
                                            hierarchicalWind_ ? &owners : nullptr);
        }
        // BranchLOD nodes and the skeleton use the same ordered seed. Store
        // compact branch origins once per SPECIES, never per cosmetic tree.
        if(decorator_)decorator_(profile.speciesId,*model);
        const TreeSkeleton skeleton=generateTree(profile,meshSeed,TreeLOD::High);
        if(hierarchicalWind_) {
            const auto found=windProfiles_.find(profile.speciesId);
            applyArborWind(*model,skeleton,owners,
                found!=windProfiles_.end()?found->second:defaultWindProfile_,
                windMasks_,*windAtlas_);
        }
        std::vector<render::float3> pivots;
        pivots.reserve(skeleton.branches.size());
        if(mesh.organicBranches&&!profile.grownForm) {
            const auto curves=arbor_detail::branchCurves(skeleton,mesh);
            for(const auto& curve:curves){const auto at=arbor_detail::curveSample(curve,0);
                pivots.push_back({at.x*.01f,at.y*.01f,at.z*.01f});}
        } else for(const TreeBranch& branch:skeleton.branches)
            pivots.push_back({float(branch.x0)*0.01f,
                              float(branch.y0)*0.01f,
                              float(branch.z0)*0.01f});
        // Merged trees have one node: no CPU per-branch pose (GPU rig or
        // whole-tree lean + crown wind instead).
        if(merged) pivots.clear();
        else if(pivots.size()!=model->nodes.size())
            throw std::logic_error("TerraWeave branch pose/skeleton mismatch");
        // Far impostors are baked from the actual near tree (geometry +
        // textures from the decorator), so near and far trees match. Textured
        // bakes use 256x512 view tiles (4096x512 atlas per species).
        ArborImpostorAtlasSettings impostorSettings;
        if(impostorFromNearModel_) impostorSettings.tile={256,512,8};
        impostorSettings.relief=profile.grownForm!=0; // lit in the frame like the near tree, not in the picture
        auto impostor = makeArborImpostorAtlas(profile, meshSeed, impostorSettings);
        if(impostorFromNearModel_)
            bakeArborImpostorFromModel(impostor,*model,impostorSettings);
        const int bands = impostorContourBands_.value_or(impostor.trimBakedLayers ? 1 : 0);
        if (bands) trimArborImpostorCards(impostor, bands);
        if(lumaImpostorCasters_)enableArborImpostorCasters(impostor);
        if(profile.grownForm && leafForm(grownSpecies(profile).leaf).kind!=LeafKind::Needle && grownSpecies(profile).form.crown!=ArborCrown::Palm) { // needles and palms stay in winter
            auto bare=makeBareGrownTreeModel(profile,meshSeed,{},hierarchicalWind_ ? &owners : nullptr);
            if(decorator_)decorator_(profile.speciesId,*bare);
            if(hierarchicalWind_) {
                const auto found=windProfiles_.find(profile.speciesId);
                applyArborWind(*bare,skeleton,owners,
                    found!=windProfiles_.end()?found->second:defaultWindProfile_,
                    windMasks_,*windAtlas_);
            }
            bareModels_.emplace(profile.speciesId,std::move(bare));
        }
        models_.emplace(profile.speciesId, std::move(model));
        billboardMaterials_.emplace(profile.speciesId, std::move(impostor.viewMaterials));
        billboards_.emplace(profile.speciesId, std::move(impostor.model));
        std::vector<std::pair<int32_t,int32_t>> order;
        if(!merged)for(int n:models_.at(profile.speciesId)->order)
            order.emplace_back(n,models_.at(profile.speciesId)->nodes[size_t(n)].parent);
        branchOrder_.emplace(profile.speciesId,std::move(order));
        branchPivots_.emplace(profile.speciesId,std::move(pivots));
        evergreen_[profile.speciesId]=treeIsEvergreen(profile);
        prototypeSeeds_[profile.speciesId]=meshSeed;
        if(phenology_!=CanopyPhenology{} || gpuCrownWindActive())
            rebuildPhenologyMaterials();
    }

    // Update presentation materials once per season/environment revision,
    // never once per tree. Call before recording renderer submissions.
    // The same shared models, atlas images and per-species batching survive.
    void setPhenology(CanopyPhenology value) {
        validateCanopyPhenology(value);
        if(value==phenology_)return;
        phenology_=value;
        rebuildPhenologyMaterials();
    }
    const CanopyPhenology& phenology() const {return phenology_;}
    // PHYSIS or native gameplay supplies a bounded, presentation-only wind
    // vector. Stable tick/key controls phase; no tree ECS or GPU buffers.
    void setWind(ForestWindState value) {
        validateForestWind(value);
        const bool wasActive=gpuCrownWindActive();
        wind_=value;
        if(wasActive!=gpuCrownWindActive())
            rebuildPhenologyMaterials(); // shader variant once, not per tick
    }
    const ForestWindState& wind() const {return wind_;}
    // Immutable PHYSIS/game field; never mutate the underlying snapshot
    // after publication to rendering and forest worker owners.
    void setWindField(std::shared_ptr<const ForestWindField> field) {
        if(field)field->validate();
        const bool wasActive=gpuCrownWindActive();
        const bool hasWind=field && field->anyWind();
        windField_=std::move(field);
        fieldHasWind_=hasWind;
        if(wasActive!=gpuCrownWindActive())rebuildPhenologyMaterials();
    }
    std::shared_ptr<const ForestWindField> windField() const {
        return windField_;
    }
    void setPresentationTick(uint64_t tick) {presentationTick_=tick;}
    void setWindTransitionRange(int32_t startCm,int32_t endCm) {
        if(startCm<0 || endCm<=startCm || endCm>100000000)
            throw std::invalid_argument("TerraWeave wind transition range");
        viewTransitionStartCm_=startCm;
        viewTransitionEndCm_=endCm;
    }
    // Bounded per-frame temporary pose arena. 0 disables branch poses,
    // preserving the original low-cost whole-tree lean fallback.
    void setBranchPoseBudgetBytes(size_t bytes) {
        if(bytes>8u*1024u*1024u)
            throw std::invalid_argument("TerraWeave branch pose budget");
        branchPoseBudgetBytes_=bytes;
    }
    size_t branchPoseBudgetBytes() const {return branchPoseBudgetBytes_;}

    // Roots are optional visual assets: no mesh or GPU resource exists
    // until a soil snapshot reports exposed tree/shrub roots. Grass has none.
    void setRootProfile(uint32_t speciesId,RootProfile profile) {
        validateRootProfile(profile);
        if(!models_.contains(speciesId))
            throw std::invalid_argument("TerraWeave unregistered root species");
        for(const auto& [key,model]:rootModels_) {
            (void)model;
            if(key.first==speciesId)
                throw std::logic_error(
                    "TerraWeave root profile cannot change after prototype preparation");
        }
        rootProfiles_[speciesId]=profile;
    }
    static uint32_t exposedRootTier(const RootState& state,
                                    RootProfile profile) {
        return profile.habit==PlantHabit::Grass ? 0u :
            shownRootTier(state.hasVisibleRoots,state.exposedCm,profile.depthCm);
    }
    void setRootStates(const std::vector<RootState>& states) {
        std::map<std::pair<uint32_t,uint64_t>,RootState> next;
        for(const auto& state:states) {
            const auto profile=rootProfile(state.speciesId);
            if(state.habit!=profile.habit ||
               state.habit==PlantHabit::Grass ||
               state.supportPermille>1000u ||
               state.exposedCm>profile.depthCm)
                throw std::invalid_argument("TerraWeave incompatible root state");
            if(!next.emplace(std::make_pair(state.speciesId,state.plantKey),
                             state).second)
                throw std::invalid_argument("TerraWeave duplicate root identity");
        }
        for(const auto& [key,state]:next) {
            const auto profile=rootProfile(key.first);
            const auto tier=exposedRootTier(state,profile);
            if(!tier)continue;
            const auto modelKey=std::make_pair(key.first,tier);
            if(!rootModels_.contains(modelKey))
                rootModels_.emplace(modelKey,makeExposedRootModel(
                    key.first,prototypeSeeds_.at(key.first),profile,tier));
        }
        rootStates_.swap(next);
    }
    size_t generatedRootPrototypes()const{return rootModels_.size();}
    bool pendingRootUploads()const {
        for(const auto& [key,model]:rootModels_) {
            (void)key;
            if(!model->vb.valid() || !model->ib.valid())return true;
        }
        return false;
    }

    size_t prototypeCount() const { return models_.size(); }
    render::Model* prototype(uint32_t speciesId) const {
        const auto it = models_.find(speciesId);
        return it == models_.end() ? nullptr : it->second.get();
    }

    render::Model* billboardPrototype(uint32_t speciesId) const {
        const auto it = billboards_.find(speciesId);
        return it == billboards_.end() ? nullptr : it->second.get();
    }

    uint32_t billboardAzimuthCount(uint32_t speciesId) const {
        const auto it = billboardMaterials_.find(speciesId);
        return it == billboardMaterials_.end() ? 0u :
               static_cast<uint32_t>(it->second.size());
    }

    // Configure before the first upload. The two switches are independent;
    // retaining CPU geometry does not change ordinary LOD selection.
    void configureHostRigidLod(bool retainGeometry,bool explicitTier){
        if(uploadStarted_)throw std::logic_error("TerraWeave forest caster policy after upload");
        retainLumaCasterGeometry_=retainGeometry;hostRigidLod_=explicitTier;
    }
    void configureLumaImpostorCasters(bool enabled){
        if(uploadStarted_||!models_.empty()||(enabled&&!retainLumaCasterGeometry_))
            throw std::logic_error("TerraWeave impostor casters require pre-prototype retained geometry");
        lumaImpostorCasters_=enabled;
    }
    // Prepare/upload once on the render thread. Keep the same adapter alive
    // for every scene frame and releaseModels before destroying the gfx device.
    bool uploadModels(gfx::Device& device) {
        uploadStarted_=true;
        const bool proveWind=hierarchicalWind_&&retainLumaCasterGeometry_&&treeGeometry()==ArborTreeGeometry::Merged;
        const bool proveImpostor=proveWind&&lumaImpostorCasters_;
        std::set<const render::Model*> freshlyUploaded;
        const auto upload = [&](auto& registry,bool proven) {
            for (auto& [id, model] : registry) {
                (void)id;
                if (model->vb.valid() && model->ib.valid()) continue;
                render::prepareModelUpload(*model);
                // VSM wind/impostor proofs certify the model's own VB/IB. Backends with shared
                // indexed MDI (Vulkan) would otherwise move small prototypes and cards into a
                // geometry-pool page, and the proof would be refused there.
                if(proven)model->batching.allowGeometryPool=false;
                if (!render::uploadModel(device, *model,false,true,retainLumaCasterGeometry_)) return false;
                if(proveWind)freshlyUploaded.insert(model.get());
            }
            return true;
        };
        // A finite VSM route borrows the same retained exact upload used
        // by checked Luma geometry. Ordinary forests allocate no proof.
        if(!upload(models_,proveWind)||!upload(bareModels_,false)||!upload(billboards_,proveImpostor)||!upload(rootModels_,false))return false;
        if(proveWind){
            for(const auto& [id,model]:models_){
                const auto old=sunVsmWindSources_.find(id);
                if(old!=sunVsmWindSources_.end()&&old->second.current(device,*model))continue;
                sunVsmWindSources_.erase(id);
                // A revision edit behind an already resident handle is not
                // evidence that the retained CPU geometry was reuploaded.
                if(!freshlyUploaded.contains(model.get()))continue;
                if(auto proof=render::prepareSunVsmPackedWindSource(device,*model))
                    sunVsmWindSources_.emplace(id,std::move(*proof));
            }
        }
        if(proveImpostor)for(const auto& [id,model]:billboards_){
            const auto old=sunVsmImpostorSources_.find(id);
            if(old!=sunVsmImpostorSources_.end()&&old->second.current(device,*model))continue;
            sunVsmImpostorSources_.erase(id);
            if(!freshlyUploaded.contains(model.get()))continue;
            if(auto proof=render::prepareSunVsmImpostorSource(device,*model))
                sunVsmImpostorSources_.emplace(id,std::move(*proof));
        }
        return true;
    }

    void releaseModels(gfx::Device& device) {
        sunVsmWindSources_.clear();sunVsmImpostorSources_.clear();
        for (auto& [id, model] : models_) {
            (void)id;
            render::releaseModel(device, *model);
        }
        for (auto& [id, model] : bareModels_) {
            (void)id;
            render::releaseModel(device, *model);
        }
        for (auto& [id, model] : billboards_) {
            (void)id;
            render::releaseModel(device, *model);
        }
        for(auto& [key,model]:rootModels_) {
            (void)key;
            render::releaseModel(device,*model);
        }
    }

    // Does not allocate a per-instance model or a second render pipeline.
    // Use buildFloraBatches(...) for stable filtering, thinning and ordering;
    // Renderer3D selects each branch's geometry LOD by its projected size.
    // Far Impostor batches use one camera-facing alpha-masked full-tree quad
    // with the nearest 4/8/16-view silhouette atlas slice as material override.
    template<class Emit>
    void forEachDraw(const std::vector<FloraBatch>& batches,
                     ForestRenderOriginCm origin, Emit&& emit,
                     std::optional<ForestCameraCm> camera = std::nullopt,
                     bool shadows = false) const {
        // Renderer3D::drawModel consumes nodeWorld synchronously and copies
        // node transforms into render items. For callbacks collecting draws,
        // pointers stay valid until the next forEachDraw() invocation.
        branchPoseArena_.clear();
        size_t branchPoseBytes=0;
        const auto inside = [](int64_t v) {
            return v >= -kWorldLimitCm && v <= kWorldLimitCm;
        };
        if (!inside(origin.x) || !inside(origin.y) || !inside(origin.z))
            throw std::out_of_range("TerraWeave forest render origin");
        if (camera && (!inside(camera->x) || !inside(camera->z)))
            throw std::out_of_range("TerraWeave forest camera extent");
        const ForestCameraCm macroCamera=camera.value_or(
            ForestCameraCm{origin.x,origin.z});
        ForestDrawView view;
        view.origin=origin;view.camera=camera;view.wind=wind_;view.field=windField_.get();
        view.atEye=sampleForestWindField(windField_.get(),macroCamera.x,macroCamera.z,wind_);
        view.fromCm=viewTransitionStartCm_;view.endCm=viewTransitionEndCm_;
        view.tick=presentationTick_;view.parts=hierarchicalWind_;view.crowns=gpuCrownWindActive();
        view.bends=hierarchicalWindScale_;
        for (const FloraBatch& batch : batches) {
            const bool card=batch.lod==TreeLOD::Impostor;
            const render::Model* leafy = card
                ? billboardPrototype(batch.speciesId)
                : prototype(batch.speciesId);
            if (!leafy) throw std::invalid_argument("TerraWeave unregistered forest species");
            const auto wood = card ? bareModels_.end() : bareModels_.find(batch.speciesId);
            const bool seasonal=phenology_!=CanopyPhenology{} || gpuCrownWindActive();
            const bool rigWind=hierarchicalWind_ && !card;
            // Ray tracing: grass-habit flora is RtSourceClass::Foliage (traced only with
            // Renderer3D::setRayTracingFoliage); trees and shrubs stay General.
            const auto habit = rootProfiles_.find(batch.speciesId);
            const bool grass=habit != rootProfiles_.end() && habit->second.habit == PlantHabit::Grass;
            // Both the branch model and the impostor use bark material 0
            // and foliage material 1. Bare deciduous trees submit ONLY
            // bark, eliminating invisible leaf draws in winter. Grown trees
            // have a model of wood with the fine branches that leaves hide.
            const bool leaves=canopyCoverPermille(phenology_,evergreen_.at(batch.speciesId))>0;
            ForestDrawList planned;
            planForestDraws(batch,view,leaves,planned);
            for (size_t i=0;i<planned.draws.size();++i) {
                const FoliageInstance& instance=batch.instances[i];
                const ForestDrawNumbers& now=planned.draws[i];
                const bool woodOnly=now.bare && wood!=bareModels_.end();
                const render::Model* model=woodOnly ? wood->second.get() : leafy;
                render::ModelDraw draw;
                draw.model = model;
                draw.world = now.world;
                if(now.bare && !woodOnly)
                    draw.primitiveMaterialFilter=0;
                draw.tint={now.brightness,now.brightness,now.brightness,1.0f};
                if (card) {
                    const auto& variants = (seasonal ? seasonalBillboardMaterials_ : billboardMaterials_).at(batch.speciesId);
                    const uint32_t azimuth = camera
                        ? selectArborImpostorAzimuth(
                            instance.yawMilliDegrees, instance.xCm, instance.zCm,
                            camera->x, camera->z,
                            static_cast<uint32_t>(variants.size()))
                        : 0u;
                    draw.materials = &variants[azimuth]; // stable per-species override
                    // A crown darkens itself in the shadow map, a flat card cannot. Mean of oak, linden, birch and
                    // pine against their last mesh level (docs/terrain/terra-plants.md).
                    if(shadows && variants[azimuth].front().normalTex>=0) {
                        const float dark=now.brightness*0.84f;
                        draw.tint={dark,dark,dark,1.0f};
                    }
                } else if(!woodOnly && seasonal) {
                    draw.materials=&seasonalNearMaterials_.at(batch.speciesId);
                }
                // Nearby BranchLOD has independent rigid nodes for trunk
                // and branches. More distant impostors remain on the cheap
                // whole-tree sway.
                if(!card && !rigWind && now.wind.branchFlexPermille>0 && now.blows) {
                    const size_t bytes=model->nodes.size()*
                        sizeof(render::mat4);
                    if(model->nodes.size()>1 &&
                       bytes<=branchPoseBudgetBytes_ &&
                       branchPoseBytes<=branchPoseBudgetBytes_-bytes) {
                        auto& pose=branchPoseArena_.emplace_back(model->nodes.size());
                        poseForestBranches(branchOrder_.at(batch.speciesId),branchPivots_.at(batch.speciesId),
                                           instance,now.wind,presentationTick_,batch.lod,pose);
                        draw.nodeWorld=&pose;
                        branchPoseBytes+=bytes;
                    }
                }
                // Stable per-tree identity, never the transient index in the
                // GPU instance buffer.
                draw.persistentId = now.id;
                draw.flags = render::kDrawStatic;
                if(grass) draw.flags |= render::kDrawRtFoliage;
                // Merged trees: Terra's FloraView distance tier picks the
                // whole-tree mesh (High=Full, Medium=Reduced, Low=Minimal).
                // The renderer's projected-size metric is too conservative
                // for a whole 20 m tree and would keep it at Full.
                if(!card && (hostRigidLod_ || (model->nodes.size()==1 &&
                   !model->meshes.empty() && model->meshes[0].lods.size()==2))){
                    draw.lodLevel=batch.lod==TreeLOD::High?0:batch.lod==TreeLOD::Medium?1:2;
                    draw.hostSelectedRigidLod=hostRigidLod_;
                }
                draw.maxVertexOffsetMetres=now.maxVertexOffsetMetres;
                draw.useVertexParameters=now.useVertexParameters;
                draw.vertexParameters=now.vertexParameters;
                emit(draw);
                // A tree whose ground was eroded remains at its planting
                // height. Only a precomputed exposed-root tier adds one
                // separate, shared bark model draw; no root mesh is
                // generated or submitted for normal flat-ground plants.
                if(card || rootStates_.empty()) continue;
                const auto root=rootStates_.find(std::make_pair(instance.speciesId,instance.key));
                if(root==rootStates_.end()) continue;
                const uint32_t tier=exposedRootTier(root->second,rootProfile(instance.speciesId));
                const auto proto=rootModels_.find({instance.speciesId,tier});
                if(!tier || proto==rootModels_.end() ||
                   !proto->second->vb.valid() || !proto->second->ib.valid()) continue;
                render::ModelDraw exposed;
                exposed.model=proto->second.get();
                exposed.world=forestTreeUpright(instance,origin);
                exposed.flags=render::kDrawStatic;
                exposed.persistentId=now.rootId;
                emit(exposed);
            }
            planned.check();
        }
    }

    // Rotation-independent bound of all original mesh tiers and the actual
    // impostor for the declared local wind ceiling; no second wind solver.
    std::optional<float> sunVsmFiniteSpeciesRadius(const gfx::Device& device,
            uint32_t species,float maxLocalWind) const {
        if(!hierarchicalWind_||!retainLumaCasterGeometry_||!hostRigidLod_||
           treeGeometry()!=ArborTreeGeometry::Merged||!rootStates_.empty()||
           !std::isfinite(maxLocalWind)||maxLocalWind<0||maxLocalWind>1)return {};
        const auto* mesh=prototype(species);
        const auto* card=billboardPrototype(species);
        const auto rig=sunVsmWindSources_.find(species);
        const auto imp=sunVsmImpostorSources_.find(species);
        if(!mesh||!card||rig==sunVsmWindSources_.end()||imp==sunVsmImpostorSources_.end()||
           !rig->second.current(device,*mesh)||!imp->second.current(device,*card)||
           rig->second.levels!=3)return {};
        std::array<render::SunVsmWorldBounds,4> boxes;
        for(int level=0;level<3;++level)
            if(!rig->second.bounds(level,rig->second.meshes[size_t(level)],
                    {maxLocalWind,maxLocalWind,0,1},boxes[size_t(level)]))return {};
        // .35 is the full canopy amplitude before impostor attenuation.
        if(!render::sunVsmCanopyBounds(imp->second.local,{.35f,.35f,0,1},boxes[3]))return {};
        return forestSpeciesRadius(boxes);
    }

    // Global world-space bound before inverse uniform scale. Existing
    // bilerp, border feather and macro blend are convex, apart from integer
    // truncation: at most four truncations per component (six cm/s in norm).
    std::optional<double> sunVsmFiniteWorldWind(const render::wind::SceneWind& scene) const {
        return forestWorldWind(scene,wind_,windField_.get(),hierarchicalWindScale_);
    }

    // Explicit finite authored placement owner. The caller guarantees that
    // these authored mesh/impostor batches contain EVERY forest caster in the certified world
    // domain (not buildFloraBatches' camera-thinned streaming snapshot).
    // Only the retained, merged, canonical WindRig route is admitted here.
    // Request VSM and a stable full-scene envelope/alpha epoch first.
    // Returns source submission eligibility, not GPU raster/receiver success.
    bool submitSunVsmFinite(render::Renderer3D& renderer,gfx::Device& device,
            const std::vector<FloraBatch>& batches,ForestRenderOriginCm origin,
            bool completeAuthoredPlacements) const {
        // A foreign device cannot authorize (or safely submit) these handles.
        if(!renderer.modelPacketDeviceMatches(device)){
            renderer.rejectSunVsmCasterSource();return false;
        }
        auto fallback=[&](){submit(renderer,batches,origin);return false;};
        if(!renderer.wantsSunVsmCasterSources()||!completeAuthoredPlacements||
           !hierarchicalWind_||!retainLumaCasterGeometry_||
           treeGeometry()!=ArborTreeGeometry::Merged||!rootStates_.empty()||batches.size()>512||
           renderer.windRigDebugView()!=render::wind::WindDebugView::Off)return fallback();
        // Keep bounded draw snapshots; no per-tree geometry, pose or GPU buffer.
        // Never reinterpret camera cards or omitted roots as mesh casters.
        size_t count=0;
        std::set<std::pair<uint32_t,uint64_t>> ids;
        std::map<const render::Model*,const render::SunVsmPackedWindSource*> proofs;
        std::map<const render::Model*,const render::SunVsmImpostorSource*> impostorProofs;
        for(const auto& batch:batches){
            if((batch.lod!=TreeLOD::High&&batch.lod!=TreeLOD::Medium&&batch.lod!=TreeLOD::Low&&batch.lod!=TreeLOD::Impostor)||
               batch.instances.size()>512-count)return fallback();
            if(const auto habit=rootProfiles_.find(batch.speciesId);
               habit!=rootProfiles_.end()&&habit->second.habit==PlantHabit::Grass)return fallback();
            if(!batch.instances.empty()){
                if(batch.lod==TreeLOD::Impostor){
                    const auto proof=sunVsmImpostorSources_.find(batch.speciesId);
                    const auto* model=billboardPrototype(batch.speciesId);
                    if(!model||proof==sunVsmImpostorSources_.end()||!proof->second.current(device,*model))return fallback();
                    impostorProofs.emplace(model,&proof->second);
                }else{
                    const auto proof=sunVsmWindSources_.find(batch.speciesId);
                    const auto* model=prototype(batch.speciesId);
                    if(!model||proof==sunVsmWindSources_.end()||!proof->second.current(device,*model))return fallback();
                    proofs.emplace(model,&proof->second);
                }
            }
            for(const auto& v:batch.instances)
                if(!v.key||!ids.emplace(v.speciesId,v.key).second)return fallback();
            count+=batch.instances.size();
        }
        const auto cameraCm=drawCameraCm(renderer,origin);
        std::vector<render::ModelDraw> original,certified;
        original.reserve(count);certified.reserve(count);
        bool valid=true;
        std::set<uint64_t> persistent;
        size_t animationCasters=0;
        forEachDraw(batches,origin,[&](const render::ModelDraw& d){
            original.push_back(d);
            if(!valid)return;
            if(!d.model||!d.persistentId||!persistent.insert(d.persistentId).second||
               d.nodeWorld||d.vertexOverride.valid()){valid=false;return;}
            if(const auto card=impostorProofs.find(d.model);card!=impostorProofs.end()){
                const auto* proof=card->second;
                if(!d.materials||d.materials->size()!=2||d.lodLevel>0||d.hostSelectedRigidLod||
                   animationCasters>1022||!proof->material(*d.model,(*d.materials)[0],false)||
                   !proof->material(*d.model,(*d.materials)[1],true)||
                   !render::modelCpuFiniteAffine(d.world)){valid=false;return;}
                animationCasters+=2;
                render::ModelDraw out=d;
                // Preserve Flora's actual camera-facing transform and UV
                // override; never turn the card toward the shadow camera.
                // The bark stays rigid. The foliage uses the existing
                // texture-free canopy graph (zero inputs when calm).
                if(!out.useVertexParameters)out.vertexParameters={0,0,0,0};
                out.useVertexParameters=true;
                render::SunVsmWorldBounds bounds;
                if(!render::sunVsmCanopyBounds(proof->local,out.vertexParameters,bounds)){
                    valid=false;return;
                }
                out.flags&=~uint32_t(render::kDrawStatic);
                out.sunVsmStaticCaster=false;out.sunVsmImpostorCaster=true;
                out.sunVsmSourceGeneration=proof->generation;
                out.sunVsmAnimationRevision=proof->generation;
                out.sunVsmAnimationBoundsMin=bounds.lo;out.sunVsmAnimationBoundsMax=bounds.hi;
                certified.push_back(std::move(out));return;
            }
            if(d.lodLevel<0||d.lodLevel>2){valid=false;return;}
            // Match the exact owning prototype and current immutable upload.
            const auto found=proofs.find(d.model);
            if(found==proofs.end()){valid=false;return;}
            const auto* proof=found->second;
            const auto& mats=d.materials?*d.materials:d.model->materials;
            if(mats.size()<d.model->materials.size()){valid=false;return;}
            const auto& node=d.model->nodes[0];
            const int selected=render::hostRigidLodMesh(*d.model,node,d.lodLevel);
            if(selected<0){valid=false;return;}
            const auto& mesh=d.model->meshes[size_t(selected)];
            for(const auto& p:mesh.primitives){
                if(!p.indexCount)continue;
                if(++animationCasters>1024||p.material<0||size_t(p.material)>=mats.size()){
                    valid=false;return;
                }
                const auto& mat=mats[size_t(p.material)];
                const auto current=render::checkedPackedWindRig(device,*d.model,mat);
                if(!current||!proof->rig.same(*current)||mat.vertexColors||mat.transparent||
                   mat.shading!=render::ShadingModel::Pbr||
                   (mat.alpha!=render::AlphaMode::Opaque&&mat.alpha!=render::AlphaMode::Mask)){
                    valid=false;return;
                }
            }
            render::ModelDraw out=d;
            // Precisely mirror Renderer3D::applyWindRig on a calm Flora draw.
            // When no wind owner supplies parameters, zero is the ordinary
            // graph's input. Explicit parameters prevent a second injection.
            if(!out.useVertexParameters){
                out.vertexParameters=render::wind::windRigVertexParameters(
                    render::wind::windRigParamsForDraw(renderer.sceneWind(),out.world));
                out.useVertexParameters=true;
            }
            render::SunVsmWorldBounds bounds;
            if(!proof->bounds(out.lodLevel,selected,out.vertexParameters,bounds)||
               !render::modelCpuFiniteAffine(out.world)){valid=false;return;}
            out.flags&=~uint32_t(render::kDrawStatic);
            out.sunVsmStaticCaster=false;
            // The very same explicit authored tier drives both ordinary
            // raster and VSM. Never let automatic LOD or shadow proxies
            // silently substitute a different mesh while the proof is live.
            out.hostSelectedRigidLod=true;
            if(!render::hostRigidLodDrawAdmitted(out)){valid=false;return;}
            out.sunVsmSourceGeneration=proof->generation;
            // Rig pixels are immutable within this publication; exact wind
            // parameters and world matrices already enter the roster key.
            out.sunVsmAnimationRevision=proof->generation;
            out.sunVsmAnimationBoundsMin=bounds.lo;out.sunVsmAnimationBoundsMax=bounds.hi;
            certified.push_back(std::move(out));
        },cameraCm);
        if(!valid||original.size()!=count||certified.size()!=count){
            renderer.rejectSunVsmCasterSource();
            for(const auto& d:original)renderer.drawModel(d);
            return false;
        }
        for(const auto& d:certified)renderer.drawModel(d);
        return true;
    }

    // The host first requests VSM with a stable full-scene envelope containing
    // resident AND omitted chunks. It must not derive coverage from batches.
    // Reuse the finite authored draw path and existing renderer exclusions;
    // if anything fails, ordinary submitted geometry is still drawn once.
    bool submitSunVsmCovered(render::Renderer3D& renderer,gfx::Device& device,
            const std::vector<FloraBatch>& batches,ForestRenderOriginCm origin,
            const ForestSunVsmCoverage& coverage,uint64_t currentPublication) const {
        if(!renderer.modelPacketDeviceMatches(device)){
            renderer.rejectSunVsmCasterSource();return false;
        }
        if(!renderer.wantsSunVsmCasterSources()){
            submit(renderer,batches,origin);return false;
        }
        const auto omitted=forestSunVsmOmittedBounds(coverage,currentPublication,origin,batches);
        if(!omitted){submit(renderer,batches,origin);return false;}
        for(const auto& bounds:*omitted)
            if(!renderer.excludeSunVsmCasterSource(bounds.lo,bounds.hi)){
                submit(renderer,batches,origin);return false;
            }
        // Membership has been proved for every resident authored placement;
        // every other occupied chunk has an explicit unavailable-source bound.
        return submitSunVsmFinite(renderer,device,batches,origin,true);
    }

    // Ordinary camera-streamed Flora is not a full-domain certificate.
    // Call after Renderer3D::beginScene and before Renderer3D::render.
    void submit(render::Renderer3D& renderer, const std::vector<FloraBatch>& batches,
                ForestRenderOriginCm origin = {}) const {
        if(renderer.wantsSunVsmCasterSources())renderer.rejectSunVsmCasterSource();
        const auto cameraCm=drawCameraCm(renderer,origin);
        const bool shadows=renderer.shadowQuality()!=render::ShadowQuality::Off;
        if (renderer.windRigDebugView() != render::wind::WindDebugView::Skeleton) {
            forEachDraw(batches, origin, [&](const render::ModelDraw& draw) {
                renderer.drawModel(draw);
            }, cameraCm, shadows);
            return;
        }
        std::map<const render::Model*, std::optional<render::wind::ModelWindRigView>> rigs;
        std::vector<render::wind::WindDebugLine> lines;
        constexpr size_t maxLines = 16384;
        forEachDraw(batches, origin, [&](const render::ModelDraw& draw) {
            if (!draw.model || lines.size() + 4 > maxLines) return;
            auto [it, inserted] = rigs.try_emplace(draw.model);
            if (inserted) it->second = render::wind::findWindRig(*draw.model);
            if (!it->second) return;
            const auto params = render::wind::windRigParamsForDraw(renderer.sceneWind(), draw.world);
            render::wind::windRigDebugLines(*it->second, draw.world, params, lines, 4,
                                             (maxLines - lines.size()) / 4);
        }, cameraCm);
        for (const auto& line : lines)
            renderer.line({line.a.x,line.a.y,line.a.z}, {line.b.x,line.b.y,line.b.z}, line.rgba);
    }

private:
    static ForestCameraCm drawCameraCm(const render::Renderer3D& renderer,ForestRenderOriginCm origin){
        const auto camera = renderer.cameraPos();
        return forestCameraCm({camera.x,camera.y,camera.z},origin);
    }

    RootProfile rootProfile(uint32_t speciesId)const {
        if(const auto it=rootProfiles_.find(speciesId);
           it!=rootProfiles_.end())return it->second;
        return defaultRootProfile(PlantHabit::Tree);
    }
    bool gpuCrownWindActive() const {
        return wind_.branchFlexPermille>0 &&
               wind_.maxLeanMilliDegrees>0 &&
               ((wind_.xCmPerSec!=0 || wind_.zCmPerSec!=0) ||
                fieldHasWind_);
    }
    void rebuildPhenologyMaterials() {
        seasonalNearMaterials_.clear();
        seasonalBillboardMaterials_.clear();
        if(phenology_==CanopyPhenology{} && !gpuCrownWindActive())return;
        const auto tint=[this](render::Material& m,uint32_t coverage) {
            if(tintCanopy(m.baseColor,phenology_,coverage)){
                m.alpha=render::AlphaMode::Blend;
                m.transparent=true;
                m.castShadow=false; // do not cast fully opaque summer leaf shadows
            }
        };
        for(const auto& [id,model]:models_) {
            auto materials=model->materials;
            if(materials.size()>1) {
                tint(materials[1],canopyCoverPermille(
                    phenology_,evergreen_.at(id)));
                // Rigged near trees keep their hierarchical wind graph.
                if(gpuCrownWindActive() && !hierarchicalWind_)
                    materials[1].shaderGraph=canopyWindGraph();
            }
            seasonalNearMaterials_.emplace(id,std::move(materials));
        }
        // The impostor atlas now has two disjoint pages in ONE GPU image:
        // bark material 0 is never tinted/faded, foliage material 1 is
        // seasonally adjusted. Per-azimuth override vectors remain stable
        // across frame submissions, with no per-instance materials.
        for(const auto& [id,variants]:billboardMaterials_) {
            auto seasonal=variants;
            const uint32_t coverage=canopyCoverPermille(
                phenology_,evergreen_.at(id));
            for(auto& materials:seasonal) {
                if(materials.size()!=2)
                    throw std::logic_error("TerraWeave impostor material slots");
                tint(materials[1],coverage);
                if(gpuCrownWindActive())
                    materials[1].shaderGraph=canopyWindGraph();
            }
            seasonalBillboardMaterials_.emplace(id,std::move(seasonal));
        }
    }
    CanopyPhenology phenology_{};
    ForestWindState wind_{};
    std::shared_ptr<const ForestWindField> windField_;
    bool fieldHasWind_=false;
    // Native scene config can set these to the Flora medium-to-cull band.
    // Defaults match the existing forest view; no field = no blend overhead.
    int32_t viewTransitionStartCm_=9000;
    int32_t viewTransitionEndCm_=24000;
    uint64_t presentationTick_=0;
    size_t branchPoseBudgetBytes_=4u*1024u*1024u;
    // Stable deque element addresses for ModelDraw::nodeWorld borrowed
    // pointers, valid until the next forEachDraw call on this adapter.
    mutable std::deque<std::vector<render::mat4>> branchPoseArena_;
    std::map<uint32_t,std::vector<render::float3>> branchPivots_;
    std::map<uint32_t,std::vector<std::pair<int32_t,int32_t>>> branchOrder_; // a branch and what it grows on
    std::map<uint32_t,bool> evergreen_;
    std::map<uint32_t,uint64_t> prototypeSeeds_;
    PrototypeDecorator decorator_;
    bool impostorFromNearModel_=true;
    std::optional<int> impostorContourBands_;
    ArborTreeGeometry treeGeometry_=ArborTreeGeometry::Auto;
    TreeLodSettings treeLod_;
    bool hierarchicalWind_=false;
    bool retainLumaCasterGeometry_=false,hostRigidLod_=false,uploadStarted_=false;
    bool lumaImpostorCasters_=false;
    float hierarchicalWindScale_=0.035f;
    render::wind::WindMaskLibrary windMasks_;
    std::shared_ptr<render::wind::WindMaskAtlas> windAtlas_;
    render::wind::WindProfile defaultWindProfile_;
    std::map<uint32_t,render::wind::WindProfile> windProfiles_;
    std::map<uint32_t,RootProfile> rootProfiles_;
    std::map<std::pair<uint32_t,uint64_t>,RootState> rootStates_;
    std::map<std::pair<uint32_t,uint32_t>,
             std::unique_ptr<render::Model>> rootModels_;
    std::map<uint32_t,std::vector<render::Material>> seasonalNearMaterials_;
    std::map<uint32_t,std::vector<std::vector<render::Material>>> seasonalBillboardMaterials_;
    std::map<uint32_t,render::SunVsmPackedWindSource> sunVsmWindSources_;
    std::map<uint32_t,render::SunVsmImpostorSource> sunVsmImpostorSources_;
    std::map<uint32_t, std::unique_ptr<render::Model>> models_;
    std::map<uint32_t, std::unique_ptr<render::Model>> bareModels_; // grown trees without leaves
    std::map<uint32_t, std::unique_ptr<render::Model>> billboards_;
    // Lifetime of these vectors covers all queued ModelDraws until render().
    // Distinct views have distinct UV transforms; GPU texture stays shared.
    std::map<uint32_t, std::vector<std::vector<render::Material>>> billboardMaterials_;
};

} // namespace nemi::terraweave
