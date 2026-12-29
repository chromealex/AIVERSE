// SpectraFX preview owned solely by the Studio Scene render thread.
// Native gfx::Device & SpectraGraphRuntime perform the actual simulation and
// depth-tested draw. Browser only sends bounded authoring/control requests.
// No ImGui, no game/ECS mutation and no second GPU device.
#pragma once
#include "StudioSpectraTransferLease.h"
#include "StudioSpectraIdentity.h"
#include "apps/editor/fledge/ResourceRepair.h"
#include "engine/fx/SpectraGraphRuntime.h"
#include "engine/fx/SpectraCheckpointTimelineFile.h"
#include "engine/fx/SpectraFX.h"
#include "engine/fx/SpectraSceneVolumetricParticles.h"
#include "engine/render/Prisma.h"
#include "engine/render/TextureCache.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <utility>
#include <string>
#include <vector>

namespace nemi::studio {

class StudioSpectraPreview final {
public:
    static constexpr uint32_t kMaxTicks=3600;
    static constexpr uint32_t kSeekTicksPerFrame=8;
    static constexpr float kStep=1.f/60.f;
    void setTextureBases(std::string projectBase,std::string engineAssetsBase){
        projectTextureBase_=std::move(projectBase);
        engineTextureBase_=std::move(engineAssetsBase);
    }

