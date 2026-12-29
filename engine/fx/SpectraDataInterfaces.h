// Nemi SpectraFX graph-v2: read-only, bounded scalar Data Interfaces.
// Data is sampled at the presentation's burst point and copied into the
// existing param0..param7 VM registers. No ECS, renderer or RHI ownership.
// All providers are host-injected, non-owning callbacks executed on the
// presentation owner thread. A graph never reads mutable gameplay state.
#pragma once
#include "SpectraInstanceParameters.h"
#include "engine/render/Math3D.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::spectra {

struct DataInterfaceBinding {
    std::string provider;
    std::string channel;
    float scale=1.0f;
    float offset=0.0f;
    float fallback=0.0f;
    bool required=false;
};
using DataInterfaceBindings=std::map<std::string,DataInterfaceBinding>;

// In engine/fx/fledge/EffectGraph.cpp. `output` stays as it is if a binding is wrong.
bool loadDataInterfaceBindings(const Json& authored, const InstanceParameterTable& parameters, DataInterfaceBindings& output,
                               std::vector<std::string>& errors);

class DataInterfaceRegistry final {
public:
    using Point=render::float3;
    // A false result means the provider has no sample for channel/point.
    // Every sampler must be safe to invoke on the rendering owner thread.
    using Sampler=std::function<bool(std::string_view,Point,float&)>;
    static constexpr size_t kMaxProviders=16;
    bool bind(std::string name,Sampler sample) {
        if(!instanceParameterNameOk(name)||!sample)return false;
        if(providers_.find(name)==providers_.end() &&
           providers_.size()>=kMaxProviders)return false;
        providers_[std::move(name)]=std::move(sample);
        return true;
    }
    bool unbind(const std::string& name) {
        return providers_.erase(name)!=0;
    }
    void clear() {providers_.clear();}
    size_t size() const {return providers_.size();}
    bool sample(std::string_view provider,std::string_view channel,
                Point position,float& value) const {
        if(!std::isfinite(position.x)||!std::isfinite(position.y)||
           !std::isfinite(position.z))return false;
        const auto it=providers_.find(std::string(provider));
        if(it==providers_.end())return false;
        float result=0;
        // Providers must be nonthrowing (also required for -fno-exceptions
        // mobile/Web targets); do not add C++ exception handling here.
        if(!it->second(channel,position,result))return false;
        if(!std::isfinite(result)||std::abs(result)>1.0e7f)return false;
        value=result;
        return true;
    }
private:
    std::map<std::string,Sampler> providers_;
};

struct DataInterfaceSampleStats {
    uint32_t resolved=0;
    uint32_t fallbacks=0;
    uint32_t failedRequired=0;
};

// Transactional snapshot: never alter 'out' on validation failure. Existing
// uniforms are preserved unless the complete batch is accepted. If required
// data is absent, caller must not emit a new particle burst.
// In engine/fx/fledge/EffectGraph.cpp.
bool sampleDataInterfaces(const DataInterfaceBindings& bindings,const InstanceParameterTable& parameters,const DataInterfaceRegistry* registry,
                          render::float3 at,const std::array<float,8>& previous,std::array<float,8>& out,std::string& error,
                          DataInterfaceSampleStats* stats=nullptr);
// The rows of graph_inputs.fdg, seven numbers for each binding.
std::vector<float> dataInterfaceRows(const DataInterfaceBindings& bindings,const InstanceParameterTable& parameters);

} // namespace nemi::spectra
