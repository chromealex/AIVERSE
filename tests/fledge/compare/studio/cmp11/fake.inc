struct Fake{bool forestEnabled=false,hierarchical=true;std::string treeGeometry="auto";bool forestHorizon=false;float forestLodScale=1;bool forestFramed=false;
render::wind::WindDebugView forestMask{};float yaw=.6f,pitch=.55f,distance=20;editor::PhysisSceneOverlayState overlay;Json presentation=Json::object();struct{editor::PhysisNaturePreviewSettings settings;}preview;
    Json displayStatus() const {
        auto status=presentation;
        status.set("horizon",Json::fromBool(forestHorizon));
        status.set("lodScale",Json::number(double(forestLodScale)));
        status.set("treeGeometry",Json::string(treeGeometry));
        status.set("hierarchical",Json::fromBool(hierarchical));
        status.set("forestMask",Json::string(windDebugName(forestMask)));
        status.set("forest",Json::fromBool(forestEnabled));
        status.set("overlayRadius",Json::number(int64_t(overlay.radiusCells)));
        status.set("overlayStride",Json::number(int64_t(overlay.stride)));
        status.set("overlayAlpha",Json::number(double(overlay.alpha)));
        status.set("overlayVolumes",Json::fromBool(overlay.drawVolumes));
        status.set("fieldOverlay",Json::fromBool(overlay.enabled));
        status.set("igniteOnClick",Json::fromBool(preview.settings.igniteOnClick));
        status.set("quality",Json::number(int64_t(preview.settings.grassQuality)));
        status.set("volume",Json::number(double(preview.settings.volume)));
        status.set("grass",Json::fromBool(preview.settings.grass));
        status.set("flames",Json::fromBool(preview.settings.flames));
        status.set("sound",Json::fromBool(preview.settings.sound));
        return status;
    }

    void setOld(const Json& params) {
        for (const char* key:{"forest","horizon","hierarchical","grass","flames","sound","igniteOnClick","fieldOverlay","overlayVolumes"})
            if (params.has(key) && params[key].type()!=Json::Type::Bool)
                throw std::runtime_error("Invalid nature presentation setting");
        const double quality=params["quality"].toDouble(preview.settings.grassQuality);
        const double volume=params["volume"].toDouble(preview.settings.volume);
        if ((params.has("quality") && !params["quality"].isNumber()) || !std::isfinite(quality) ||
            quality!=std::floor(quality) || quality<0 || quality>2 ||
            (params.has("volume") && !params["volume"].isNumber()) || !std::isfinite(volume) || volume<0 || volume>1)
            throw std::runtime_error("Invalid grass quality or preview volume.");
        const auto layer=params.getInt("layer",int(overlay.layer));
        const auto palette=params.getInt("palette",int(overlay.palette));
        if (layer<0 || layer>int(physis::DiagnosticLayer::LocalFloodMeters) ||
            palette<0 || palette>int(physis::DebugPalette::Ocean))
            throw std::runtime_error("Unknown diagnostic field or palette.");
        const auto setting=[&](const char* name,double current,double min,double max,bool integral){
            if (!params.has(name)) return current;
            const double value=params[name].toDouble();
            if (!params[name].isNumber() || !std::isfinite(value) || value<min || value>max ||
                (integral && value!=std::floor(value)))
                throw std::runtime_error(std::string("Invalid diagnostic setting: ")+name);
            return value;
        };
        const auto radius=setting("overlayRadius",overlay.radiusCells,6,24,true);
        const auto stride=setting("overlayStride",overlay.stride,1,4,true);
        const auto alpha=setting("overlayAlpha",overlay.alpha,.1,.8,false);
        const auto lodScale=setting("lodScale",forestLodScale,.25,4,false);
        const auto geometry=params.getStr("treeGeometry",treeGeometry);
        if (params.has("treeGeometry") && (!params["treeGeometry"].isString() ||
            (geometry!="auto" && geometry!="merged" && geometry!="perBranch")))
            throw std::invalid_argument("Tree geometry must be auto, merged or perBranch");
        if (params.has("forestMask")) forestMask=was::parseWindDebugView(params["forestMask"]);
        treeGeometry=geometry;
        if (params.has("hierarchical")) hierarchical=params.getBool("hierarchical");
        forestLodScale=float(lodScale);
        if (params.has("horizon")) forestHorizon=params.getBool("horizon");
        if (params.has("forest")) {
            forestEnabled=params.getBool("forest");
            if (forestEnabled && !forestFramed) {
                // Start above the canopy, within the near forest preview's culling range.
                distance=std::max(distance,48.f);
                pitch=std::max(pitch,1.25f);
                forestFramed=true;
            }
        }
        overlay.radiusCells=int(radius);
        overlay.stride=int(stride);
        overlay.alpha=float(alpha);
        if (params.has("overlayVolumes")) overlay.drawVolumes=params.getBool("overlayVolumes");
        if (params.has("fieldOverlay")) overlay.enabled=params.getBool("fieldOverlay");
        if (layer!=int(overlay.layer) || palette!=int(overlay.palette)) overlay.dirty=true;
        overlay.layer=static_cast<physis::DiagnosticLayer>(layer);
        overlay.palette=static_cast<physis::DebugPalette>(palette);
        preview.settings.grassQuality=int(quality);
        preview.settings.volume=float(volume);
        if (params.has("igniteOnClick")) preview.settings.igniteOnClick=params.getBool("igniteOnClick");
        if (params.has("grass")) preview.settings.grass=params.getBool("grass");
        if (params.has("flames")) preview.settings.flames=params.getBool("flames");
        if (params.has("sound")) preview.settings.sound=params.getBool("sound");
    }

    void setNew(const Json& params) {
        const Json given=natureStep("display","patch",params); // only what was given, and right
        const auto flag=[&](const char* key,bool& to){if(given.has(key))to=given.getBool(key);};
        const auto whole=[&](const char* key,int& to){if(given.has(key))to=int(given.getInt(key));};
        const auto number=[&](const char* key,float& to){if(given.has(key))to=float(given[key].toDouble());};
        if (given.has("forestMask")) forestMask=render::wind::WindDebugView(given.getInt("forestMask"));
        treeGeometry=given.getStr("treeGeometry",treeGeometry);
        flag("hierarchical",hierarchical);
        number("lodScale",forestLodScale);
        flag("horizon",forestHorizon);
        flag("forest",forestEnabled);
        if (given.has("forest") && forestEnabled && !forestFramed) {
            // Start above the canopy, within the near forest preview's culling range.
            distance=std::max(distance,48.f);
            pitch=std::max(pitch,1.25f);
            forestFramed=true;
        }
        whole("overlayRadius",overlay.radiusCells);
        whole("overlayStride",overlay.stride);
        number("overlayAlpha",overlay.alpha);
        flag("overlayVolumes",overlay.drawVolumes);
        flag("fieldOverlay",overlay.enabled);
        int layer=int(overlay.layer),palette=int(overlay.palette);
        whole("layer",layer);
        whole("palette",palette);
        if (layer!=int(overlay.layer) || palette!=int(overlay.palette)) overlay.dirty=true;
        overlay.layer=static_cast<physis::DiagnosticLayer>(layer);
        overlay.palette=static_cast<physis::DebugPalette>(palette);
        whole("quality",preview.settings.grassQuality);
        number("volume",preview.settings.volume);
        flag("igniteOnClick",preview.settings.igniteOnClick);
        flag("grass",preview.settings.grass);
        flag("flames",preview.settings.flames);
        flag("sound",preview.settings.sound);
    }

};