    // Render-thread command. Graph loads happen BETWEEN frames so retiring
    // GPU resources can settle before the new backend allocates. Commands
    // never run inside an active render/compute pass.
    Json command(gfx::Device& device,const Json& input,const fx::SdfResourceReader& sdfReader={}) {
        const std::string action=input.getStr("action","status");
        const auto now=std::chrono::steady_clock::now();
        importLease_.expire(now,fileImportPending_);
        exportLease_.expire(now);
        if(replayPending()&&now-replayStarted_>=std::chrono::seconds(30)){
            cancelReplay();
            error_="Replay restore timed out";
        }
        if(action=="status")return status();
        if((volumeGrid_||functionalVolume_)&&(action.rfind("checkpoint",0)==0||action.rfind("replay",0)==0))
            return transferStatus("Volume checkpoints and Replay are not supported yet");
        if(action=="replayCancel"){
            if(!replayPending())return transferStatus("No pending replay restore");
            cancelReplay();error_.clear();return status();
        }
        if(replayPending()&&action!="stop")
            return transferStatus("Replay restore pending; cancel or wait");
        const auto transferId=input["transferId"].integer(-1);
        if(action=="checkpointFileCancel"){
            if(transferId>0&&uint64_t(transferId)==importLease_.id){importLease_.reset();fileImportPending_=false;}
            else if(transferId>0&&uint64_t(transferId)==exportLease_.id){exportLease_.reset();}
            else return transferStatus("Unknown transfer ID");
            return transferStatus();
        }
        if(action=="checkpointFileRead"){
            if(transferId<=0||uint64_t(transferId)!=exportLease_.id)return transferStatus("Stale export transfer ID");
            const auto offset=input["offset"].integer(-1);
            if(offset<0||uint64_t(offset)>=exportLease_.bytes.size())return transferStatus("Invalid checkpoint offset");
            exportLease_.touched=now;
            const size_t end=std::min(exportLease_.bytes.size(),size_t(offset)+size_t(32768));
            const auto chunk=fledge::bytesToHex({reinterpret_cast<const char*>(exportLease_.bytes.data())+offset,end-size_t(offset)});
            Json out=transferStatus();out.set("fileChunk",Json::string(chunk));out.set("fileSize",Json::number(int64_t(exportLease_.bytes.size())));return out;
        }
        if(action=="checkpointFileBegin"){
            if(!ready_||playing_||checkpointRequest_||rollbackId_||fileImportPending_)return transferStatus("Checkpoint requires settled paused preview");
            if(importLease_.id)return transferStatus("Import transfer already active");
            if(exportLease_.id)return transferStatus("Export transfer active");
            importLease_.bytes.clear();importLease_.id=nextSpectraIdentity();importLease_.touched=now;
            Json out=transferStatus();out.set("transferId",Json::number(int64_t(importLease_.id)));return out;
        }
        if(action=="checkpointFileAppend"){
            if(fileImportPending_||transferId<=0||uint64_t(transferId)!=importLease_.id)return transferStatus("Stale or pending import transfer");
            const auto chunk=input.getStr("chunk");
            if(chunk.empty()||chunk.size()>65536||chunk.size()%2||importLease_.bytes.size()+chunk.size()/2>spectra::kRestoreCheckpointMaxBytes+sizeof(spectra::TimelineCheckpointHeader))return transferStatus("Invalid checkpoint chunk size");
            if(input["offset"].integer(-1)!=int64_t(importLease_.bytes.size()))return transferStatus("Checkpoint chunk offset mismatch");
            std::string decoded;
            try{decoded=fledge::hexToBytes(chunk);}catch(const std::runtime_error&){return transferStatus("Invalid checkpoint hex");}
            importLease_.touched=now;
            importLease_.bytes.insert(importLease_.bytes.end(),decoded.begin(),decoded.end());return transferStatus();
        }
        if(action=="checkpointFileExport"){
            if(exportLease_.id)return transferStatus("Export transfer already active");
            if(importLease_.id)return transferStatus("Import transfer active");
            if(!exportTimelineCheckpoint(exportLease_.bytes))return transferStatus("Save a fresh paused checkpoint first");
            exportLease_.id=nextSpectraIdentity();exportLease_.touched=now;
            Json out=transferStatus();out.set("transferId",Json::number(int64_t(exportLease_.id)));out.set("fileSize",Json::number(int64_t(exportLease_.bytes.size())));return out;
        }
        if(action=="checkpointFileImport"){
            if(transferId<=0||uint64_t(transferId)!=importLease_.id)return transferStatus("Stale import transfer ID");
            if(importLease_.bytes.empty()||fileImportPending_||checkpointRequest_||rollbackId_||playing_)return transferStatus("Import requires paused preview and uploaded bytes");
            fileImportPending_=true;return transferStatus();
        }
        if(action=="checkpointCancel"){
            checkpointRequest_=false;rollbackId_=0;checkpointWaitFrames_=0;fileImportPending_=false;importLease_.reset();
            error_.clear();return status();
        }
        if((checkpointRequest_||rollbackId_||fileImportPending_||importLease_.id)&&action!="stop")
            return transferStatus("Checkpoint operation pending; cancel or wait");

        if(action=="playback") {
            // Preview-only playback settings: no graph file or gameplay
            // simulation writes. Apply even before the first graph is loaded.
            if(!input["speed"].isNumber()||
               input["loop"].type()!=Json::Type::Bool)
                return errorStatus("Playback needs numeric speed and boolean loop");
            const double speed=input["speed"].toDouble();
            if(!std::isfinite(speed) || (speed!=0.25 && speed!=0.5 &&
                speed!=1.0 && speed!=2.0 && speed!=4.0))
                return errorStatus("Playback speed must be 0.25, 0.5, 1, 2 or 4");
            speed_=float(speed);
            loop_=input.getBool("loop");
            phase_=0;
            error_.clear();
            return status();
        }
        if(action=="stop") {
            stop(device);
            return status();
        }
        if(action=="load") {
            if(!input["graph"].isObject() ||
               input["graph"].getInt("version")!=2)
                return transferStatus("Preview requires a version-2 SpectraFX graph");
            const Json graph=input["graph"];
            const std::string authored=graph.dump(-1);
            if(authored.size()>512u*1024u)
                return transferStatus("Preview graph exceeds 512 KiB");
            // Candidate validation and initialization use the same immutable
            // dependency bytes, even if the source file changes mid-command.
            std::map<std::string,std::string> sdfSnapshot;
            fx::SdfResourceReader snapshotReader;
            if(sdfReader)snapshotReader=[&](const std::string& path,std::string& bytes){
                const auto it=sdfSnapshot.find(path);
                if(it!=sdfSnapshot.end()){bytes=it->second;return true;}
                if(!sdfReader(path,bytes)||bytes.size()>fx::kSdfBinaryMaxBytes)return false;
                sdfSnapshot.emplace(path,bytes);return true;
            };
            spectra::volume::PresentationGraph checked;
            std::vector<std::string> errors;
            if(!spectra::volume::compilePresentationGraph(graph,Json::object(),checked,errors,snapshotReader))
                return transferStatus(errors.empty()?"SpectraFX graph validation failed":errors.front());
            // A pure functional field is time-addressable. Swap only the
            // validated definition, preserving the existing renderer and clock.
            if(input.has("preserveTime")&&input["preserveTime"].type()!=Json::Type::Bool)
                return transferStatus("preserveTime must be boolean");
            if(input.getBool("preserveTime")&&ready_&&functionalVolume_&&checked.functionalVolume&&
               input.getBool("gpuBirthRandom",false)==authoredGpuBirthRandom_&&input.getBool("gpuOwnedAllocation",false)==authoredGpuOwnedAllocation_&&
               (!input.has("gpuOwnedAllocation")||input["gpuOwnedAllocation"].type()==Json::Type::Bool)){
                if(withoutFunctional(authoredGraph_)==withoutFunctional(graph)){
                    if(!spectra::volume::supportsVolumeRender(device))return transferStatus("Native GPU functional volume HDR unavailable");
                    functionalVolume_=std::make_unique<spectra::functional::SceneFunctionalAsset>(checked.functionalAsset);
                    authoredGraph_=graph;volumeRendered_=false;generation_=nextSpectraIdentity();error_.clear();
                    return status();
                }
            }
            // Allocate a candidate while the last-known-good instance remains
            // intact. The render owner is between frames, with no open pass.
            device.waitForResourceIdle();
            auto candidate=std::make_unique<spectra::GraphRuntime>();
            spectra::GraphRuntimeOptions opts;
            opts.capacity=1024;
            opts.sdfReader=snapshotReader;
            if(input.has("gpuOwnedAllocation")&&input["gpuOwnedAllocation"].type()!=Json::Type::Bool)
                return transferStatus("gpuOwnedAllocation must be boolean");
            opts.gpuOwnedAllocation=input.getBool("gpuOwnedAllocation",false);
            opts.gpuIndirect=opts.gpuOwnedAllocation;
            opts.gpuBirthRandom=input.getBool("gpuBirthRandom",false);
            opts.gpuMaterial=opts.gpuBirthRandom;
            opts.gpuProgram=true; // strict GPU VM eligibility, CPU twin otherwise
            if(checked.particles){
                textures_.init(device);
                opts.textureLoader=[this](const std::string& name,fx::FxTexture& out){
                    if(name.empty()||name.size()>512||name.find('\\')!=std::string::npos||
                       name.find(':')!=std::string::npos||name.front()=='/')return false;
                    const std::filesystem::path path(name);
                    for(const auto& part:path)if(part.empty()||part=="."||part=="..")return false;
                    const auto ext=path.extension().string();
                    if(ext!=".png"&&ext!=".jpg"&&ext!=".jpeg"&&ext!=".tga")return false;
                    const bool engine=name.rfind("engine/",0)==0;
                    const std::string& base=engine?engineTextureBase_:projectTextureBase_;
                    if(base.empty())return false;
                    const std::string relative=engine?name.substr(7):name;
                    std::filesystem::path file(base);std::error_code ec;
                    for(const auto& part:std::filesystem::path(relative)){
                        file/=part;
                        const auto status=std::filesystem::symlink_status(file,ec);
                        if(ec||std::filesystem::is_symlink(status))return false;
                    }
                    if(!std::filesystem::is_regular_file(file,ec)||ec)return false;
                    auto tex=textures_.resolve(relative,false,base);
                    if(!tex.valid())return false;
                    out={tex.tex,tex.u0,tex.v0,tex.u1,tex.v1};return true;
                };
            }
            opts.preference=(checked.coupling.active()||checked.particleMaterial.enabled)?spectra::ComputePreference::RequireGpu:spectra::ComputePreference::Automatic;
            if(checked.particles&&!candidate->initGraph(&device,checked.particleGraph,Json::object(),opts)) {
                const std::string reason=candidate->reason().empty()?
                    "SpectraFX preview backend unavailable":candidate->reason();
                device.waitForResourceIdle();
                candidate.reset();
                return transferStatus(reason);
            }
            std::unique_ptr<spectra::functional::SceneFunctionalAsset> candidateFunctional;
            if(checked.functionalVolume){
                if(!spectra::volume::supportsVolumeRender(device))return transferStatus("Native GPU functional volume HDR unavailable");
                candidateFunctional=std::make_unique<spectra::functional::SceneFunctionalAsset>(checked.functionalAsset);
            }
            std::unique_ptr<spectra::volume::VolumeInstance> candidateVolume;
            if(checked.volume){
                if(!spectra::volume::supportsVolumeRender(device))return transferStatus("Native GPU volume HDR unavailable");
                candidateVolume=std::make_unique<spectra::volume::VolumeInstance>();
                if(!candidateVolume->init(device,checked.volumeAsset,{},snapshotReader))
                    return transferStatus(candidateVolume->error());
            }
            // Commit only after initialization succeeded. Both instances use
            // this same device; retire the old resources before resuming frames.
            device.waitForResourceIdle();
            runtime_.swap(candidate);
            candidate.reset();
            volumeGrid_=std::move(candidateVolume);
            functionalRenderer_.shutdown();functionalVolume_=std::move(candidateFunctional);functionalCleared_=false;
            depthTarget_.clear();
            volumetricParticleMaterial_=checked.particleMaterial.enabled;
            volumetricParticleDepth_=checked.particleMaterial.enabled&&checked.particleMaterial.depthAware;
            coupling_=checked.coupling;
            hasParticles_=checked.particles;volumeRendered_=false;
            authoredGraph_=graph;
            authoredGpuBirthRandom_=opts.gpuBirthRandom;
            authoredGpuOwnedAllocation_=opts.gpuOwnedAllocation;
            checkpointTicks_.clear();checkpointRequest_=false;rollbackId_=0;
            checkpointWaitFrames_=0;fileImportPending_=false;importLease_.reset();exportLease_.reset();
            ready_=true;
            replayPrepared_=false;
            playing_=false;
            pendingRestart_=true;restartBurstPending_=hasParticles_;
            phase_=0;
            pendingClear_=false;
            burstsPending_=0;
            triggeredBursts_=0;
            timeTicks_=0;
            targetTicks_=0;
            stepsPending_=0;
            requestedParameters_.clear();
            hasPendingGpuAllocationSeed_=false;
            gpuSeedFailed_=false;gpuSeedRetryCount_=0;
            backend_=runtime_->gpuActive()?(runtime_->backend()==spectra::ComputeBackend::Vulkan?"Vulkan GPU":"Metal GPU"):"CPU (full effect)";
            if(volumeGrid_)backend_=std::string(device.info().backend==gfx::Backend::Vulkan?"Vulkan":"Metal")+(functionalVolume_?" GPU gas + functional": " GPU volume")+(hasParticles_?" + particles":"");
            else if(functionalVolume_)backend_=std::string(device.info().backend==gfx::Backend::Vulkan?"Vulkan":"Metal")+" GPU functional volume"+(hasParticles_?" + particles":"");
            else if(checked.particleMaterial.enabled)backend_+=" volumetric particles";
            error_.clear();
            generation_=nextSpectraIdentity();
            return status();
        }
        if(!ready_)return errorStatus("Load a valid graph before preview playback");
        if(action=="checkpointSave"||action=="checkpointRestore") {
            if(!runtime_->gpuActive()||playing_||pendingRestart_||restartBurstPending_||
               pendingClear_||hasPendingGpuAllocationSeed_||burstsPending_||stepsPending_||
               targetTicks_!=timeTicks_||!requestedParameters_.empty()||checkpointRequest_||rollbackId_)
                return errorStatus("Checkpoint operation requires settled paused Metal preview");
            if(action=="checkpointSave"){checkpointRequest_=true;checkpointWaitFrames_=0;}
            else {
                const auto id=input["checkpointId"].integer(-1);
                if(id<=0||!checkpointTicks_.count(uint64_t(id)))return errorStatus("Unknown checkpoint ID");
                rollbackId_=uint64_t(id);
            }
            error_.clear();replayPrepared_=false;return status();
        }
        if(action=="replayPrepare") {
            // Optional playback settings are part of the same native restore.
            const bool hasPlayback=input.has("speed")||input.has("loop");
            const double replaySpeed=input["speed"].toDouble();
            if(hasPlayback&&(!input["speed"].isNumber()||input["loop"].type()!=Json::Type::Bool||
                (replaySpeed!=0.25&&replaySpeed!=0.5&&replaySpeed!=1.0&&replaySpeed!=2.0&&replaySpeed!=4.0)))
                return transferStatus("Invalid replay playback settings");
            // Validate every input before changing live preview state.
            if(!input["tick"].isNumber() ||
               input["tick"].numberLiteral().find_first_of(".eE-")!=std::string::npos ||
               input["tick"].integer(-1)<0 || input["tick"].integer(-1)>kMaxTicks)
                return transferStatus("Replay tick must be an integer in 0..3600");
            if(!input["parameters"].isObject() || input["parameters"].size()>8)
                return transferStatus("Replay parameters must be an object with at most 8 scalars");
            std::map<std::string,float> validated;
            for(const auto& [name,value]:input["parameters"].members()) {
                const auto it=runtime_->instanceParameters().find(name);
                if(it==runtime_->instanceParameters().end() || !value.isNumber())
                    return transferStatus("Unknown replay parameter: "+name);
                const double n=value.toDouble();
                if(!std::isfinite(n)||n<it->second.minimum||n>it->second.maximum)
                    return transferStatus("Replay parameter outside authored range: "+name);
                validated[name]=float(n);
            }
            if(!input["gpuShaderSeed"].isNull() && (!input["seed"].isNull()||!input["gpuAllocationSeed"].isNull()))
                return transferStatus("GPU shader seed must be requested independently");
            if(!input["seed"].isNull() && !input["gpuAllocationSeed"].isNull())
                return transferStatus("CPU seed and GPU allocation seed cannot be combined");
            if(!input["seed"].isNull()) {
                const Json& seed=input["seed"];
                if(!seed.isNumber() || seed.numberLiteral().find_first_of(".eE-")!=std::string::npos ||
                   seed.integer(-1)<0 || seed.integer(-1)>2147483647)
                    return transferStatus("Replay seed must be integer 0..2147483647");
                if(runtime_->backend()!=spectra::ComputeBackend::Cpu)
                    return transferStatus("Seeded replay currently requires CPU backend");
                if(!runtime_->resetDeterministicSeed(uint32_t(seed.integer())))
                    return transferStatus(runtime_->reason());
            }
            if(!input["gpuShaderSeed"].isNull()) {
                const Json& seed=input["gpuShaderSeed"];
                if(!seed.isNumber()||seed.numberLiteral().find_first_of(".eE-")!=std::string::npos||seed.integer(-1)<0||seed.integer(-1)>4294967295LL)
                    return transferStatus("GPU shader seed must be uint32");
                if(!runtime_->gpuActive())return transferStatus("GPU shader seed requires an active GPU backend");
                pendingGpuAllocationSeed_=uint32_t(seed.integer());
                pendingShaderSeedMode_=true;hasPendingGpuAllocationSeed_=true;
                gpuSeedRetryCount_=0;gpuSeedFailed_=false;
            }
            if(!input["gpuAllocationSeed"].isNull()) {
                const Json& seed=input["gpuAllocationSeed"];
                if(!seed.isNumber() || seed.numberLiteral().find_first_of(".eE-")!=std::string::npos ||
                   seed.integer(-1)<0 || seed.integer(-1)>2147483647)
                    return transferStatus("GPU allocation seed must be integer 0..2147483647");
                if(!runtime_->gpuActive())
                    return transferStatus("GPU allocation seed requires an active GPU backend");
                if(runtime_->gpuStats().gpuOwnedAllocation)
                    return transferStatus("GPU-owned slot order is nondeterministic; use GPU shader seed instead");
                pendingShaderSeedMode_=false;
                pendingGpuAllocationSeed_=uint32_t(seed.integer());
                gpuSeedRetryCount_=0;
                gpuSeedFailed_=false;
                hasPendingGpuAllocationSeed_=true;
            }
            playing_=false;phase_=0;pendingRestart_=true;restartBurstPending_=true;
            pendingClear_=false;burstsPending_=0;triggeredBursts_=0;
            stepsPending_=0;timeTicks_=0;
            targetTicks_=uint32_t(input["tick"].integer());
            requestedParameters_=std::move(validated);
            if(hasPlayback){speed_=float(replaySpeed);loop_=input.getBool("loop");}
            replayPrepared_=true;
            replayStarted_=now;
            error_.clear();
            return status();
        }
        if(action=="burst") {
            if(!hasParticles_&&(!volumeGrid_||!volumeGrid_->hasImpulse()))return transferStatus("No impulse source or particle branch");
            const auto& raw=input["count"];
            if(!raw.isNull() &&
               (!raw.isNumber() || raw.numberLiteral().find_first_of(".eE-")!=std::string::npos ||
                raw.integer(0)<1 || raw.integer(0)>8))
                return errorStatus("Burst count must be an integer from 1 to 8");
            const auto requested=uint32_t(raw.isNull()?1:raw.integer());
            if(volumeGrid_&&volumeGrid_->hasImpulse()&&requested!=1)return transferStatus("Volume impulse count must be one");
            if(volumeGrid_&&volumeGrid_->hasImpulse()&&burstsPending_)return transferStatus("Volume impulse already pending");
            if(burstsPending_+requested>32)
                return errorStatus("SpectraFX preview burst queue is full");
            burstsPending_+=requested;
            if(volumeGrid_&&volumeGrid_->hasImpulse()&&!playing_&&timeTicks_<kMaxTicks){targetTicks_=timeTicks_;stepsPending_=1;}
            error_.clear();
            return status();
        }
        if(action=="clear") {
            // GPU pool reset happens next frame after beginFrame, not in an
            // arbitrary Studio IPC callback or an open graphics encoder.
            playing_=false;phase_=0;
            replayPrepared_=false;
            timeTicks_=targetTicks_=stepsPending_=0;
            burstsPending_=0;triggeredBursts_=0;
            pendingRestart_=false;restartBurstPending_=false;
            hasPendingGpuAllocationSeed_=false;
            gpuSeedFailed_=false;gpuSeedRetryCount_=0;
            pendingClear_=true;
            error_.clear();
            return status();
        }
        if(action=="play") {error_.clear();replayPrepared_=false;playing_=true;return status();}
        if(action=="pause") {
            playing_=false;targetTicks_=timeTicks_;stepsPending_=0;
            phase_=0;return status();
        }
        if(action=="restart") {
            replayPrepared_=false;
            error_.clear();
            playing_=input.getBool("play",false);
            pendingRestart_=true;restartBurstPending_=hasParticles_;timeTicks_=0;targetTicks_=0;stepsPending_=0;
            hasPendingGpuAllocationSeed_=false;
            gpuSeedFailed_=false;gpuSeedRetryCount_=0;
            phase_=0;
            pendingClear_=false;
            burstsPending_=0;triggeredBursts_=0;
            return status();
        }
        if(action=="step") {
            replayPrepared_=false;
            playing_=false;phase_=0;
            if(timeTicks_>=kMaxTicks)return errorStatus("Preview reached 60-second limit");
            // An explicit Step supersedes any earlier unfinished seek.
            error_.clear();
            targetTicks_=timeTicks_;
            stepsPending_=1;
            return status();
        }
        if(action=="seek") {
            if(!input["tick"].isNumber() ||
               input["tick"].numberLiteral().find_first_of(".eE-")!=std::string::npos ||
               input["tick"].integer(-1)<0 || input["tick"].integer(-1)>kMaxTicks)
                return errorStatus("Preview seek expects a tick in 0..3600");
            playing_=false;
            replayPrepared_=false;
            phase_=0;
            error_.clear();
            targetTicks_=uint32_t(input["tick"].integer());
            stepsPending_=0;
            if(targetTicks_<timeTicks_) {
                pendingRestart_=true;restartBurstPending_=hasParticles_;
                timeTicks_=0;
            }
            return status();
        }
        if(action=="parameter") {
            const auto name=input.getStr("name");
            const auto it=runtime_->instanceParameters().find(name);
            if(it==runtime_->instanceParameters().end() || !input["value"].isNumber())
                return errorStatus("Unknown preview parameter or missing numeric value");
            const double n=input["value"].toDouble();
            if(!std::isfinite(n) || n<it->second.minimum || n>it->second.maximum)
                return errorStatus("Preview parameter value outside authored range");
            requestedParameters_[name]=float(n);
            error_.clear();
            return status();
        }
        return errorStatus("Unknown SpectraFX preview action");
    }

