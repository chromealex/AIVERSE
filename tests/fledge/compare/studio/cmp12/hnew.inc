static std::string currentPanelId(const std::string& id) {
    Json asked=Json::object();asked.set("id",Json::string(id));
    return fledge::editorStep("host_requests","panel",asked)["result"].str();
}
// Checks a request and gives what the host has to do; rules: apps/editor/fledge/host_requests.fdg.
static Json checked(const char* what,const Json& params,Json asked=Json::object()) {
    asked.set("params",params);
    return fledge::editorStep("host_requests",what,asked)["result"];
}
struct H:Base{
Json view_lighting(const Json& p){
        const Json args=checked("weather",p);
        return panelAction("lighting","view_lighting",args,p.getBool("off")?"Weather preview closing":"Weather preview in Lighting");
}
Json fx_preview(const Json& p){
        const auto effect=p.getStr("effect");
        Json asked=Json::object();
        if (!p.getBool("stop") && !effect.empty() && effect!="fx") {
            Json read=Json::object();read.set("name",Json::string(effect));
            asked.set("file",session_->workspace().call("fx_get",read));
        }
        const Json args=checked("effect",p,std::move(asked));
        return panelAction("effects","fx_preview",args,args.has("stop")?"Effect preview closing":"Effect "+effect+" playing in Effects");
}
Json material_preview(const Json& p){
        Json asked=Json::object();
        asked.set("known",Json::fromBool(p["material"].isString() && editor::loadMaterialLibrary(session_->workspace())[p.getStr("material")].isObject()));
        const Json args=checked("material",p,std::move(asked));
        return panelAction("materials","material_preview",args,"Material preview in Materials");
}
Json shader_graph_preview(const Json& p){
        auto& ws=session_->workspace();
        Json asked=Json::object(),read=Json::object();
        const char* key=p.has("graph")?"graph":"name";
        read.set(key,p[key]);
        if (p["graph"].isObject()) asked.set("answer",ws.call("shader_graph_validate",read));
        else if (!p.has("graph") && !p.getStr("name").empty()) asked.set("answer",ws.call("shader_graph_get",read));
        const Json args=checked("graph",p,std::move(asked));
        shaderGraphReport_=Json();
        return panelAction("shader_graph","shader_graph_preview",args,"Shader graph opening in Shader Graph");
}
Json device_set(const Json& p){
auto device=Dev{};
        Json asked=Json::object();
        asked.set("known",Json::fromBool(editor::findDevice(p.getStr("device"))!=nullptr));
        const Json next=checked("device",p,std::move(asked));
        if (next.has("device")) device.id=next.getStr("device");
        if (next.has("landscape")) device.landscape=next.getBool("landscape");
        if (next.has("safeArea")) device.safeArea=next.getBool("safeArea");
        return str(device.id+(device.landscape?"L":"P")+(device.safeArea?"S":""));}
Json nature(const Json& p,bool showcase,Target* target,std::optional<int> live,Settings settings){
    const bool wasEnabled=settings.enabled;
    Json asked=Json::object();
    asked.set("showcase",Json::fromBool(showcase));asked.set("live",Json::fromBool(live.has_value()));
    asked.set("enabled",Json::fromBool(settings.enabled));
    asked.set("nature",Json::fromBool(target && target->showNature && settings.enabled));
    asked.set("forest",Json::fromBool(target && target->forestEnabled));
    const Json next=checked("nature",p,std::move(asked));
    const Json &given=next["settings"],&displayPatch=next["display"],&at=p["ignite"];
    const bool showNature=next.getBool("nature");
    if (showcase) {
        // Validate the full display patch before replacing a simulation or changing playback.
        
        
        if (p.has("grassMeadow")) {
            const auto& value=p["grassMeadow"];
            auto meadow=value.isString()?value.str():value.dump(0);
            if (meadow.empty()) meadow="auto";
            
            settings.grassMeadow=meadow;
        }
    }
    settings.enabled=next.getBool("enabled");
    settings.playing=given.getBool("playing",settings.playing);
    settings.grass=given.getBool("grass",settings.grass);
    settings.flames=given.getBool("flames",settings.flames);
    settings.sound=given.getBool("sound",settings.sound);
    const std::pair<const char*,float*> amounts[]={{"speed",&settings.speed},{"volume",&settings.volume},{"windSpeed",&settings.windSpeed},
        {"windDirection",&settings.windDirectionDeg},{"humidity",&settings.humidity},{"shoreSand",&settings.shoreSandMeters}};
    for (const auto& [key,to]:amounts) if (given.has(key)) *to=float(given[key].toDouble());
    settings.previewCellMeters=int(given["cellMeters"].toDouble(settings.previewCellMeters));
    const int steps=int(given["advanceTicks"].toDouble());
return str((settings.enabled?"E":"")+std::string(settings.playing?"P":"")+(settings.grass?"G":"")+(settings.flames?"F":"")+(settings.sound?"S":"")+(showNature?"N":"")+(wasEnabled?"w":"")+
    std::to_string(settings.speed)+" "+std::to_string(settings.volume)+" "+std::to_string(settings.windSpeed)+" "+std::to_string(settings.windDirectionDeg)+" "+std::to_string(settings.humidity)+" "+std::to_string(settings.shoreSandMeters)+" "+std::to_string(settings.previewCellMeters)+" "+std::to_string(steps)+settings.grassMeadow+displayPatch.dump(-1)+at.dump(-1));}
Json transform(const Commit* commit){
    using Tool = Commit::TransformTool;
    Json drag = Json::object();
    if (commit) {
        Json by = Json::array();
        for (const float d : {commit->move.x, commit->move.y, commit->move.z}) by.push(editor::exactNumber(double(d)));
        drag.set("move", std::move(by));
        drag.set("tool", Json::string(commit->tool == Tool::Move ? "move" : commit->tool == Tool::Rotate ? "rotate" : "scale"));
        drag.set("degrees", editor::exactNumber(double(commit->degrees)));
        drag.set("factor", editor::exactNumber(double(std::isfinite(commit->factor) ? commit->factor : 1.f)));
        drag.set("axis", Json::number(int64_t(commit->axis)));
    }
    if (!commit || !fledge::editorStep("host_requests", "moved", drag)["result"].boolean()) return Json();
    // Read current Transform values through the same inspector API the UI uses, then
    // write ONE undoable studio.setProperties (y promotes legacy units; lights use height).
    Json params = Json::object();
    params.set("entityId", Json::string(commit->id));
    const auto inspected = request("studio.inspect", params);
    Json colliderScope;
    Json current = Json::object();
    for (const auto& component : inspected["result"]["components"].items()) {
        const bool box=component.getStr("id")=="OrientedBoxCollider" && commit->tool!=Tool::Move;
        if(box)colliderScope=component["scope"];
        if (!box && component.getStr("id") != "Transform") continue;
        for (const auto& field : component["properties"].items())
            if (field.getBool("editable", true) && field["value"].isNumber()) current.set(field.getStr("key"), field["value"]);
    }
    // Surface snap: the moved object rests on the terrain at its new spot.
    if (commit->tool == Tool::Move && surfaceSnap_ && commit->id.rfind("entity:", 0) == 0 && current.has("x") && current.has("z") && current.has("y")) {
        const auto& ws = session_->workspace();
        const float nx = float(current["x"].toDouble() + commit->move.x), nz = float(current["z"].toDouble() + commit->move.z);
        drag.set("ground", editor::exactNumber(double(terrainPreviewHeight(ws.map.data, nx, nz, float(ws.project.rules.levelHeight.toDouble())))));
    }
    drag.set("current", std::move(current));
    const Json values = fledge::editorStep("host_requests", "transform", drag)["result"];
return values;}
Json orbit(const Json& params){
        const Json place=checked("orbit",params);
        const auto at=[&](size_t i){return float(place[i].toDouble());};
        CameraState camera;
        camera.target={at(0),at(1),at(2)};
        camera.distance=at(3);camera.yaw=at(4);camera.pitch=at(5);camera.ortho=params.getBool("ortho");
Json a=Json::array();for(float v:{camera.target.x,camera.target.y,camera.target.z,camera.distance,camera.yaw,camera.pitch,camera.ortho?1.f:0.f})a.push(Json::number(double(v),6));return a;}
Json capture(const Json& params){
    const int maxSide=int(checked("capture",params).integer());
    const bool requireReplayReady=params.getBool("requireReplayReady");
return num(maxSide*2+requireReplayReady);}
};
