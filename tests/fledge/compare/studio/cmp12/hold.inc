static std::string currentPanelId(const std::string& id) {
    static const std::map<std::string,std::string> migratedPanels{
        {"animation_assets","anim_assets"}, {"animation_graph","anim_graph"},
        {"animation_rig","anim_rig"}, {"animation_attachments","attachments"},
        {"animation_authoring","animation"}, {"studio_asset_audit","asset_audit"},
        {"lens_cameras","actor"}, {"studio_camera_bookmarks","scene"}, {"tools","scene"},
        {"FpsWindow","actor"}, {"ModelingWindow","modeling"}, {"AnimationWindow","model_anim"},
        {"spectrafx_gpu_assets","fx_functions"}, {"spectrafx_graph","fx_graph"},
        {"spectrafx_vfx_graph","fx_graph"}, {"static-geometry","static_geometry"}, {"studio_extensions","extensions"},
        {"studio_frame_capture","frame_capture"}, {"studio_snapshot_diff","snapshot_diff"}
    };
    const auto migrated=migratedPanels.find(id);
    return migrated==migratedPanels.end()?id:migrated->second;
}
struct H:Base{
Json view_lighting(const Json& p){
        Json args=Json::object();
        if (p.getBool("off")) args.set("off",Json::fromBool(true));
        else for (const char* key:{"time","clouds","storm"}) if (p.has(key)) {
            const double v=p[key].toDouble(-1);
            if (!p[key].isNumber() || !(v>=0 && v<=1)) throw std::runtime_error(std::string(key)+" must be between 0 and 1");
            args.set(key,Json::number(v));
        }
        return panelAction("lighting","view_lighting",args,p.getBool("off")?"Weather preview closing":"Weather preview in Lighting");
}
Json fx_preview(const Json& p){
        Json args=Json::object();
        if (p.getBool("stop")) {args.set("stop",Json::fromBool(true));return panelAction("effects","fx_preview",args,"Effect preview closing");}
        const auto effect=p.getStr("effect");
        if (effect.empty() || effect=="fx") throw std::runtime_error("'effect' must be an effect name (fx_list)");
        Json read=Json::object();read.set("name",Json::string(effect));
        const auto file=session_->workspace().call("fx_get",read);
        if (file.has("error")) throw std::runtime_error(file.getStr("error"));
        if (file.has("parseError")) throw std::runtime_error("fx/"+effect+".json: "+file.getStr("parseError"));
        args.set("effect",Json::string(effect));
        for (const char* key:{"loop","moving"}) if (p.has(key)) {
            if (p[key].type()!=Json::Type::Bool) throw std::runtime_error(std::string(key)+" must be boolean");
            args.set(key,p[key]);
        }
        if (p.has("speed")) {
            const double v=p["speed"].toDouble(-1);
            if (!p["speed"].isNumber() || !(v>=.1 && v<=2)) throw std::runtime_error("speed must be between 0.1 and 2");
            args.set("speed",Json::number(v));
        }
        if (p.has("quality")) {
            const auto q=p.getStr("quality");
            if (q!="off" && q!="low" && q!="medium" && q!="high") throw std::runtime_error("quality: off, low, medium or high");
            args.set("quality",Json::string(q));
        }
        for (const char* legacy:{"x","y","z","scale","color","advance","freeze","pitch","distance"})
            if (p.has(legacy)) throw std::runtime_error(std::string("'")+legacy+"' was an ImGui editor option; the Studio Effects preview plays at its own origin (loop, moving, speed, quality)");
        return panelAction("effects","fx_preview",args,"Effect "+effect+" playing in Effects");
}
Json material_preview(const Json& p){
        Json args=Json::object();
        if (p.has("material")) {
            if (!p["material"].isString()) throw std::runtime_error("material must be a library material name; save inline materials with material_set first");
            const auto name=p.getStr("material");
            if (!editor::loadMaterialLibrary(session_->workspace())[name].isObject()) throw std::runtime_error("unknown material (material_list)");
            args.set("material",Json::string(name));
        }
        if (p.has("shape")) throw std::runtime_error("'shape' was an ImGui editor option; the Studio Materials preview uses its own mesh");
        return panelAction("materials","material_preview",args,"Material preview in Materials");
}
Json shader_graph_preview(const Json& p){
        auto& ws=session_->workspace();
        Json args=Json::object();
        if (p.has("graph")) {
            if (!p["graph"].isObject()) throw std::runtime_error("graph must be an object");
            Json check=Json::object();check.set("graph",p["graph"]);
            const auto valid=ws.call("shader_graph_validate",check);
            if (valid.has("error")) throw std::runtime_error(valid.getStr("error"));
            if (valid.has("ok") && !valid.getBool("ok")) throw std::runtime_error("invalid shader graph: "+valid.dump(-1));
            args.set("graph",p["graph"]);
        } else {
            const auto name=p.getStr("name");
            if (name.empty()) throw std::runtime_error("give name (shader_graph_list) or graph");
            Json read=Json::object();read.set("name",Json::string(name));
            const auto asset=ws.call("shader_graph_get",read);
            if (asset.has("error")) throw std::runtime_error(asset.getStr("error"));
        }
        if (p.has("name")) args.set("name",Json::string(p.getStr("name")));
        shaderGraphReport_=Json();
        return panelAction("shader_graph","shader_graph_preview",args,"Shader graph opening in Shader Graph");
}
Json device_set(const Json& p){
auto device=Dev{};
        if (p.has("device")) {
            if (!p["device"].isString()) throw std::runtime_error("device must be a preset id (device_list) or 'none'");
            device.id=p.getStr("device");
            if (!editor::findDevice(device.id)) throw std::runtime_error("unknown device (see device_list)");
        }
        if (p.has("orientation")) {
            const auto orientation=p.getStr("orientation");
            if (orientation!="portrait" && orientation!="landscape") throw std::runtime_error("orientation: portrait or landscape");
            device.landscape=orientation=="landscape";
        }
        if (p.has("safeArea")) {
            if (p["safeArea"].type()!=Json::Type::Bool) throw std::runtime_error("safeArea must be boolean");
            device.safeArea=p["safeArea"].boolean();
        }
        return str(device.id+(device.landscape?"L":"P")+(device.safeArea?"S":""));}
Json nature(const Json& p,bool showcase,Target* target,std::optional<int> live,Settings settings){
    const bool wasEnabled=settings.enabled;
    for (const char* key:{"enabled","playing","grass","flames","sound","reset"})
        if (p.has(key) && p[key].type()!=Json::Type::Bool) throw std::invalid_argument(std::string("Expected boolean: ")+key);
    auto number=[&](const char* key,double initial,double lo,double hi,bool integer=false){
        if (!p.has(key)) return initial;
        const double v=p[key].toDouble();
        if (!p[key].isNumber() || !std::isfinite(v) || (integer && v!=std::floor(v)))
            throw std::invalid_argument(std::string("Invalid nature setting: ")+key);
        if (showcase && (v<lo || v>hi)) throw std::invalid_argument(std::string("Out of range: ")+key);
        return std::clamp(v,lo,hi);
    };
    Json displayPatch=Json::object();
    bool showNature=target?target->showNature && settings.enabled:false;
    if (showcase) {
        for (const char* key:{"forest","hierarchical","horizon","nature"})
            if (p.has(key) && p[key].type()!=Json::Type::Bool) throw std::invalid_argument(std::string("Expected boolean: ")+key);
        for (const char* key:{"forest","hierarchical","horizon","treeGeometry","lodScale"})
            if (p.has(key)) displayPatch.set(key,p[key]);
        if (p.has("debug")) displayPatch.set("forestMask",p["debug"]);
        if (p.has("grassQuality")) displayPatch.set("quality",p["grassQuality"]);
        // Validate the full display patch before replacing a simulation or changing playback.
        
        
        if (p.has("grassMeadow")) {
            const auto& value=p["grassMeadow"];
            if (!value.isString() && !value.isObject()) throw std::invalid_argument("Expected grass meadow preset or object");
            auto meadow=value.isString()?value.str():value.dump(0);
            if (meadow.empty()) meadow="auto";
            
            settings.grassMeadow=meadow;
        }
        showNature=p.getBool("nature",showNature);
        settings.enabled=showNature || p.getBool("forest",target && target->forestEnabled);
    } else settings.enabled=p.getBool("enabled",settings.enabled);
    settings.playing=p.getBool("playing",settings.playing);
    settings.grass=p.getBool("grass",settings.grass);
    settings.flames=p.getBool("flames",settings.flames);
    settings.sound=p.getBool("sound",settings.sound);
    settings.speed=float(number("speed",settings.speed,0,8));
    settings.volume=float(number("volume",settings.volume,0,1));
    settings.windSpeed=float(number("windSpeed",settings.windSpeed,0,60));
    settings.windDirectionDeg=float(number("windDirection",settings.windDirectionDeg,-360,360));
    settings.previewCellMeters=int(number("cellMeters",settings.previewCellMeters,0,64,true));
    settings.humidity=float(number("humidity",settings.humidity,0,1));
    settings.shoreSandMeters=float(number("shoreSand",settings.shoreSandMeters,0,40));
    const int steps=int(number("advanceTicks",0,0,600,true));
    const auto& at=p["ignite"];
    if (p.has("ignite") && (!at["x"].isNumber() || !at["z"].isNumber() ||
        std::abs(at["x"].toDouble())>1e9 || std::abs(at["z"].toDouble())>1e9))
        throw std::invalid_argument("Ignition requires world coordinates x and z.");
    if (p.has("ignite") || steps) {
        if (live) throw std::runtime_error("The running game's PHYSIS is read-only.");
        if (!settings.enabled) throw std::runtime_error("Enable the nature preview first.");
    }
return str((settings.enabled?"E":"")+std::string(settings.playing?"P":"")+(settings.grass?"G":"")+(settings.flames?"F":"")+(settings.sound?"S":"")+(showNature?"N":"")+(wasEnabled?"w":"")+
    std::to_string(settings.speed)+" "+std::to_string(settings.volume)+" "+std::to_string(settings.windSpeed)+" "+std::to_string(settings.windDirectionDeg)+" "+std::to_string(settings.humidity)+" "+std::to_string(settings.shoreSandMeters)+" "+std::to_string(settings.previewCellMeters)+" "+std::to_string(steps)+settings.grassMeadow+displayPatch.dump(-1)+at.dump(-1));}
Json transform(const Commit* commit){
    using Tool = Commit::TransformTool;
    const bool unchanged = !commit ||
        (commit->tool == Tool::Move && std::abs(commit->move.x) + std::abs(commit->move.y) + std::abs(commit->move.z) < 1e-4f) ||
        (commit->tool == Tool::Rotate && (!std::isfinite(commit->degrees) || std::abs(commit->degrees) < 1e-3f)) ||
        (commit->tool == Tool::Scale && (!std::isfinite(commit->factor) || std::abs(commit->factor - 1.0f) < 1e-4f));
    if (unchanged) return Json();
    // Read current Transform values through the same inspector API the UI uses, then
    // write ONE undoable studio.setProperties (y promotes legacy units; lights use height).
    Json params = Json::object();
    params.set("entityId", Json::string(commit->id));
    const auto inspected = request("studio.inspect", params);
    Json colliderScope;
    std::map<std::string, double> current;
    for (const auto& component : inspected["result"]["components"].items()) {
        const bool box=component.getStr("id")=="OrientedBoxCollider" && commit->tool!=Tool::Move;
        if(box)colliderScope=component["scope"];
        if (!box && component.getStr("id") != "Transform") continue;
        for (const auto& field : component["properties"].items())
            if (field.getBool("editable", true) && field["value"].isNumber()) current[field.getStr("key")] = field["value"].toDouble();
    }
    Json values = Json::object();
    auto add = [&](std::initializer_list<const char*> keys, auto apply, int digits) {
        for (const char* key : keys) if (current.count(key)) { values.set(key, Json::number(apply(current[key]), digits)); return; }
    };
    if (commit->tool == Tool::Move) {
        const float d[3] = {commit->move.x, commit->move.y, commit->move.z};
        if (std::abs(d[0]) > 1e-5f) add({"x"}, [&](double v) { return v + d[0]; }, 4);
        if (std::abs(d[1]) > 1e-5f) add({"y", "height"}, [&](double v) { return v + d[1]; }, 4);
        if (std::abs(d[2]) > 1e-5f) add({"z"}, [&](double v) { return v + d[2]; }, 4);
        // Surface snap: the moved object rests on the terrain at its new spot.
        if (surfaceSnap_ && commit->id.rfind("entity:", 0) == 0 && current.count("x") && current.count("z") && current.count("y")) {
            const auto& ws = session_->workspace();
            const float nx = float(current["x"] + d[0]), nz = float(current["z"] + d[2]);
            values.set("y", Json::number(double(terrainPreviewHeight(ws.map.data, nx, nz, float(ws.project.rules.levelHeight.toDouble()))), 4));
        }
    } else if (commit->tool == Tool::Rotate && commit->axis >= 0 && commit->axis < 3) {
        static const char* keys[3] = {"rotationX", "rotationY", "rotationZ"};
        add({keys[commit->axis]}, [&](double v) { return std::remainder(v + double(commit->degrees), 360.0); }, 3);
    } else if (commit->tool == Tool::Scale) {
        static const char* keys[3] = {"scaleX", "scaleY", "scaleZ"};
        for (int a = 0; a < 3; ++a) if (commit->axis == 3 || commit->axis == a || (commit->axis >= 4 && commit->axis - 4 != a))
            add({keys[a]}, [&](double v) { return std::clamp(v * double(commit->factor), 0.001, 10000.0); }, 4);
    }
return values;}
Json orbit(const Json& params){
        if(!params["target"].isArray()||params["target"].size()!=3||params["ortho"].type()!=Json::Type::Bool)
            throw std::runtime_error("Camera target and orthographic flag required");
        const auto bounded=[](const Json& j,double lo,double hi){
            if(!j.isNumber())throw std::runtime_error("Numeric camera field required");
            const double v=j.toDouble();
            if(!std::isfinite(v)||v<lo||v>hi)throw std::runtime_error("Camera field out of range");
            return float(v);
        };
        CameraState camera;
        camera.target={bounded(params["target"][0],-8192,8192),bounded(params["target"][1],-8192,8192),bounded(params["target"][2],-8192,8192)};
        camera.distance=bounded(params["distance"],2,8192);
        camera.yaw=std::remainder(bounded(params["yaw"],-1000,1000),6.28318530718f);
        camera.pitch=bounded(params["pitch"],-1.5707963,1.5707963);camera.ortho=params.getBool("ortho");
Json a=Json::array();for(float v:{camera.target.x,camera.target.y,camera.target.z,camera.distance,camera.yaw,camera.pitch,camera.ortho?1.f:0.f})a.push(Json::number(double(v),6));return a;}
Json capture(const Json& params){
    const Json& raw=params["maxSide"];
    if(!raw.isNull() &&
       (!raw.isNumber()||raw.numberLiteral().find_first_of(".eE-")!=std::string::npos||
        raw.integer(0)<128||raw.integer(0)>768))
        throw std::runtime_error("FX snapshot maxSide must be an integer in 128..768");
    if(!params["requireReplayReady"].isNull() &&
       params["requireReplayReady"].type()!=Json::Type::Bool)
        throw std::runtime_error("requireReplayReady must be boolean");
    const bool requireReplayReady=params.getBool("requireReplayReady");
    const int maxSide=int(raw.isNull()?512:raw.integer());
return num(maxSide*2+requireReplayReady);}
};