    // Called once INSIDE the native Scene frame, after gfx::beginFrame and
    // before Renderer3D begins scene passes. Even paused views update their
    // camera-dependent draw uniforms, but never advance particle age.
    void prepare(const fx::SpectraFxView& view,render::float3 origin) {
        if(!ready_ || !view.valid())return;
        if(hasParticles_)runtime_->setView(view);
        volumeRendered_=false;
        if(fileImportPending_){fileImportPending_=false;auto bytes=std::move(importLease_.bytes);importLease_.reset();if(!importTimelineCheckpoint(bytes))error_="Checkpoint file restore rejected";return;}
        if(rollbackId_){
            const auto id=std::exchange(rollbackId_,uint64_t(0));
            if(!runtime_->restoreHistoricalGpuCheckpoint(id)){error_="GPU checkpoint restore rejected";return;}
            timeTicks_=targetTicks_=checkpointTicks_.at(id).first;
            triggeredBursts_=checkpointTicks_.at(id).second;
            phase_=0;error_.clear();
        }
        if(checkpointRequest_){
            if(++checkpointWaitFrames_>240){checkpointRequest_=false;error_="GPU checkpoint wait budget exceeded";return;}
            const auto state=runtime_->checkpointStatus();
            if(state.pending)return;
            if(state.restoreEligible&&runtime_->retainFreshGpuCheckpoint()){
                const auto ids=runtime_->historicalGpuCheckpointIds();
                checkpointTicks_[ids.back()]={timeTicks_,triggeredBursts_};
                for(auto it=checkpointTicks_.begin();it!=checkpointTicks_.end();){
                    if(std::find(ids.begin(),ids.end(),it->first)==ids.end())it=checkpointTicks_.erase(it);else ++it;
                }
                checkpointRequest_=false;error_.clear();
            }else if(!runtime_->requestGpuCheckpoint()){
                if(checkpointWaitFrames_>=240){checkpointRequest_=false;error_="GPU checkpoint request rejected after retry budget";}
            }
            return;
        }
        if(pendingClear_) {
            if(functionalVolume_)functionalCleared_=true;
            hasPendingGpuAllocationSeed_=false;
            if(volumeGrid_&&!volumeGrid_->clear(false)){playing_=false;error_=volumeGrid_->error();return;}
            if(hasParticles_)runtime_->clear();
            pendingClear_=false;
        }
        if(hasPendingGpuAllocationSeed_) {
            // GPU buffer reset is legal only within the render-owner frame.
            // Keep the request pending after failure for explicit retry.
            if(!(pendingShaderSeedMode_?runtime_->resetGpuShaderSeed(pendingGpuAllocationSeed_):runtime_->resetGpuAllocationSeed(pendingGpuAllocationSeed_))) {
                playing_=false;
                ++gpuSeedRetryCount_;
                error_=runtime_->reason().empty()?
                    "SpectraFX GPU allocation seed reset failed":runtime_->reason();
                if(gpuSeedRetryCount_>=kMaxGpuSeedRetries) {
                    hasPendingGpuAllocationSeed_=false;
                    gpuSeedFailed_=true;
                }
                return;
            }
            hasPendingGpuAllocationSeed_=false;
            gpuSeedRetryCount_=0;
            gpuSeedFailed_=false;
            error_.clear();
            pendingRestart_=false; // seeded reset already cleared the GPU pool
            timeTicks_=0;
        }
        if(pendingRestart_) {
            functionalCleared_=false;
            if(volumeGrid_&&!volumeGrid_->clear(true)){playing_=false;error_=volumeGrid_->error();return;}
            if(hasParticles_)runtime_->clear();
            timeTicks_=0;
            pendingRestart_=false;
        }
        // Apply replay uniforms BEFORE the initial native burst. Preserve
        // failed values for diagnosis/retry instead of silently dropping them.
        for(auto it=requestedParameters_.begin();it!=requestedParameters_.end();) {
            if(!runtime_->setNamedProgramParameter(it->first,it->second,true)) {
                playing_=false;
                error_=runtime_->reason().empty()?"SpectraFX replay parameter rejected":runtime_->reason();
                break;
            }
            it=requestedParameters_.erase(it);
        }
        if(!error_.empty())return;
        // Hybrid particle and gas branches share the same world origin.
        const auto particleOrigin=volumeGrid_?origin:origin+render::float3{0,1,0};
        if(restartBurstPending_) {
            if(!runtime_->burstAt(particleOrigin)) {
                playing_=false;
                error_=runtime_->reason().empty()?"SpectraFX preview burst rejected":runtime_->reason();
                return;
            }
            restartBurstPending_=false;
            ++triggeredBursts_;
        }
        if(!error_.empty())return;
        // Repeated one-shot triggers use the same validated emitter graph,
        // but create additional real particle bursts without recompilation.
        // The queue is bounded and consumed only inside the device frame.
        const uint32_t count=std::exchange(burstsPending_,0u);
        for(uint32_t i=0;i<count;++i) {
            if(volumeGrid_&&volumeGrid_->hasImpulse()&&!volumeGrid_->trigger()){playing_=false;error_="Volume impulse already queued; step first";return;}
            if(hasParticles_&&!runtime_->burstAt(particleOrigin)) {
                playing_=false;phase_=0;
                error_=runtime_->reason().empty()?
                    "SpectraFX one-shot burst rejected":runtime_->reason();
                return;
            }
            ++triggeredBursts_;
        }
        // Fixed 60 Hz physics regardless of UI speed: speed affects only
        // the number of entire simulation ticks executed per native frame.
        // A bounded accumulator supports 1/4 and 1/2 rate without dt drift.
        uint32_t playbackTicks=0;
        if(playing_) {
            phase_+=uint32_t(speed_*4.0f); // quarter-tick units
            playbackTicks=phase_/4;
            phase_%=4;
        }
        const uint32_t remaining=kMaxTicks-timeTicks_;
        const uint32_t requested=playing_?playbackTicks:
            targetTicks_>timeTicks_?
                std::min(kSeekTicksPerFrame,targetTicks_-timeTicks_):
                stepsPending_;
        const uint32_t ticks=std::min(remaining,requested);
        stepsPending_=0;
        for(uint32_t i=0;i<ticks;++i) {
            if(volumeGrid_&&!volumeGrid_->step()){playing_=false;phase_=0;error_=volumeGrid_->error();break;}
            if(hasParticles_&&!(coupling_.active()?runtime_->stepWithVolume(kStep,*volumeGrid_->grid(),coupling_.drag,coupling_.deposit):runtime_->step(kStep))) {
                playing_=false;phase_=0;
                ready_=bool(volumeGrid_)||runtime_->backend()==spectra::ComputeBackend::Cpu ||
                       runtime_->gpuActive();
                error_=runtime_->reason().empty()?
                    "SpectraFX preview simulation failed":runtime_->reason();
                break;
            }
            ++timeTicks_;if(functionalVolume_)functionalCleared_=false;
        }
        if(timeTicks_>=kMaxTicks) {
            if(playing_ && loop_ && error_.empty()) {
                // Reset at the next frame's safe simulation update point.
                // Never recursively call GPU clear() in an open pass.
                pendingRestart_=true;restartBurstPending_=hasParticles_;
                timeTicks_=targetTicks_=0;
                phase_=0;
            } else {
                playing_=false;phase_=0;
            }
        }
    }

