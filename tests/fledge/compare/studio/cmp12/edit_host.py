p='apps/studio-native/StudioHost.cpp';s=open(p).read()
def cut(a,b,new,frm=0,keep_a=False):
    global s
    i=s.index(a,frm);j=s.index(b,i+len(a));s=s[:i+(len(a) if keep_a else 0)]+new+s[j:]
cut('static std::string currentPanelId(const std::string& id) {','namespace fs = std::filesystem;','''static std::string currentPanelId(const std::string& id) {
    Json asked=Json::object();asked.set("id",Json::string(id));
    return fledge::editorStep("host_requests","panel",asked)["result"].str();
}
// Checks a request and gives what the host has to do; rules: apps/editor/fledge/host_requests.fdg.
static Json checked(const char* what,const Json& params,Json asked=Json::object()) {
    asked.set("params",params);
    return fledge::editorStep("host_requests",what,asked)["result"];
}
''')
i=s.index('        if (p.has("device")) {\n            if (!p["device"].isString())');j=s.index('        game_->setDevice(device);',i)
s=s[:i]+'''        Json asked=Json::object();
        asked.set("known",Json::fromBool(editor::findDevice(p.getStr("device"))));
        const Json next=checked("device",p,std::move(asked));
        if (next.has("device")) device.id=next.getStr("device");
        if (next.has("landscape")) device.landscape=next.getBool("landscape");
        if (next.has("safeArea")) device.safeArea=next.getBool("safeArea");
'''+s[j:]
i=s.index('        Json args=Json::object();\n        if (p.getBool("off"))');j=s.index('        return panelAction("lighting"',i)
s=s[:i]+'        const Json args=checked("weather",p);\n'+s[j:]
i=s.index('        Json args=Json::object();\n        if (p.getBool("stop"))');j=s.index('    });\n    replace("material_preview"',i)
s=s[:i]+'''        const auto effect=p.getStr("effect");
        Json asked=Json::object();
        if (!p.getBool("stop") && !effect.empty() && effect!="fx") {
            Json read=Json::object();read.set("name",Json::string(effect));
            asked.set("file",session_->workspace().call("fx_get",read));
        }
        const Json args=checked("effect",p,std::move(asked));
        return panelAction("effects","fx_preview",args,args.has("stop")?"Effect preview closing":"Effect "+effect+" playing in Effects");
'''+s[j:]
i=s.index('        Json args=Json::object();\n        if (p.has("material"))');j=s.index('        return panelAction("materials"',i)
s=s[:i]+'''        Json asked=Json::object();
        asked.set("known",Json::fromBool(p["material"].isString() && editor::loadMaterialLibrary(session_->workspace())[p.getStr("material")].isObject()));
        const Json args=checked("material",p,std::move(asked));
'''+s[j:]
i=s.index('        auto& ws=session_->workspace();\n        Json args=Json::object();\n        if (p.has("graph"))');j=s.index('        shaderGraphReport_=Json();\n        return panelAction("shader_graph"',i)
s=s[:i]+'''        auto& ws=session_->workspace();
        Json asked=Json::object(),read=Json::object();
        const char* key=p.has("graph")?"graph":"name";
        read.set(key,p[key]);
        if (p["graph"].isObject()) asked.set("answer",ws.call("shader_graph_validate",read));
        else if (!p.has("graph") && !p.getStr("name").empty()) asked.set("answer",ws.call("shader_graph_get",read));
        const Json args=checked("graph",p,std::move(asked));
'''+s[j:]
# nature
i=s.index('    for (const char* key:{"enabled","playing","grass","flames","sound","reset"})\n');j=s.index('    Json out=Json::object();\n    if (p.size()) {\n        if (ws.map.data.planet()) throw std::runtime_error("Nature preview requires',i)
s=s[:i]+'''    Json asked=Json::object();
    asked.set("showcase",Json::fromBool(showcase));asked.set("live",Json::fromBool(live.has_value()));
    asked.set("enabled",Json::fromBool(settings.enabled));
    asked.set("nature",Json::fromBool(target && target->showNature && settings.enabled));
    asked.set("forest",Json::fromBool(target && target->forestEnabled));
    const Json next=checked("nature",p,std::move(asked));
    const Json &given=next["settings"],&displayPatch=next["display"],&at=p["ignite"];
    const bool showNature=next.getBool("nature");
    if (showcase) {
        // Validate the full display patch before replacing a simulation or changing playback.
        StudioNaturePreview validation(epoch,ws.map,0,settings,false);
        validation.setDisplay(displayPatch);
        if (p.has("grassMeadow")) {
            const auto& value=p["grassMeadow"];
            auto meadow=value.isString()?value.str():value.dump(0);
            if (meadow.empty()) meadow="auto";
            if (meadow!="auto") (void)terraweave::parseGrassMeadow(meadow.front()=='{'?Json::parse(meadow):Json::string(meadow),"grassMeadow");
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
'''+s[j:]
# transform
i=s.index('    using Tool = StudioScene::TransformTool;\n    const bool unchanged');j=s.index('    // Read current Transform values through the same',i)
s=s[:i]+'''    using Tool = StudioScene::TransformTool;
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
    if (!commit || !fledge::editorStep("host_requests", "moved", drag)["result"].boolean()) {
        onScene([&] { preview_->clearTransformPreview(); });
        return;
    }
'''+s[j:]
i=s.index('    std::map<std::string, double> current;\n');s=s[:i]+'    Json current = Json::object();\n'+s[i+len('    std::map<std::string, double> current;\n'):]
s=s.replace('field["value"].isNumber()) current[field.getStr("key")] = field["value"].toDouble();','field["value"].isNumber()) current.set(field.getStr("key"), field["value"]);',1)
i=s.index('    Json values = Json::object();\n    auto add = [&](std::initializer_list<const char*> keys');j=s.index('    if (!values.members().empty()) {',i)
s=s[:i]+'''    // Surface snap: the moved object rests on the terrain at its new spot.
    if (commit->tool == Tool::Move && surfaceSnap_ && commit->id.rfind("entity:", 0) == 0 && current.has("x") && current.has("z") && current.has("y")) {
        const auto& ws = session_->workspace();
        const float nx = float(current["x"].toDouble() + commit->move.x), nz = float(current["z"].toDouble() + commit->move.z);
        drag.set("ground", editor::exactNumber(double(terrainPreviewHeight(ws.map.data, nx, nz, float(ws.project.rules.levelHeight.toDouble())))));
    }
    drag.set("current", std::move(current));
    const Json values = fledge::editorStep("host_requests", "transform", drag)["result"];
'''+s[j:]
# orbit
i=s.index('        if(!params["target"].isArray()||params["target"].size()!=3||params["ortho"].type()');j=s.index('        onScene([&]{\n            if(preview_->planetSceneBody(ws.project.dir',i)
s=s[:i]+'''        const Json place=checked("orbit",params);
        const auto at=[&](size_t i){return float(place[i].toDouble());};
        StudioScene::CameraState camera;
        camera.target={at(0),at(1),at(2)};
        camera.distance=at(3);camera.yaw=at(4);camera.pitch=at(5);camera.ortho=params.getBool("ortho");
'''+s[j:]
i=s.index('    const Json& raw=params["maxSide"];');j=s.index('    if(fxShot_) {\n        std::lock_guard',i)
s=s[:i]+'''    const int maxSide=int(checked("capture",params).integer());
    const bool requireReplayReady=params.getBool("requireReplayReady");
'''+s[j:]
i=s.index('        if(action=="cameraOrbit") {\n            const double dx=');j=s.index('            return onScene([&] {\n                fxPreview_->orbit(',i)
s=s[:i]+'''        checked("effect_camera",params);
        if(action=="cameraOrbit") {
            const double dx=params["dx"].toDouble(),dy=params["dy"].toDouble();
'''+s[j:]
i=s.index('        if(!params["amount"].isNumber()||!finite({amount})||std::abs(amount)>250)');j=s.index('        return onScene([&] {\n            fxPreview_->zoom',i)
s=s[:i]+s[j:]
open(p,'w').write(s)
