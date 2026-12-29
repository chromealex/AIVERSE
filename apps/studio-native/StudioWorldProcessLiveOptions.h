#pragma once
#include "apps/editor/fledge/EditorOps.h"
#include "engine/data/Json.h"

namespace nemi::studio {
// Transient Studio settings only. The RPC patch is validated on a copy;
// no authored map, ECS state or persistence is affected.
struct StudioWorldProcessLiveOptions {
    std::string layer="combined";
    bool live=false;
    int32_t granularCellCm=0;
    bool gravity=false;
    std::string aetherLayer="off";
    bool fracture=false, morph=false, echo=false, crowd=false, circuit=false, society=false, forest=false;

    bool anyPlanetLayer() const {
        return layer!="off"||gravity||aetherLayer!="off"||fracture||morph||echo||crowd||circuit||society||forest;
    }
    bool operator==(const StudioWorldProcessLiveOptions&) const = default;
    struct Flag { const char* key; bool StudioWorldProcessLiveOptions::*member; };
    static constexpr Flag flags[]={
        {"live",&StudioWorldProcessLiveOptions::live},
        {"liveGravity",&StudioWorldProcessLiveOptions::gravity},
        {"liveFracture",&StudioWorldProcessLiveOptions::fracture},
        {"liveMorph",&StudioWorldProcessLiveOptions::morph},
        {"liveEcho",&StudioWorldProcessLiveOptions::echo},
        {"liveCrowd",&StudioWorldProcessLiveOptions::crowd},
        {"liveCircuit",&StudioWorldProcessLiveOptions::circuit},
        {"liveSociety",&StudioWorldProcessLiveOptions::society},
        {"liveForest",&StudioWorldProcessLiveOptions::forest}
    };
    // Checked in apps/editor/fledge/studio_layers.fdg.
    StudioWorldProcessLiveOptions patched(const Json& params) const {
        const auto changed=fledge::editorStep("studio_layers","live",params)["result"];
        auto next=*this;
        next.layer=changed.getStr("layer",layer);
        next.aetherLayer=changed.getStr("aetherLayer",aetherLayer);
        next.granularCellCm=int32_t(changed.getInt("granularCellCm",granularCellCm));
        for(const auto& flag:flags)if(changed.has(flag.key))next.*(flag.member)=changed.getBool(flag.key);
        return next;
    }
    Json json() const {
        auto out=Json::object();
        out.set("layer",Json::string(layer));
        out.set("granularCellCm",Json::number(int64_t(granularCellCm)));
        out.set("aetherLayer",Json::string(aetherLayer));
        for(const auto& flag:flags)out.set(flag.key,Json::fromBool(this->*(flag.member)));
        return out;
    }
};
}