    // Draw only inside the SAME still-open native Scene pass (before PRISMA
    // resolves that frame). No RHI work is ever submitted by the HTML UI.
    void draw(render::Renderer3D* renderer=nullptr) {
        if(ready_&&hasParticles_&&!volumetricParticleDepth_)runtime_->draw({},renderer);
    }
    bool active() const {return ready_;}
    bool volumeStageFloor(float& height)const{
        if(ready_&&functionalVolume_){height=functionalVolume_->definition.origin.y;return true;}
        if(!ready_||!volumeGrid_||!volumeGrid_->grid())return false;
        height=volumeGrid_->grid()->config().origin.y;
        return true;
    }
    bool hasVolume()const{return ready_&&(bool(volumeGrid_)||bool(functionalVolume_)||volumetricParticleMaterial_);}
    bool hasHdrContribution()const{return ready_&&(bool(volumeGrid_)||bool(functionalVolume_)||volumetricParticleDepth_);}
    void contributeVolume(render::Prisma& post){
        if(!hasHdrContribution())return;
        post.setSceneHdrContributor([this](gfx::Device& device,const render::PostFrame& frame,
            gfx::TextureHandle color,gfx::TextureHandle depth){return drawVolume(device,frame,color,depth);});
    }
    gfx::TextureHandle drawVolume(gfx::Device& device,const render::PostFrame& frame,gfx::TextureHandle color,gfx::TextureHandle depth){
        gfx::TextureHandle volume;
        if(volumeGrid_&&volumeGrid_->published()){
            volume=functionalVolume_&&!functionalCleared_?
                volumeGrid_->drawMixed(device,frame,color,depth,*functionalVolume_,float(timeTicks_)*kStep):
                volumeGrid_->draw(device,frame,color,depth);
            volumeRendered_=volume.valid()&&volume!=color;
            if(!volume.valid())error_=volumeGrid_->error();
        }
        if(functionalVolume_&&!volumeGrid_&&!functionalCleared_){
            const spectra::functional::BatchSource source{&functionalVolume_->definition,float(timeTicks_)*kStep,functionalVolume_->level,functionalVolume_->filtered};
            spectra::volume::RenderSettings settings;settings.steps=96;settings.shadowSteps=2;settings.adaptiveHotWeight=4;
            spectra::volume::Material material;material.extinction=3.8f;
            volume=functionalRenderer_.drawFunctionalBatch(device,&source,1,frame,color,depth,material,settings);
            volumeRendered_=volume.valid()&&volume!=color;
            if(!volume.valid())error_=functionalRenderer_.error();
        }
        if(!volumetricParticleDepth_)return volume;
        auto particles=depthTarget_.compose(device,frame,volume.valid()?volume:color,depth,
            [&](gfx::TextureHandle sampledDepth){return runtime_->drawWithVolumeDepth(sampledDepth);});
        if(!particles.valid())error_=runtime_->reason().empty()?depthTarget_.error():runtime_->reason();
        return particles.valid()?particles:volume;
    }
    bool needsFrame() const {
        return ready_ && (fileImportPending_ || checkpointRequest_ || rollbackId_ || playing_ || pendingRestart_ || hasPendingGpuAllocationSeed_ ||
                          restartBurstPending_ || pendingClear_ ||
                          burstsPending_>0 || targetTicks_>timeTicks_ || stepsPending_>0);
    }
    bool exportTimelineCheckpoint(std::vector<uint8_t>& out) const {
        if(volumeGrid_||functionalVolume_||!ready_||playing_||fileImportPending_||checkpointRequest_||rollbackId_||pendingRestart_||restartBurstPending_||
           pendingClear_||hasPendingGpuAllocationSeed_||burstsPending_||stepsPending_||
           targetTicks_!=timeTicks_||!requestedParameters_.empty())return false;
        std::vector<uint8_t> payload;
        return runtime_->exportRestoreCheckpoint(payload)&&spectra::encodeTimelineCheckpoint(payload,timeTicks_,triggeredBursts_,out);
    }
    // Render-owner frame only; callers must not invoke this inside a pass.
    bool importTimelineCheckpoint(const std::vector<uint8_t>& bytes) {
        if(volumeGrid_||functionalVolume_||!ready_||playing_||checkpointRequest_||rollbackId_||pendingRestart_||restartBurstPending_||
           pendingClear_||hasPendingGpuAllocationSeed_||burstsPending_||stepsPending_||
           targetTicks_!=timeTicks_||!requestedParameters_.empty())return false;
        uint32_t tick=0,bursts=0;std::vector<uint8_t> payload;
        if(!spectra::decodeTimelineCheckpoint(bytes,tick,bursts,payload)||!runtime_->importRestoreCheckpoint(payload))return false;
        timeTicks_=targetTicks_=tick;triggeredBursts_=bursts;phase_=0;replayPrepared_=false;error_.clear();return true;
    }
    const Json& authoredGraph() const {return authoredGraph_;}
    bool authoredGpuBirthRandom() const {return authoredGpuBirthRandom_;}
    bool authoredGpuOwnedAllocation() const {return authoredGpuOwnedAllocation_;}
    bool canBeginReplayTransaction() const {
        return !volumeGrid_&&!functionalVolume_&&!checkpointRequest_&&!rollbackId_&&!fileImportPending_&&!importLease_.id&&!exportLease_.id&&!replayPending();
    }
    uint32_t timeTicks() const {return timeTicks_;}
    bool replayReady() const {
        return replayPrepared_ && ready_ && error_.empty() &&
            !playing_ && !pendingRestart_ && !restartBurstPending_ &&
            !hasPendingGpuAllocationSeed_ && !pendingClear_ &&
            requestedParameters_.empty() && targetTicks_==timeTicks_;
    }
    bool replayPending() const {
        return replayPrepared_&&ready_&&!gpuSeedFailed_&&
            (error_.empty()||hasPendingGpuAllocationSeed_)&&!replayReady();
    }
    Json status() const {
        Json result=Json::object();
        result.set("ready",Json::fromBool(ready_));
        result.set("playing",Json::fromBool(playing_));
        result.set("backend",Json::string(backend_));
        result.set("tick",Json::number(int64_t(timeTicks_)));
        result.set("targetTick",Json::number(int64_t(targetTicks_)));
        result.set("timeSeconds",Json::number(double(timeTicks_)/60.0,3));
        result.set("speed",Json::number(double(speed_),2));
        result.set("loop",Json::fromBool(loop_));
        result.set("bursts",Json::number(int64_t(triggeredBursts_)));
        result.set("queuedBursts",Json::number(int64_t(burstsPending_)));
        result.set("clearing",Json::fromBool(pendingClear_));
        result.set("gpuSeedPending",Json::fromBool(hasPendingGpuAllocationSeed_));
        result.set("gpuSeedFailed",Json::fromBool(gpuSeedFailed_));
        result.set("gpuSeedRetries",Json::number(int64_t(gpuSeedRetryCount_)));
        result.set("replayReady",Json::fromBool(replayReady()));
        result.set("replayPending",Json::fromBool(replayPending()));
        Json checkpoints=Json::array();
        for(const auto& [id,clock]:checkpointTicks_){Json item=Json::object();item.set("id",Json::number(int64_t(id)));item.set("tick",Json::number(int64_t(clock.first)));checkpoints.push(std::move(item));}
        result.set("checkpoints",std::move(checkpoints));
        result.set("checkpointWaitFrames",Json::number(int64_t(checkpointWaitFrames_)));
        result.set("checkpointPending",Json::fromBool(checkpointRequest_||rollbackId_||fileImportPending_));
        result.set("generation",Json::number(int64_t(generation_)));
        result.set("error",Json::string(error_));
        result.set("gpu",Json::fromBool(ready_&&(runtime_->gpuActive()||bool(volumeGrid_)||bool(functionalVolume_))));
        result.set("volume",Json::fromBool(bool(volumeGrid_)||bool(functionalVolume_)));
        result.set("functionalVolume",Json::fromBool(bool(functionalVolume_)));
        result.set("functionalParts",Json::number(int64_t(functionalVolume_?functionalVolume_->definition.count:0)));
        if(functionalVolume_){
            spectra::functional::GpuProgram program;
            const bool packed=!functionalCleared_&&spectra::functional::compileGpuProgramContinuous(functionalVolume_->definition,float(timeTicks_)*kStep,functionalVolume_->level,program);
            result.set("functionalActiveParts",Json::number(int64_t(packed?program.count:0)));
            result.set("functionalMasks",Json::number(int64_t(functionalVolume_->definition.maskCount)));
            result.set("functionalLevel",Json::number(double(functionalVolume_->level),3));
            result.set("functionalPrimaryCap",Json::number(int64_t(volumeGrid_?volumeGrid_->renderSettings().steps:96)));
            result.set("functionalShadowCap",Json::number(int64_t(volumeGrid_?volumeGrid_->renderSettings().shadowSteps:2)));
        }
        result.set("volumeCoupling",Json::fromBool(coupling_.active()));
        result.set("hybrid",Json::fromBool((bool(volumeGrid_)||bool(functionalVolume_))&&hasParticles_));
        result.set("functionalGas",Json::fromBool(bool(volumeGrid_)&&bool(functionalVolume_)));
        result.set("volumeRendered",Json::fromBool(volumeRendered_));
        result.set("volumeImpulse",Json::fromBool(volumeGrid_&&volumeGrid_->hasImpulse()));
        result.set("volumeDimension",Json::number(int64_t(volumeGrid_?volumeGrid_->grid()->config().dimension:0)));
        result.set("volumeBytes",Json::number(int64_t(volumeGrid_?volumeGrid_->bytes():functionalRenderer_.allocatedBytes())));
        const auto gpu=ready_&&runtime_->gpuActive();
        const auto& stats=runtime_->gpuStats();
        result.set("alive",Json::number(int64_t(ready_?stats.alive:0)));
        result.set("gpuOwnedAllocationRequested",Json::fromBool(ready_&&authoredGpuOwnedAllocation_));
        result.set("gpuOwnedAllocation",Json::fromBool(gpu&&stats.gpuOwnedAllocation));
        result.set("aliveEstimated",Json::fromBool(gpu&&stats.gpuOwnedAllocation));
        result.set("gpuAllocatedCapacity",Json::number(int64_t(gpu?runtime_->gpuAllocatedCapacity():0)));
        result.set("gpuBytes",Json::number(int64_t(gpu?stats.gpuBytes:0)));
        result.set("gpuLiveCompactions",Json::number(int64_t(gpu?stats.gpuLiveCompactions:0)));
        result.set("gpuAllocationBudgetDenied",Json::number(int64_t(gpu?stats.gpuAllocationBudgetDenied:0)));
        if(ready_&&hasParticles_&&!runtime_->gpuActive()){
            const auto& particles=runtime_->cpuFallback().stats();
            result.set("particleAlive",Json::number(int64_t(particles.particles)));
            result.set("particleDrawn",Json::number(int64_t(particles.drawn)));
        }
        return result;
    }
    void stop(gfx::Device& device) {
        device.waitForResourceIdle();
        volumeGrid_.reset();functionalRenderer_.shutdown();functionalVolume_.reset();functionalCleared_=false;depthTarget_.clear();volumetricParticleDepth_=false;volumetricParticleMaterial_=false;
        coupling_={};hasParticles_=true;volumeRendered_=false;
        runtime_->shutdown();
        textures_.shutdown();
        authoredGraph_=Json::object();authoredGpuBirthRandom_=false;authoredGpuOwnedAllocation_=false;
        checkpointTicks_.clear();checkpointRequest_=false;rollbackId_=0;
        fileImportPending_=false;importLease_.reset();exportLease_.reset();
        checkpointWaitFrames_=0;hasPendingGpuAllocationSeed_=false;pendingShaderSeedMode_=false;
        gpuSeedFailed_=false;gpuSeedRetryCount_=0;replayPrepared_=false;restartBurstPending_=false;
        ready_=false;playing_=false;pendingRestart_=false;
        stepsPending_=timeTicks_=targetTicks_=phase_=0;
        pendingClear_=false;
        burstsPending_=triggeredBursts_=0;
        requestedParameters_.clear();
        backend_.clear();error_.clear();
        generation_=nextSpectraIdentity();
    }
private:
    // A checked graph without its functional field, which has no links: all that the runtime behind the preview was made from.
    static Json withoutFunctional(const Json& graph){
        std::string field;
        Json rest=graph,nodes=Json::array(),outputs=Json::array();
        for(const auto& n:graph["nodes"].items())
            if(n.getStr("type")=="FunctionalVolumeOutput")field=n.getStr("id");
            else nodes.push(n);
        for(const auto& o:graph["outputs"].items())if(o.str()!=field)outputs.push(o);
        rest.set("nodes",std::move(nodes));rest.set("outputs",std::move(outputs));
        return rest;
    }
    void cancelReplay() {
        replayPrepared_=false;playing_=false;phase_=0;
        hasPendingGpuAllocationSeed_=false;pendingShaderSeedMode_=false;
        gpuSeedFailed_=false;gpuSeedRetryCount_=0;
        pendingRestart_=false;restartBurstPending_=false;
        requestedParameters_.clear();
        timeTicks_=targetTicks_=stepsPending_=burstsPending_=triggeredBursts_=0;
        pendingClear_=true; // actual GPU clear on the next owner frame
    }
    // Transport responses carry request-local errors without poisoning the
    // simulation error latch or clearing an existing runtime failure.
    Json transferStatus(const std::string& reason = {}) const {
        Json out=status();
        out.set("error",Json::string(reason));
        return out;
    }
    Json errorStatus(std::string reason) {
        error_=std::move(reason);
        return status();
    }
    Json authoredGraph_=Json::object();
    bool authoredGpuBirthRandom_=false,authoredGpuOwnedAllocation_=false;
    std::unique_ptr<spectra::GraphRuntime> runtime_=std::make_unique<spectra::GraphRuntime>();
    render::TextureCache textures_;
    std::string projectTextureBase_,engineTextureBase_;
    std::unique_ptr<spectra::volume::VolumeInstance> volumeGrid_;
    std::unique_ptr<spectra::functional::SceneFunctionalAsset> functionalVolume_;
    spectra::volume::GpuVolumeRenderer functionalRenderer_;
    bool functionalCleared_=false;
    spectra::VolumetricParticleDepthTarget depthTarget_;
    spectra::volume::ParticleVolumeCoupling coupling_;
    bool hasParticles_=true,volumeRendered_=false,volumetricParticleDepth_=false,volumetricParticleMaterial_=false;
    std::map<std::string,float> requestedParameters_;
    bool ready_=false,playing_=false,pendingRestart_=false,restartBurstPending_=false;
    bool loop_=true;
    bool pendingClear_=false;
    float speed_=1.0f;
    uint32_t phase_=0,burstsPending_=0,triggeredBursts_=0;
    uint32_t timeTicks_=0,targetTicks_=0,stepsPending_=0;
    static constexpr uint32_t kMaxGpuSeedRetries=8;
    uint32_t pendingGpuAllocationSeed_=0,gpuSeedRetryCount_=0;
    bool gpuSeedFailed_=false,replayPrepared_=false;
    std::chrono::steady_clock::time_point replayStarted_{};
    bool hasPendingGpuAllocationSeed_=false;
    bool pendingShaderSeedMode_=false;
    std::map<uint64_t,std::pair<uint32_t,uint32_t>> checkpointTicks_;
    SpectraTransferLease importLease_,exportLease_;
    bool fileImportPending_=false;
    bool checkpointRequest_=false;
    uint32_t checkpointWaitFrames_=0;
    uint64_t rollbackId_=0;
    uint64_t generation_=nextSpectraIdentity();
    std::string backend_,error_;
};

} // namespace nemi::studio
