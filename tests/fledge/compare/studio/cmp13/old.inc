    lightingStatus_="Planet authoring preview · rigid models and coarse surface";
    if(planetProcessOverlays_.invalidPhysis)lightingStatus_+=" · invalid PHYSIS fields";
    if(planetProcessOverlays_.truncated)lightingStatus_+=" · overlay budget reached";
    if(planetProcessOverlays_.regionChartClipped)lightingStatus_+=" · EVOLVE chart clipped";
    if(planetForestOverlays_.invalid)lightingStatus_+=" · invalid authored forest";
    if(planetForestOverlays_.missingProfile)lightingStatus_+=" · missing ARBOR profile";
    if(planetForestOverlays_.rejected)lightingStatus_+=" · rejected forest placements";
    if(planetForestOverlays_.truncated)lightingStatus_+=" · forest overlay budget reached";
    const bool livePlanet=live;
    if(livePlanet&&(planetLiveSnapshot_["diagnosticBudget"]["trimmedLayers"].size()||planetLiveSnapshot_["diagnosticBudget"]["omittedLayers"].size()))
        lightingStatus_+=" · Live payload budget reached";
    const bool liveImprint=livePlanet&&planetLiveLayer_!="off"&&planetLiveSnapshot_["imprint"].isObject();
    const bool liveGranular=livePlanet&&planetLiveLayer_!="off"&&planetLiveSnapshot_["granular"].getBool("available");
    const bool liveGravity=livePlanet&&planetLiveSnapshot_["gravity"].getBool("available");
    if(livePlanet&&planetLiveSnapshot_["gravity"].isObject()){
        if(liveGravity)lightingStatus_+=" · effective PHYSIS gravity (cyan inward, orange outward, violet tangent, grey zero)";
        else lightingStatus_+=" · live PHYSIS gravity unavailable (budget/context)";
    }
    const bool liveAether=livePlanet&&planetLiveAetherLayer_!="off"&&planetLiveSnapshot_["aether"].getBool("available");
    if(livePlanet&&planetLiveSnapshot_["aether"].isObject()){
        lightingStatus_+=" · AETHER "+planetLiveAetherLayer_+(liveAether?" mass / duct potential":" unavailable");
        if(planetLiveSnapshot_["aether"].getBool("truncated"))lightingStatus_+=" (sample capped)";
    }
    const bool liveForest=(livePlanet&&planetLiveSnapshot_["forest"].getBool("active"));
    if(liveForest){
        lightingStatus_+=useLiveTerrain?" · completed-tick terrain":" · authored terrain fallback (live unavailable)";
        if(useLiveTerrain)lightingStatus_+=" · surface grid step "+std::to_string(planetLiveTerrainGrid_.getInt("step"))+" · refined tiles "+std::to_string(planetLiveTerrainGrid_["patches"].size());
        lightingStatus_+=" · "+std::to_string(planetLiveSnapshot_["forest"]["plants"].size())+"/"+std::to_string(planetLiveSnapshot_["forest"].getInt("focusPlantCount"))+" native render candidates";
        if(planetLiveSnapshot_["forest"].getBool("cameraPrioritized"))lightingStatus_+=" · camera priority";
    }
    if(planetForestModelsPending_)lightingStatus_+=" · ARBOR prototypes loading";
    if(!planetForestRejectedModels_.empty()||!planetForestRejectedRoots_.empty()||!planetForestRejectedLogs_.empty())lightingStatus_+=" · ARBOR preview budget or upload rejection";
    if(!liveForest&&planetForestOverlays_.plants)lightingStatus_+=" · authored forest: ARBOR skeleton / root footprint / capsule recipe";
    if(livePlanet&&planetLiveSnapshot_["forest"].isObject()){
        lightingStatus_+=liveForest?" · live forest roots / actual capsule poses":" · live forest unavailable";
        if(planetLiveSnapshot_["forest"].getBool("truncated"))lightingStatus_+=" (detail budget)";
        if(planetLiveSnapshot_["forest"].getBool("stormsCapped")||planetLiveSnapshot_["forest"].getBool("windZonesCapped"))lightingStatus_+=" · wind field capped";
    }
    const bool liveSociety=livePlanet&&planetLiveSnapshot_["society"].getBool("available");
    if(livePlanet&&planetLiveSnapshot_["society"].isObject()){
        lightingStatus_+=liveSociety?" · SOCIETY knowledge / trust / triggers":" · SOCIETY unavailable";
        if(planetLiveSnapshot_["society"].getBool("truncated"))lightingStatus_+=" (sample capped)";
    }
    const bool liveCircuit=livePlanet&&planetLiveSnapshot_["circuit"].getBool("available");
    if(livePlanet&&planetLiveSnapshot_["circuit"].isObject()){
        lightingStatus_+=liveCircuit?" · CIRCUIT power / logic state":" · CIRCUIT unavailable";
        if(planetLiveSnapshot_["circuit"].getBool("truncated"))lightingStatus_+=" (sample capped)";
    }
    const bool liveCrowd=livePlanet&&planetLiveSnapshot_["crowd"].getBool("available");
    if(livePlanet&&planetLiveSnapshot_["crowd"].isObject()){
        lightingStatus_+=liveCrowd?" · CROWD reservations / native routes":" · CROWD unavailable";
        if(planetLiveSnapshot_["crowd"].getBool("truncated"))lightingStatus_+=" (sample capped)";
    }
    const bool liveEcho=livePlanet&&planetLiveSnapshot_["echo"].getBool("available");
    if(livePlanet&&planetLiveSnapshot_["echo"].isObject()){
        lightingStatus_+=liveEcho?" · ECHO acoustic graph / hearing":" · ECHO unavailable";
        if(planetLiveSnapshot_["echo"].getBool("truncated"))lightingStatus_+=" (sample capped)";
    }
    const bool liveMorph=livePlanet&&planetLiveSnapshot_["morph"].getBool("available");
    if(livePlanet&&planetLiveSnapshot_["morph"].isObject()){
        lightingStatus_+=liveMorph?" · MORPH bound node displacement":" · MORPH unavailable";
        if(planetLiveSnapshot_["morph"].getBool("truncated"))lightingStatus_+=" (sample capped)";
    }
    const bool liveFracture=livePlanet&&planetLiveSnapshot_["fracture"].getBool("available");
    if(livePlanet&&planetLiveSnapshot_["fracture"].isObject()){
        lightingStatus_+=liveFracture?" · FRACTURE live structural state":" · FRACTURE unavailable";
        if(planetLiveSnapshot_["fracture"].getBool("truncated"))lightingStatus_+=" (sample capped)";
    }
    const bool liveEvolve=livePlanet&&planetLiveLayer_!="off"&&planetLiveSnapshot_["evolve"].isObject();
    if(liveEvolve){
        lightingStatus_+=" · live EVOLVE "+planetLiveLayer_+" tick "+std::to_string(planetLiveSnapshot_["evolve"].getInt("sampleTick"));
        if(planetLiveSnapshot_["evolve"].getBool("truncated"))lightingStatus_+=" (sample capped)";
        if(planetLiveSnapshot_["evolve"].getInt("clipped")>0)lightingStatus_+=" (chart clipped)";
    }
    if(liveGranular){
        lightingStatus_+=" · GRANULAR diagnostic "+std::to_string(planetLiveSnapshot_["granular"].getInt("cellSizeCm"))+" cm";
        if(planetLiveSnapshot_["granular"].getBool("truncated"))lightingStatus_+=" (sample capped)";
    }
    if(liveImprint){
        lightingStatus_+=" · live IMPRINT tick "+std::to_string(planetLiveSnapshot_["imprint"].getInt("sampleTick"));
        if(planetLiveSnapshot_["imprint"].getBool("truncated"))lightingStatus_+=" (sample capped)";
    }
