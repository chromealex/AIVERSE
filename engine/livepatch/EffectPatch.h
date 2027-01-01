#pragma once
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/fx/FxLiveAppearance.h"
#include "engine/fx/FxLiveEmission.h"
#include "engine/fx/SpectraGpuProgram.h"
#include "engine/fledge/PatchPayloads.h"
#include <functional>
namespace nemi::livepatch {
inline std::optional<int> parseEffectAddress(std::string_view s) {
    const auto n=fledge::patchNumbers(s,"effect:",1,65535);
    return n.empty()?std::nullopt:std::optional(int(n[0]));
}
inline std::optional<uint64_t> parseGpuEffectAddress(std::string_view s) { return fledge::patchPublication(s,"gpu-effect:"); }
inline std::optional<uint64_t> parseVolumeEffectAddress(std::string_view s) { return fledge::patchPublication(s,"volume-effect:"); }
inline std::optional<uint64_t> parseVolumeParticleEffectAddress(std::string_view s) { return fledge::patchPublication(s,"volume-particle-effect:"); }
enum class EffectOwner { Cpu, Gpu, Volume, VolumeParticle };
struct EffectCandidate {
    uint64_t publication=0,version=0;
    fx::LiveFxAppearance appearance;
};
inline std::optional<EffectCandidate> parseEffectCandidate(std::span<const uint8_t> bytes) {
    const auto v=fledge::patchValues(fledge::PatchValuesKind::Effect,bytes);
    if(!v)return {};
    EffectCandidate out{v->publication,v->version,{}};
    std::copy_n(v->at.begin(),4,out.appearance.tint.begin());
    out.appearance.size=v->at[4];
    return out;
}
inline std::optional<uint64_t> parseEmissionEffectAddress(std::string_view s) { return fledge::patchPublication(s,"emission-effect:"); }
struct EmissionCandidate {uint64_t publication=0,version=0;fx::LiveGraphEmission value;};
inline std::optional<EmissionCandidate> parseEmissionCandidate(std::span<const uint8_t> bytes) {
    const auto v=fledge::patchValues(fledge::PatchValuesKind::Emission,bytes);
    if(!v)return {};
    const EmissionCandidate out{v->publication,v->version,{v->at[0],v->at[1],v->at[2]}};
    return out.value.valid()?std::optional(out):std::nullopt;
}
inline std::optional<uint64_t> parseSpawnEffectAddress(std::string_view s) { return fledge::patchPublication(s,"spawn-effect:"); }
struct SpawnCandidate {uint64_t publication=0,version=0;fx::LiveSpawnEmission value;};
inline std::optional<SpawnCandidate> parseSpawnCandidate(std::span<const uint8_t> bytes) {
    const auto v=fledge::patchValues(fledge::PatchValuesKind::Spawn,bytes);
    if(!v)return {};
    const SpawnCandidate out{v->publication,v->version,{v->at[0],v->at[1],v->at[2],v->at[3],v->at[4]}};
    return out.value.valid()?std::optional(out):std::nullopt;
}
inline std::optional<uint64_t> parseProgramEffectAddress(std::string_view s) { return fledge::patchPublication(s,"program-effect:"); }
struct ProgramCandidate {uint64_t publication=0,version=0;Json program;};
inline std::optional<ProgramCandidate> parseProgramCandidate(std::span<const uint8_t> bytes) {
    const auto d=fledge::patchDocuments(fledge::PatchDocument::Program,bytes);
    if(!d)return {};
    try{
        ProgramCandidate out{d->publication,d->version,Json::parse(d->found[0])};
        spectra::gpu_program::Payload validated{};
        std::string reason;
        if(!spectra::gpu_program::prepareForMetal(out.program,validated,reason,false))return {};
        return out;
    }catch(...){return {};}
}
inline std::optional<uint64_t> parseGraphEffectAddress(std::string_view s) { return fledge::patchPublication(s,"graph-effect:"); }
struct GraphEffectCandidate {uint64_t publication=0,version=0;Json graph,overrides;};
inline std::optional<GraphEffectCandidate> parseGraphEffectCandidate(std::span<const uint8_t> bytes) {
    const auto d=fledge::patchDocuments(fledge::PatchDocument::EffectGraph,bytes);
    if(!d)return {};
    return GraphEffectCandidate{d->publication,d->version,Json::parse(d->found[0]),Json::parse(d->found[1])};
}
class EffectAdapter final : public Adapter {
public:
    using Begin=std::function<std::unique_ptr<PreparedPatch>(int,const EffectCandidate&)>;
    using BeginGpu=std::function<std::unique_ptr<PreparedPatch>(uint64_t,const EffectCandidate&)>;
    using BeginEmission=std::function<std::unique_ptr<PreparedPatch>(uint64_t,const EmissionCandidate&)>;
    using BeginSpawn=std::function<std::unique_ptr<PreparedPatch>(uint64_t,const SpawnCandidate&)>;
    using BeginProgram=std::function<std::unique_ptr<PreparedPatch>(uint64_t,const ProgramCandidate&)>;
    using BeginGraph=std::function<std::unique_ptr<PreparedPatch>(uint64_t,const GraphEffectCandidate&)>;
    explicit EffectAdapter(Begin begin,BeginGpu gpu={},BeginGpu volume={},BeginGpu volumeParticle={},BeginEmission emission={},BeginSpawn spawn={},BeginProgram program={},BeginGraph graph={}):begin_(std::move(begin)),gpu_(std::move(gpu)),volume_(std::move(volume)),volumeParticle_(std::move(volumeParticle)),emission_(std::move(emission)),spawn_(std::move(spawn)),program_(std::move(program)),graph_(std::move(graph)){}
    bool supports(Kind kind,std::string_view target)const noexcept override {
        return kind==Kind::Effect&&(parseEffectAddress(target).has_value()||(gpu_&&parseGpuEffectAddress(target).has_value())||
                                   (volume_&&parseVolumeEffectAddress(target).has_value())||
                                   (volumeParticle_&&parseVolumeParticleEffectAddress(target).has_value())||
                                   (emission_&&parseEmissionEffectAddress(target).has_value())||
                                   (spawn_&&parseSpawnEffectAddress(target).has_value())||
                                   (program_&&parseProgramEffectAddress(target).has_value())||
                                   (graph_&&parseGraphEffectAddress(target).has_value()));
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e,std::span<const uint8_t> bytes)override {
        if(e.kind!=Kind::Effect)return {};
        if(const auto id=parseGraphEffectAddress(e.target);id){
            const auto candidate=parseGraphEffectCandidate(bytes);
            if(!graph_||!candidate||candidate->publication!=*id)return {};
            return graph_(*id,*candidate);
        }
        if(const auto id=parseProgramEffectAddress(e.target);id){
            const auto candidate=parseProgramCandidate(bytes);
            if(!program_||!candidate||candidate->publication!=*id)return {};
            return program_(*id,*candidate);
        }
        if(const auto id=parseSpawnEffectAddress(e.target);id){
            const auto candidate=parseSpawnCandidate(bytes);
            if(!spawn_||!candidate||candidate->publication!=*id)return {};
            return spawn_(*id,*candidate);
        }
        if(const auto id=parseEmissionEffectAddress(e.target);id){
            const auto candidate=parseEmissionCandidate(bytes);
            if(!emission_||!candidate||candidate->publication!=*id)return {};
            return emission_(*id,*candidate);
        }
        const auto candidate=parseEffectCandidate(bytes);
        if(!candidate)return {};
        if(const auto id=parseEffectAddress(e.target);id&&begin_)return begin_(*id,*candidate);
        if(const auto id=parseGpuEffectAddress(e.target);id&&gpu_&&*id==candidate->publication)return gpu_(*id,*candidate);
        if(const auto id=parseVolumeEffectAddress(e.target);id&&volume_&&*id==candidate->publication&&candidate->appearance.size==1.f)return volume_(*id,*candidate);
        if(const auto id=parseVolumeParticleEffectAddress(e.target);id&&volumeParticle_&&*id==candidate->publication&&candidate->appearance.size==1.f)return volumeParticle_(*id,*candidate);
        return {};
    }
private:
    Begin begin_;
    BeginGpu gpu_,volume_,volumeParticle_;
    BeginEmission emission_;
    BeginSpawn spawn_;
    BeginProgram program_;
    BeginGraph graph_;
};
} // namespace nemi::livepatch
