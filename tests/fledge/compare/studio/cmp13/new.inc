
    const auto flag=[](Json& to,const char* name,bool on){if(on)to.set(name,Json::fromBool(true));};
    const auto& game=planetLiveSnapshot_;
    Json p=Json::object(),notes=Json::object();
    flag(notes,"invalidPhysis",planetProcessOverlays_.invalidPhysis);
    flag(notes,"truncated",planetProcessOverlays_.truncated);
    flag(notes,"regionChartClipped",planetProcessOverlays_.regionChartClipped);
    flag(notes,"invalidForest",planetForestOverlays_.invalid);
    flag(notes,"missingProfile",planetForestOverlays_.missingProfile);
    flag(notes,"rejectedForest",planetForestOverlays_.rejected);
    flag(notes,"forestTruncated",planetForestOverlays_.truncated);
    p.set("notes",std::move(notes));
    if(livePlanet){
        Json live=Json::object();
        const auto& budget=game["diagnosticBudget"];
        flag(live,"overBudget",budget["trimmedLayers"].size()||budget["omittedLayers"].size());
        for(const char* layer:{"gravity","aether","forest","society","circuit","crowd","echo","morph","fracture","evolve","granular","imprint"}){
            const auto& from=game[layer];
            if(!from.isObject())continue;
            Json part=Json::object();
            for(const auto& [name,value]:from.members())if(!value.isObject()&&!value.isArray())part.set(name,value);
            live.set(layer,std::move(part));
        }
        p.set("live",std::move(live));
        p.set("layer",Json::string(planetLiveLayer_));p.set("aetherLayer",Json::string(planetLiveAetherLayer_));
    }
    if(liveForest){
        flag(p,"forest",true);
        p.set("plants",Json::number(int64_t(game["forest"]["plants"].size())));
        if(liveTerrain){
            Json ground=Json::object();
            ground.set("step",planetLiveTerrainGrid_["step"]);
            ground.set("patches",Json::number(int64_t(planetLiveTerrainGrid_["patches"].size())));
            p.set("terrain",std::move(ground));
        }
    }
    flag(p,"authored",planetForestOverlays_.plants);
    flag(p,"loading",planetForestModelsPending_);
    flag(p,"rejected",!planetForestRejectedModels_.empty()||!planetForestRejectedRoots_.empty()||!planetForestRejectedLogs_.empty());
    return fledge::editorStep("planet_status","picture",p)["result"].str();
