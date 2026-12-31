#include "apps/studio-native/StudioFacialGpuPreview.h"
#include "apps/studio-native/StudioHumanCharacterBuild.h"
#include "engine/character/vivid/HumanWalkPreview.h"
#include "engine/character/vivid/HumanHairFringe.h"
#if NEMI_VIVID_AGE
#include "engine/character/vivid/FaceDropEffect.h"
#endif
#include <chrono>
#include "apps/studio-native/StudioContentDirectory.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iterator>
#include <limits>
#include <stdexcept>

namespace nemi::studio {
namespace fs=std::filesystem;

static render::mat4 portraitTransform(const render::Model& model) {
    const auto extent=model.boundsMax-model.boundsMin;
    const auto center=(model.boundsMax+model.boundsMin)*.5f;
    const float scale=2.f/std::max({extent.x,extent.y,extent.z,.0001f});
    return render::mat4::scale({scale,scale,scale})*
           render::mat4::translate({-center.x,-center.y,-center.z});
}

bool StudioFacialGpuPreview::frameEyes(const render::Model& model,render::Camera& camera,
                                       const vivid::HumanAppearance* appearance) {
    int left=model.findNode("VividEye_l"),right=model.findNode("VividEye_r");
    if(left<0 || right<0) {
        left=model.findNode("FACIAL_L_Eye");
        right=model.findNode("FACIAL_R_Eye");
    }
    if(size_t(left)>=model.bindWorld.size() || size_t(right)>=model.bindWorld.size())return false;
    const auto world=portraitTransform(model);
    // Apply the same body edits as submit(), including leg length and height,
    // but keep the bind pose independent of the selected clip and gaze.
    auto nodes=model.bindWorld;
    if(appearance) {
        if(nodes.size()!=model.nodes.size())return false;
        try {vivid::applyHumanBody(model,*appearance,nodes);}
        catch(const std::invalid_argument&) {return false;}
    }
    const auto eye=[&](int i){return world.transformPoint(nodes[i].transformPoint({0,0,0}));};
    const auto a=eye(left),b=eye(right);
    const float span=render::length(a-b);
    // Reject coincident helpers, implausible spacing and unconverted rig axes.
    // The height of a full-body portrait is two preview units.
    if(!(span>.035f && span<.16f && std::abs(a.x-b.x)>.85f*span &&
         render::length(a)<1.6f && render::length(b)<1.6f))return false;
    camera.target=(a+b)*.5f;
    camera.target.y-=.2f*span;
    camera.distance=8.f*span;
    camera.pitch=0.f;
    return true;
}

bool StudioFacialGpuPreview::readProjectFile(
        const fs::path& projectRoot,const std::string& key,
        std::string& bytes) {
    bytes.clear();
    if(key.empty() || fs::path(key).is_absolute())return false;
    const fs::path content=fs::weakly_canonical(
        studioContentRoot(projectRoot));
    const fs::path requested=fs::path(key).lexically_normal();
    const fs::path relative=requested.lexically_relative("content");
    if(relative.empty() || relative.is_absolute())return false;
    for(const auto& part:relative)
        if(part.empty() || part=="." || part=="..")return false;
    fs::path cursor=content;
    for(const auto& part:relative) {
        cursor/=part;
        std::error_code ec;
        const auto status=fs::symlink_status(cursor,ec);
        if(ec || fs::is_symlink(status))return false;
    }
    std::error_code ec;
    if(!fs::is_regular_file(cursor,ec) || ec)return false;
    const auto len=fs::file_size(cursor,ec);
    if(ec || len>128u*1024u*1024u)return false;
    std::ifstream input(cursor,std::ios::binary);
    if(!input)return false;
    // Read the known bounded size in one operation. Reject truncated or
    // concurrently extended resources instead of publishing a partial model.
    bytes.resize(size_t(len));
    if(!input.read(bytes.data(),std::streamsize(len)) ||
       input.peek()!=std::char_traits<char>::eof() || input.bad()) {
        bytes.clear();
        return false;
    }
    return true;
}

bool StudioFacialGpuPreview::clear(
        gfx::Device& device,render::Renderer3D& renderer) noexcept {
#if NEMI_VIVID_AGE
    if(drops_) {
        if(!gpuLease_.validFor(device))return false;
        if(!device.waitForResourceIdle())device.waitIdle();
        drops_->shutdown();
        drops_.reset();
        dropEffect_=-1;
    }
    jaw_={};headNode_=-1;departures_.clear();
#endif
    // Detach CPU readers before the shared owner drains GPU retirements.
    appearanceOnly_=false;
    facial_.clear();
    animator_.setModel(nullptr);
    pose_.clear();
    portraitMotion_={};
    portraitHair_={};
    lids_={};
    expressionTransition_={};
    nodeWorld_.clear();
    mouth_={};
    metaRig_={};model_=nullptr;hair_=nullptr;framed_=false;pickSurface_={};pristine_.reset();appliedFace_=Json();appliedLook_=Json();appliedWardrobe_=Json();tryOnRevision_=0;tryOnGuid_.clear();hairKey_.clear();creatorRig_=vivid::RigAuthoring{};
    guid_.clear();projectRoot_.clear();modelKey_.clear();
    pendingSource_.clear();pendingProject_.clear();pendingGuid_.clear();
    pendingRevision_=revision_=rejectedRevision_=0;
    rejectedGuid_.clear();rejectedProject_.clear();rejectedError_.clear();
    readerProject_.clear();
    if(!provider_)return true;
    try {
        provider_->stopAsync();
        if(!gpuLease_.validFor(device))
            throw std::runtime_error("Facial Model GPU epoch expired");
        for(const auto& [key,model]:provider_->resources().models()) {
            (void)key;
            if(model)renderer.invalidateModelCachesFor(model.get());
        }
        provider_->shutdown(device);
        provider_.reset();
        return true;
    }catch(...) {
        // The shared cache still owns partial/resident GPU resources. Do
        // not destroy its CPU ownership when completion cannot be proven.
        (void)provider_.release();
        return false;
    }
}

bool StudioFacialGpuPreview::sync(
        gfx::Device& device,render::Renderer3D& renderer,
        const std::string& projectRoot,
        const StudioFacialPreviewBinding& binding,std::string& error) {
    error.clear();
    if(!gpuLease_.validFor(device)) {
        error="Facial Model GPU epoch or owner thread mismatch";
        return false;
    }
    if(!binding.bound()) {
        if(!clear(device,renderer))error="Facial GPU retirement pending device completion";
        return error.empty();
    }
    try {
        // Identical relative texture paths in different projects must never
        // reuse the previous project's decoded/GPU texture cache.
        if(provider_ && !readerProject_.empty() && readerProject_!=projectRoot)
            if(!clear(device,renderer))
                throw std::runtime_error("Previous project GPU retirement failed");
        if(!provider_) {
            provider_=std::make_unique<render::ModelAssetProvider>();
            provider_->setGpuDeviceLease(gpuLease_);
            provider_->setCpuMaxQueued(1);
        }
        // Poll before beginFrame and before acquiring the render read lease.
        provider_->collectRetired(device);
        if(model_ && revision_==binding.revision() &&
           guid_==binding.guid() && projectRoot_==projectRoot)return true;
        // Interactive edits of the SAME character (look sliders, face blend,
        // sculpt strokes) never re-import the asset: materials are rebuilt
        // from the pristine copy, face geometry is re-deformed on the CPU
        // and only the dedicated vertex buffer is rewritten.
        if(model_ && pristine_ && guid_==binding.guid() && projectRoot_==projectRoot &&
           !binding.creatorMode() && appearanceOnly_ && binding.appearanceOnly() &&
           binding.wardrobe()==appliedWardrobe_ && binding.reloadSerial()==appliedReload_ &&
           editInPlace(device,renderer,binding)) {
            revision_=binding.revision();
            rejectedRevision_=0;rejectedError_.clear();
            return true;
        }
        if(rejectedRevision_==binding.revision() &&
           rejectedGuid_==binding.guid() && rejectedProject_==projectRoot &&
           !rejectedError_.empty()) {
            error=rejectedError_;
            return false;
        }
        if(binding.creatorMode()) {
            // Digital Human Creator: regenerate the procedural VIVID human
            // on this owner thread from the validated document copy, then
            // publish head + groom cards under fresh generation keys. The
            // previous generation stays drawable until publication succeeds.
            if(!pendingSource_.empty()){provider_->cancelAsync(pendingSource_);pendingSource_.clear();}
            vivid::HumanCreatorWorkbench creator;std::string loadError;
            if(!creator.loadDocument(binding.creatorDocument(),&loadError))
                throw std::runtime_error("Human Creator: "+loadError);
            auto built=creator.buildModels(vivid::GroomQuality::Medium);
            const int previewBase=vivid::appendHumanPreviewClips(*built.head);
            if(provider_->publicationBackpressured()) {
                error="Human Creator publication waiting for GPU retirement";
                return false;
            }
            const auto serial=std::to_string(++publicationSerial_);
            auto* head=provider_->publishPrepared(device,"studio-creator-head/"+serial,std::move(built.head));
            render::Model* hair=built.hair?provider_->publishPrepared(device,"studio-creator-hair/"+serial,std::move(built.hair)):nullptr;
            std::vector<std::string> retired;
            if(!modelKey_.empty())retired.push_back(modelKey_);
            if(!hairKey_.empty())retired.push_back(hairKey_);
            if(!retired.empty())
                provider_->resources().invalidateSources(device,retired,[&](const auto& affected) {
                    for(const auto& item:affected)
                        if(item.model)renderer.invalidateModelCachesFor(item.model);
                    animator_.setModel(nullptr);
                    facial_.clear();
                });
            appearanceOnly_=true;facial_=lib::animation::FacialPreviewSession{};
            mouth_={};
#if NEMI_VIVID_AGE
            resetDrops();jaw_={};headNode_=-1;
#endif
            portraitMotion_={};
            portraitHair_={};
            lids_={};
            model_=head;hair_=hair;
            modelKey_="studio-creator-head/"+serial;hairKey_=hair?"studio-creator-hair/"+serial:std::string();
            creatorRig_=creator.rigCorrections();
            animator_.setModel(model_);
            previewClipBase_=previewBase;activePreviewClip_=-1;expressionTransition_={};
            projectRoot_=projectRoot;guid_=binding.guid();revision_=binding.revision();
            pendingRevision_=0;pendingGuid_.clear();pendingProject_.clear();
            rejectedRevision_=0;rejectedGuid_.clear();rejectedProject_.clear();rejectedError_.clear();
            return true;
        }
        if(!hairKey_.empty()) {
            // Leaving Creator mode: the groom generation is not part of an
            // imported character; retire it with the next publication.
            provider_->resources().invalidateSources(device,{hairKey_},[&](const auto& affected) {
                for(const auto& item:affected)
                    if(item.model)renderer.invalidateModelCachesFor(item.model);
            });
            hairKey_.clear();hair_=nullptr;creatorRig_=vivid::RigAuthoring{};
        }
        render::ModelAssetProvider::Prepared prepared;
        // Finished/abandoned try-on assemblies are joined only once ready.
        std::erase_if(staleTryOn_,[](auto& f){return f.wait_for(std::chrono::seconds(0))==std::future_status::ready;});
        if(!binding.wardrobe().isNull()) {
            // Live try-on: assemble base + wardrobe on a worker (small
            // textures, look and face applied below like an import).
            if(tryOnRevision_!=binding.revision() || tryOnGuid_!=binding.guid()) {
                if(tryOnJob_.valid())staleTryOn_.push_back(std::move(tryOnJob_));
                auto reader=studio::humanCharacterReader(studio::studioContentRoot(projectRoot));
                tryOnJob_=std::async(std::launch::async,[reader,path=binding.path(),recipe=binding.wardrobe()]{
                    return vivid::assembleHumanCharacter(path,reader,recipe,vivid::HumanAppearance{},256,nullptr);});
                tryOnRevision_=binding.revision();tryOnGuid_=binding.guid();
            }
            if(tryOnJob_.wait_for(std::chrono::seconds(0))!=std::future_status::ready) {
                error="Примерка одежды…";
                return false;
            }
            prepared.model=tryOnJob_.get(); // rethrows assembly errors
            tryOnRevision_=0;
        } else {
            const std::string source="content/"+binding.path();
            if(pendingRevision_!=binding.revision() ||
               pendingGuid_!=binding.guid() || pendingProject_!=projectRoot) {
                if(!pendingSource_.empty())provider_->cancelAsync(pendingSource_);
                render::ModelAssetProvider::Prepared discarded;
                while(provider_->takePrepared(discarded)) {}
                if(readerProject_!=projectRoot) {
                    // Rare project switch joins the old reader's CPU work.
                    // Ordinary generation changes only invalidate its result.
                    provider_->setReader([root=fs::path(projectRoot)](
                            const std::string& key,std::string& bytes) {
                        return readProjectFile(root,key,bytes);
                    });
                    readerProject_=projectRoot;
                }
                if(!provider_->requestAsync(source,render::ModelLoadPriority::Interactive)) {
                    error="Facial model import waiting for resource capacity";
                    return false;
                }
                pendingSource_=source;
                pendingRevision_=binding.revision();
                pendingGuid_=binding.guid();
                pendingProject_=projectRoot;
            }
            if(provider_->publicationBackpressured()) {
                error="Facial model publication waiting for GPU retirement";
                return false;
            }
            if(!provider_->takePrepared(prepared)) {
                error="Loading facial model";
                return false;
            }
            if(prepared.source!=pendingSource_) {
                error="Loading facial model";
                return false; // stale different-source result never gets published
            }
        }
        if(!prepared.model)
            throw std::runtime_error(prepared.warnings.empty()
                ?"Model import returned no Model":prepared.warnings.back());
        if(prepared.model->nodes.empty() || prepared.model->vertices.empty())
            throw std::runtime_error("Imported facial Model has no geometry");
        lib::animation::FacialPreviewSession newSession;
        lib::animation::FacialPreviewSession::Vectors ikTargets;
        for(const auto& [name,v]:binding.vectors())
            ikTargets.emplace(name,render::float3{v[0],v[1],v[2]});
        // MetaHuman skeletons get presentation drivers (half/twist, jaw, eyes).
        if(binding.appearance())vivid::HumanPortraitHair::separate(*prepared.model);
        auto nextRig=vivid::buildMetaHumanRig(*prepared.model);
        if(binding.face() && binding.face()->isPortraitLibrary()) {
            vivid::addHumanHairFringes(*prepared.model,[](const render::Material& m){
                return m.alpha==render::AlphaMode::Mask &&
                       (m.name=="Hair" || m.name=="Brows" || m.name=="Lashes");
            });
        }
        // Pristine CPU copy (no texture pixels) for fast in-place edits.
        std::unique_ptr<render::Model> pristine;
        {
            auto images=std::move(prepared.model->images);
            pristine=std::make_unique<render::Model>(*prepared.model);
            prepared.model->images=std::move(images);
        }
        const auto* selection=binding.face()?&*binding.face():nullptr;
        if(binding.appearance())selection=vivid::portraitSelection(*prepared.model,selection);
        vivid::HumanPortraitBlink nextLids;
        if(selection) {
            const auto resolved=vivid::resolveHumanAge(*selection,binding.appearance()?&*binding.appearance():nullptr,prepared.model.get());
            nextLids.bind(*prepared.model,resolved.ageTargets);
            vivid::applyHumanFaceShape(*prepared.model,resolved);
            if(binding.appearance())vivid::fitHumanPortraitEyes(*prepared.model,nextLids);
        }
        // Sculpt picking needs CPU triangles; GPU publication may drop them.
        vivid::HumanFacePickSurface nextPick;
        if(binding.face() && !binding.face()->meshes.empty()) {
            try {nextPick=vivid::humanFacePickSurface(*prepared.model,*binding.face());}
            catch(const std::exception&) {} // sculpt reports "pick a face mesh"; preview still shows
        }
        if(binding.appearance())vivid::applyHumanAppearance(*prepared.model,*binding.appearance());
        if(binding.face() && binding.face()->isPortraitLibrary())
            vivid::syncHumanHairFringes(prepared.model->materials,vivid::HairCardLayout::FittedQuarterAtlas);
        if(!binding.appearanceOnly() && !newSession.configure(*prepared.model,binding.document(),
                                 binding.scalars(),ikTargets,error))
            throw std::runtime_error(error);
        // Use the same in-place walk as the VIVID creator. Preserve authored clips.
        if(binding.face() && binding.face()->isPortraitLibrary() &&
           binding.appearance() && binding.appearance()->materials.contains("Outfit") &&
           std::none_of(prepared.model->clips.begin(),prepared.model->clips.end(),
                        [](const auto& c){return c.name=="vivid_generated_walk";})) {
            try {
                prepared.model->clips.push_back(vivid::humanWalkPreviewClip(*prepared.model,{}));
            } catch(const std::invalid_argument&) {
                // A partial artist rig can still display authored clips and static poses.
            }
        }
        vivid::HumanPortraitHair nextHair;
        vivid::HumanPortraitMotion nextMotion;
        if(binding.appearance() && nextHair.bind(*prepared.model,nextLids))
            nextMotion.bind(*prepared.model,nextLids);
        vivid::ActorMouth nextMouth;
        nextMouth.bind(*prepared.model,nextMotion.node());
#if NEMI_VIVID_AGE
        vivid::FaceDrips nextJaw;
        int nextHead=-1;
        if(nextJaw.bind(*prepared.model)){
            for(size_t n=0;n<prepared.model->nodes.size();++n){
                const int mesh=prepared.model->nodes[n].mesh;
                if(mesh>=0 && size_t(mesh)<prepared.model->meshes.size() &&
                   prepared.model->meshes[mesh].name=="VividHead"){
                    nextHead=int(n);
                    break;
                }
            }
        }
#endif
        const int previewBase=vivid::appendHumanPreviewClips(*prepared.model);
        // CPU decoding/preparation is complete; validate the rig BEFORE any
        // GPU publication. Fresh owner keys preserve last-good on failure.
        const auto key="studio-facial-generation/"+std::to_string(++publicationSerial_);
        auto* published=provider_->publishPrepared(device,key,std::move(prepared.model));
        if(!modelKey_.empty()) {
            // Generation keys identify publications, not CPU source paths;
            // retire them without adding synthetic queue revision entries.
            provider_->resources().invalidateSources(device,{modelKey_},[&](const auto& affected) {
                for(const auto& item:affected)
                    if(item.model)renderer.invalidateModelCachesFor(item.model);
                animator_.setModel(nullptr);
                facial_.clear();
            });
        }
        appearanceOnly_=binding.appearanceOnly();
        pickSurface_=std::move(nextPick);
        pristine_=std::move(pristine);
        appliedFace_=selection?selection->toJson():Json();
        appliedLook_=binding.appearance()?binding.appearance()->toJson():Json();
        appliedWardrobe_=binding.wardrobe();
        metaRig_=std::move(nextRig);
        appliedReload_=binding.reloadSerial();
        mouth_=std::move(nextMouth);
#if NEMI_VIVID_AGE
        resetDrops();jaw_=std::move(nextJaw);headNode_=nextHead;
#endif
        portraitMotion_=std::move(nextMotion);
        portraitHair_=std::move(nextHair);
        lids_=std::move(nextLids);
        model_=published;
        modelKey_=key;
        facial_=std::move(newSession);
        animator_.setModel(model_);
        previewClipBase_=previewBase;activePreviewClip_=-1;expressionTransition_={};
        projectRoot_=projectRoot;guid_=binding.guid();revision_=binding.revision();
        pendingRevision_=0;pendingSource_.clear();pendingGuid_.clear();pendingProject_.clear();
        rejectedRevision_=0;rejectedGuid_.clear();rejectedProject_.clear();rejectedError_.clear();
        return true;
    }catch(const std::exception& ex) {
        error=ex.what();
        rejectedRevision_=binding.revision();
        rejectedGuid_=binding.guid();rejectedProject_=projectRoot;rejectedError_=error;
        return false;
    }
}

bool StudioFacialGpuPreview::editInPlace(gfx::Device& device,render::Renderer3D& renderer,
                                         const StudioFacialPreviewBinding& binding) {
    try {
        const bool original=binding.compareOriginal();
        const vivid::HumanFaceShape* shape=!original&&binding.face()?&*binding.face():nullptr;
        const vivid::HumanAppearance* appearance=!original&&binding.appearance()?&*binding.appearance():nullptr;
        if(appearance)shape=vivid::portraitSelection(*pristine_,shape);
        const Json face=original?Json::string("original"):shape?shape->toJson():Json();
        const Json look=original?Json::string("original"):appearance?appearance->toJson():Json();
        const bool faceChanged=!(face==appliedFace_) ||
            (shape && (!(look["values"]["portrait.age"]==appliedLook_["values"]["portrait.age"]) ||
                       !(look["values"]["portrait.pressLeft"]==appliedLook_["values"]["portrait.pressLeft"]) ||
                       !(look["values"]["portrait.pressRight"]==appliedLook_["values"]["portrait.pressRight"])));
        const bool lookChanged=!(look==appliedLook_);
        // Material roles (which source material is skin/hair/...) can change
        // the shader graph set; looks only change factors. Both are in-place.
        if(faceChanged) {
            if(!model_->vb.valid() || model_->geometryPoolPage)return false; // pooled: full reload
            render::Model work=*pristine_;
            vivid::HumanPortraitBlink nextLids;
            if(shape) {
                const auto resolved=vivid::resolveHumanAge(*shape,appearance,&work);
                nextLids.bind(work,resolved.ageTargets);
                vivid::applyHumanFaceShape(work,resolved);
                if(binding.appearance())vivid::fitHumanPortraitEyes(work,nextLids);
            }
            if(work.vertices.size()*sizeof(render::ModelVertex)==0 ||
               work.vertices.size()!=pristine_->vertices.size())return false;
            vivid::HumanFacePickSurface nextPick;
            if(binding.face() && !binding.face()->meshes.empty())
                nextPick=vivid::humanFacePickSurface(work,*binding.face());
            // The previous frame may still read this buffer on the GPU.
            if(!device.waitForResourceIdle())device.waitIdle();
            device.updateBuffer(model_->vb,work.vertices.data(),work.vertices.size()*sizeof(render::ModelVertex));
            model_->boundsMin=work.boundsMin;model_->boundsMax=work.boundsMax;
            model_->markGeometryChanged();
            renderer.invalidateModelCachesFor(model_);
            mouth_.bind(work,portraitMotion_.node());
#if NEMI_VIVID_AGE
            jaw_.pose(work.vertices);
            resetDrops();
#endif
            lids_=std::move(nextLids);
            pickSurface_=std::move(nextPick);
            appliedFace_=face;
        }
        if(lookChanged) {
#if NEMI_VIVID_AGE
            if(original || !appearance || appearance->get("skin.wetness")*(1-appearance->get("portrait.frost"))<=.06f)
                resetDrops();
#endif
            model_->materials=pristine_->materials;
            if(appearance)vivid::applyHumanAppearance(*model_,*appearance);
            if(shape && binding.face() && shape->isPortraitLibrary())
                vivid::syncHumanHairFringes(model_->materials,vivid::HairCardLayout::FittedQuarterAtlas);
            model_->markMaterialChanged();
            renderer.invalidateModelCachesFor(model_);
            appliedLook_=look;
        }
        return true;
    } catch(const std::exception&) {
        return false; // fall back to the transactional full re-import
    }
}

#if NEMI_VIVID_AGE
void StudioFacialGpuPreview::resetDrops(){
    departures_.clear();
    if(drops_)drops_->clear();
}

bool StudioFacialGpuPreview::submitDrops(render::Renderer3D& renderer,float dt,std::string& error){
    if(headNode_<0 || size_t(headNode_)>=nodeWorld_.size())return true;
    if(departures_.empty() && !drops_)return true;
    auto& device=*gpuLease_.device();
    if(!drops_){
        auto world=std::make_unique<fx::ParticleSystem>();
        world->setGpuDeviceLease(gpuLease_);
        world->setParticleBudgets({32,32,32});
        if(!world->init(&device) || (dropEffect_=world->define("vivid-jaw",vivid::fallingDrop()))<0){
            error="Portrait drops unavailable: "+world->lastError();
            return false;
        }
        drops_=std::move(world);
    }
    // Only the release point follows the animated head. Already airborne
    // particles remain in metres in the portrait's unscaled model space.
    drops_->setViewSpace(&drawWorld_);
    drops_->setView(renderer.camera(),renderer.viewProj(),device.framebufferWidth(),device.framebufferHeight());
    for(const auto& release:departures_)
        if(const auto point=jaw_.origin(release))
            drops_->play(dropEffect_,nodeWorld_[headNode_].transformPoint(*point),{0,-1,.1f});
    if(dt>0)drops_->update(dt);
    if(drops_->stats().particles>0){
        renderer.drawCustom([this](gfx::Device&){
            drops_->render({});
            static const bool timings=std::getenv("NEMI_VIVID_TIMINGS")!=nullptr;
            if(timings && drops_->stats().drawn>0)
                std::fprintf(stderr,"[vivid-drips] drawn=%d\n",drops_->stats().drawn);
        });
    }
    return true;
}
#endif

bool StudioFacialGpuPreview::submit(
        render::Renderer3D& renderer,
        const StudioFacialPreviewBinding& binding,
        float dt,std::string& error) {
    error.clear();
    if(!gpuLease_.device() ||
       !gpuLease_.validFor(*gpuLease_.device())) {
        error="Facial GPU submission outside current device epoch";
        return false;
    }
    if(!ready() || !showsCharacter(binding)) {
        error="Facial render has no matching GPU Model generation";
        return false;
    }
    if(!provider_ || provider_->resources().activeModelReaders()==0) {
        error="Facial render requires a frame Model read lease";
        return false;
    }
    for(const auto& [name,value]:binding.scalars())
        if(!facial_.scalar(name,value)) {
            error="Invalid scalar facial input: "+name;
            return false;
        }
    for(const auto& [name,value]:binding.vectors())
        if(!facial_.vector(name,
                render::float3{value[0],value[1],value[2]})) {
            error="Invalid IK vector input: "+name;
            return false;
        }
    const float frameDt=std::clamp(dt,0.f,0.1f);
    const auto& animation=binding.previewAnimation;
    int requestedClip=previewClipBase_+animation.poseIndex()*2+(animation.faceIdle?1:0);
    if(!animation.clip.empty())
        for(size_t i=0;i<model_->clips.size();++i)if(model_->clips[i].name==animation.clip){requestedClip=int(i);break;}
    const bool clipChanged=activePreviewClip_!=requestedClip;
    if(clipChanged) {
        vivid::playHumanPreview(animator_,requestedClip,animation.playing);
        activePreviewClip_=requestedClip;
        actorHair_.bind(*model_);
    }
    animator_.setSpeed(0,animation.speed);
    animator_.update(animation.playing?frameDt:0.f);
    animator_.evaluate(pose_); // one parent writer, bind/clip pose once
    if(!appearanceOnly_ && !facial_.apply(*model_,pose_,frameDt,error))
        return false; // FacialControlRig is transactional on failure
    const auto& expression=expressionTransition_.sample(animation,frameDt);
    (void)vivid::applyHumanPreviewExpression(*model_,pose_,expression);
    if(!binding.creatorMode())vivid::applyMetaHumanRig(metaRig_,*model_,pose_);
    render::worldMatrices(*model_,pose_,nodeWorld_);
    if(binding.creatorMode() && !creatorRig_.edits().empty()) {
        // Presentation-only rig correction overlay (Creator section 8).
        std::vector<render::mat4> corrected(nodeWorld_.size());
        if(!creatorRig_.apply(*model_,nodeWorld_,corrected)) {
            error="Human Creator rig correction rejected (unknown node or singular pose)";
            return false;
        }
        nodeWorld_=std::move(corrected);
    }
    if(binding.appearance()) {
        try {vivid::applyHumanBody(*model_,*binding.appearance(),nodeWorld_);}
        catch(const std::exception& ex){error=ex.what();return false;}
    }
    const float wind=binding.appearance() && !binding.compareOriginal()?binding.appearance()->get("portrait.wind"):0.f;
    if(!actorHair_.apply(nodeWorld_,clipChanged?1.f/60.f:animation.playing?std::min(frameDt,.05f):0.f,{wind,0,0})) {
        error="Invalid animated hair guides or shoulder pose";
        return false;
    }
    render::ModelDraw draw;
    draw.model=model_;
    // Generated face idle uses the same clock as standard eyeBlink
    // channels. The compare view and imported animation own their poses.
    if(!binding.compareOriginal()){
        const auto wet=binding.appearance()?binding.appearance()->get("skin.wetness")*
            (1.f-binding.appearance()->get("portrait.frost")):0.f;
        const bool overlay=animation.faceIdle && animation.clip.empty()
            ? lids_.apply(pose_,vivid::humanIdleBlink(animator_.time(0)),wet)
            : lids_.applyLashes(pose_,wet);
        const float frost=binding.appearance()?binding.appearance()->get("portrait.frost"):0.f;
        if(!portraitHair_.step(wind,wet,frost,animation.playing?frameDt:0.f)){
            error="Invalid portrait wind response";
            return false;
        }
        portraitHair_.apply(pose_,lids_);
        portraitMotion_.apply(pose_,expression,lids_,wet,animation.clip.empty());
        static const bool traceMotion=std::getenv("NEMI_VIVID_MOTION_TRACE")!=nullptr;
        if(traceMotion && portraitMotion_.available()) {
            const auto* w=pose_[portraitMotion_.node()].w;
            const auto& id=animation.expression;
            const auto closure=lids_.closure(pose_);
            if((id=="smile" && w[0]>.3f && closure>.12f) ||
               (id=="surprise" && w[1]>.3f && w[2]>.17f && closure<-.06f) ||
               (id=="idle" && w[0]==0 && w[1]==0 && w[2]==0))
                std::fprintf(stderr,"[vivid-motion] %s ready\n",id.c_str());
        }
        if(overlay || portraitHair_.available())draw.flags|=render::kDrawKeepMorphPipeline;
    }
    draw.pose=&pose_;
    const float runoffDt=animation.playing?frameDt:0.f;
    std::vector<vivid::FaceDeparture>* releases=nullptr;
#if NEMI_VIVID_AGE
    departures_.clear();
    if(headNode_>=0)releases=&departures_;
#endif
    if(!binding.compareOriginal() && binding.appearance())
        draw.materials=mouth_.overrideFor(*model_,pose_,*binding.appearance(),&expression,runoffDt,nullptr,nullptr,releases);
    draw.nodeWorld=&nodeWorld_;
    draw.world=portraitTransform(*model_);
    drawWorld_=draw.world;framed_=true;
#if NEMI_VIVID_AGE
    if(!binding.compareOriginal() && binding.appearance() && !submitDrops(renderer,runoffDt,error))return false;
#endif
    renderer.drawModel(draw); // same native Renderer3D, no fake browser face
    if(binding.creatorMode() && hair_) {
        // Groom cards are authored in head space at bind pose; drawn with
        // the head's framing. Follow-the-scalp simulation stays in
        // tools/vivid-creator (dynamic stream), not in this static preview.
        render::ModelDraw hairDraw;
        hairDraw.model=hair_;
        hairDraw.world=draw.world;
        renderer.drawModel(hairDraw);
    }
    return true;
}


Json StudioFacialGpuPreview::alignMakeup(const StudioFacialPreviewBinding& binding) const {
    if(!pristine_ || !binding.face() || binding.face()->meshes.empty())
        throw std::runtime_error("Покажите персонажа и выберите меши лица (Лицо → Пропорции и импорт)");
    std::vector<std::string> skin;
    if(binding.appearance())for(const auto& [name,role]:binding.appearance()->materials)if(role=="skin")skin.push_back(name);
    const auto& face=*binding.face();
    auto at=[&](float x,float y){float u=0,v=0;
        if(!vivid::humanFaceUvAt(*pristine_,face,skin,x,y,u,v))throw std::runtime_error("На лице не найдена кожа — назначьте материалу роль «skin»");
        return std::array<float,2>{u,v};};
    auto clamp=[](float x,float lo,float hi){return std::clamp(std::isfinite(x)?x:lo,lo,hi);};
    const auto c=at(.5f,.5f),lips=at(.5f,.27f),lipL=at(.43f,.27f),lipR=at(.57f,.27f),lipT=at(.5f,.31f),lipB=at(.5f,.23f);
    const auto cheek=at(.3f,.45f),cheekOut=at(.22f,.45f),lid=at(.36f,.62f),lidL=at(.30f,.62f),lidR=at(.42f,.62f),lidT=at(.36f,.65f),lidB=at(.36f,.59f);
    const auto chin=at(.5f,.14f),chinTop=at(.5f,.30f);
    auto r=Json::object();
    auto set=[&](const char* k,float v,float lo,float hi){r.set(k,Json::number(double(clamp(v,lo,hi)),4));};
    set("makeup.faceU",c[0],0,1);
    set("makeup.lipV",lips[1],0,1);set("makeup.lipW",std::fabs(lipR[0]-lipL[0])*.6f,.005f,.3f);set("makeup.lipH",std::fabs(lipT[1]-lipB[1])*.55f,.005f,.2f);
    set("makeup.blushOffset",std::fabs(cheek[0]-c[0]),0,.4f);set("makeup.blushV",cheek[1],0,1);
    set("makeup.blushSize",std::hypot(cheek[0]-cheekOut[0],cheek[1]-cheekOut[1])*1.1f,.005f,.3f);
    set("makeup.shadowOffset",std::fabs(lid[0]-c[0]),0,.4f);set("makeup.shadowV",lid[1],0,1);
    set("makeup.shadowW",std::fabs(lidR[0]-lidL[0])*.6f,.005f,.2f);set("makeup.shadowH",std::fabs(lidT[1]-lidB[1])*.6f,.005f,.2f);
    set("makeup.stubbleV",(chin[1]+chinTop[1])*.5f,0,1);set("makeup.stubbleSize",std::fabs(chinTop[1]-chin[1])*.8f,.01f,.4f);
    return r;
}
} // namespace nemi::studio
