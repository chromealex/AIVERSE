#pragma once
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/fx/FxLiveAppearance.h"
#include "engine/fx/FxLiveEmission.h"
#include "engine/fx/SpectraGpuProgram.h"
#include "engine/view/LiveAppearanceMaterialTarget.h"
#include <charconv>
#include <functional>
namespace aiverse::livepatch {
inline std::optional<int> parseEffectAddress(std::string_view s) noexcept {
    if(!s.starts_with("effect:"))return {};
    s.remove_prefix(7);
    if(s.empty()||s.size()>5||(s.size()>1&&s.front()=='0'))return {};
    unsigned n=0;const auto r=std::from_chars(s.data(),s.data()+s.size(),n);
    if(r.ec!=std::errc{}||r.ptr!=s.data()+s.size()||n>65535)return {};
    return int(n);
}
inline std::optional<uint64_t> parsePublishedEffectAddress(std::string_view s,std::string_view prefix) noexcept {
    if(!s.starts_with(prefix))return {};
    s.remove_prefix(prefix.size());
    if(s.empty()||s.size()>20||s.front()=='0')return {};
    uint64_t n=0;const auto r=std::from_chars(s.data(),s.data()+s.size(),n);
    if(r.ec!=std::errc{}||r.ptr!=s.data()+s.size()||!n)return {};
    return n;
}
inline std::optional<uint64_t> parseGpuEffectAddress(std::string_view s) noexcept {
    return parsePublishedEffectAddress(s,"gpu-effect:");
}
inline std::optional<uint64_t> parseVolumeEffectAddress(std::string_view s) noexcept {
    return parsePublishedEffectAddress(s,"volume-effect:");
}
inline std::optional<uint64_t> parseVolumeParticleEffectAddress(std::string_view s) noexcept {
    return parsePublishedEffectAddress(s,"volume-particle-effect:");
}
enum class EffectOwner { Cpu, Gpu, Volume, VolumeParticle };
struct EffectCandidate {
    uint64_t publication=0,version=0;
    fx::LiveFxAppearance appearance;
};
inline std::optional<EffectCandidate> parseEffectCandidate(std::span<const uint8_t> bytes) {
    if(bytes.empty()||bytes.size()>4096)return {};
    try {
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=4)return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        const auto& tint=j["tint"];
        if(!publication||!version||version>UINT64_MAX-2||!tint.isArray()||
           tint.size()!=4||!j["size"].isNumber())return {};
        fx::LiveFxAppearance a;
        for(size_t i=0;i<4;++i){
            if(!tint[i].isNumber())return {};
            const double n=tint[i].toDouble();
            if(!std::isfinite(n)||n<0||n>1)return {};
            a.tint[i]=float(n);
        }
        const double size=j["size"].toDouble();
        if(!std::isfinite(size)||size<.25||size>4)return {};
        a.size=float(size);
        return EffectCandidate{publication,version,a};
    }catch(...){return {};}
}
inline std::optional<uint64_t> parseEmissionEffectAddress(std::string_view s)noexcept{
    return parsePublishedEffectAddress(s,"emission-effect:");
}
struct EmissionCandidate {uint64_t publication=0,version=0;fx::LiveGraphEmission value;};
inline std::optional<EmissionCandidate> parseEmissionCandidate(std::span<const uint8_t> bytes){
    if(bytes.empty()||bytes.size()>4096)return {};
    try{
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=5)return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        if(!publication||!version||version>UINT64_MAX-2)return {};
        const auto read=[&](const char* key,double low,double high,float& result){
            const auto& field=j[key];if(!field.isNumber())return false;
            const double n=field.toDouble();
            if(!std::isfinite(n)||n<low||n>high)return false;
            result=float(n);return true;
        };
        fx::LiveGraphEmission value;
        if(!read("burstsPerSecond",0,120,value.burstsPerSecond)||
           !read("particleLifetime",.01,60,value.particleLifetime)||
           !read("particleSpeed",0,500,value.particleSpeed)||!value.valid())return {};
        return EmissionCandidate{publication,version,value};
    }catch(...){return {};}
}
inline std::optional<uint64_t> parseSpawnEffectAddress(std::string_view s)noexcept{
    return parsePublishedEffectAddress(s,"spawn-effect:");
}
struct SpawnCandidate {uint64_t publication=0,version=0;fx::LiveSpawnEmission value;};
inline std::optional<SpawnCandidate> parseSpawnCandidate(std::span<const uint8_t> bytes){
    if(bytes.empty()||bytes.size()>4096)return {};
    try{
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=7)return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        if(!publication||!version||version>UINT64_MAX-2)return {};
        const auto read=[&](const char* key,double low,double high,float& result){
            const auto& field=j[key];if(!field.isNumber())return false;
            const double n=field.toDouble();
            if(!std::isfinite(n)||n<low||n>high)return false;
            result=float(n);return true;
        };
        fx::LiveSpawnEmission value;
        if(!read("particlesPerSecond",0,100000,value.particlesPerSecond)||
           !read("particlesPerMeter",0,100000,value.particlesPerMeter)||
           !read("particleLifetime",0,3600,value.particleLifetime)||
           !read("particleSpeed",0,10000,value.particleSpeed)||
           !read("spread",0,1,value.spread)||!value.valid())return {};
        return SpawnCandidate{publication,version,value};
    }catch(...){return {};}
}
inline std::optional<uint64_t> parseProgramEffectAddress(std::string_view s)noexcept{
    return parsePublishedEffectAddress(s,"program-effect:");
}
struct ProgramCandidate {uint64_t publication=0,version=0;Json program;};
inline std::optional<ProgramCandidate> parseProgramCandidate(std::span<const uint8_t> bytes){
    if(bytes.empty()||bytes.size()>16384)return {};
    try{
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=3)return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        const auto& program=j["program"];
        if(!publication||!version||version>UINT64_MAX-2||!program.isObject()||program.dump(-1).size()>8192)return {};
        spectra::gpu_program::Payload validated{};
        std::string reason;
        if(!spectra::gpu_program::prepareForMetal(program,validated,reason,false))return {};
        return ProgramCandidate{publication,version,program};
    }catch(...){return {};}
}
inline std::optional<uint64_t> parseGraphEffectAddress(std::string_view s)noexcept{
    return parsePublishedEffectAddress(s,"graph-effect:");
}
struct GraphEffectCandidate {uint64_t publication=0,version=0;Json graph,overrides;};
inline std::optional<GraphEffectCandidate> parseGraphEffectCandidate(std::span<const uint8_t> bytes){
    if(bytes.empty()||bytes.size()>24576)return {};
    try{
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=4)return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        const auto& graph=j["graph"];const auto& overrides=j["overrides"];
        if(!publication||!version||version>UINT64_MAX-2||!graph.isObject()||!overrides.isObject()||
           (graph.getInt("version")!=1&&graph.getInt("version")!=2)||
           graph.dump(-1).size()>16384||overrides.dump(-1).size()>4096)return {};
        return GraphEffectCandidate{publication,version,graph,overrides};
    }catch(...){return {};}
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
} // namespace aiverse::livepatch
