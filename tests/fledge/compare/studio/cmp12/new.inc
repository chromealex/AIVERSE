
template<class Brush,class Fn> static void eachBrushSetting(Brush& b,const Fn& fn) {
    fn("armed",b.armed);fn("kind",b.kind);fn("op",b.op);fn("radius",b.radius);fn("strength",b.strength);fn("terrainGrid",b.terrainGrid);
    fn("targetHeight",b.targetHeight);fn("pickHeight",b.pickHeight);fn("sparseMode",b.sparseMode);fn("chunkMetres",b.chunkMetres);
    fn("depthCm",b.depthCm);fn("stamp",b.stamp);fn("angle",b.angle);fn("hardness",b.hardness);fn("stampHeight",b.stampHeight);fn("seed",b.seed);
    fn("layer",b.layer);fn("fieldPlayer",b.fieldPlayer);fn("fixedTile",b.fixedTile);fn("regionBorders",b.regionBorders);
    fn("regionLetter",b.regionLetter);fn("tile",b.tile);fn("field",b.field);fn("fieldMode",b.fieldMode);fn("value",b.value);fn("type",b.type);
    fn("owner",b.owner);fn("count",b.count);fn("spread",b.spread);fn("roadType",b.roadType);fn("width",b.width);fn("caveMode",b.caveMode);
    fn("caveY",b.caveY);fn("caveDepth",b.caveDepth);fn("caveSurface",b.caveSurface);fn("scatterTypes",b.scatterTypes);fn("density",b.density);
    fn("spacing",b.spacing);fn("maxSlope",b.maxSlope);fn("minHeight",b.minHeight);fn("maxHeight",b.maxHeight);fn("scaleMin",b.scaleMin);
    fn("scaleMax",b.scaleMax);fn("randomYaw",b.randomYaw);fn("scatterErase",b.scatterErase);
}
static Json brushJson(const Base::SceneBrush& brush) {
    Json out=Json::object();
    eachBrushSetting(brush,[&](const char* name,const auto& v){
        using T=std::decay_t<decltype(v)>;
        if constexpr(std::is_same_v<T,bool>)out.set(name,Json::fromBool(v));
        else if constexpr(std::is_same_v<T,std::string>)out.set(name,str(v));
        else if constexpr(std::is_same_v<T,double>)out.set(name,editor::exactNumber(v));
        else if constexpr(std::is_integral_v<T>)out.set(name,num(int64_t(v)));
        else{Json list=Json::array();for(const auto& t:v)list.push(str(t));out.set(name,std::move(list));}
    });
    return out;
}
static Base::SceneBrush brushFrom(Base::SceneBrush brush,const Json& given) {
    eachBrushSetting(brush,[&](const char* name,auto& v){
        using T=std::decay_t<decltype(v)>;
        const auto& from=given[name];
        if constexpr(std::is_same_v<T,bool>)v=from.boolean();
        else if constexpr(std::is_same_v<T,std::string>)v=from.str();
        else if constexpr(std::is_same_v<T,double>)v=from.toDouble();
        else if constexpr(std::is_integral_v<T>)v=T(from.integer());
        else{v.clear();for(const auto& t:from.items())v.push_back(t.str());}
    });
    return brush;
}

static Json regionFacts(const editor::DocEntity& e) {
    Json out=Json::object();
    const auto& components=e.extra["components"];
    out.set("x",num(int64_t(std::llround(double(e.x)*100.))));out.set("z",num(int64_t(std::llround(double(e.z)*100.))));
    out.set("area",components["EvolveArea"]);out.set("region",Json::fromBool(components["EvolveRegion"].isObject()));
    out.set("surface",Json::fromBool(e.at.isObject()));out.set("gizmo",e.extra["worldProcessGizmo"]);
    return out;
}
struct S : Base {
std::vector<int> dummy;
void editRegions(const std::vector<std::pair<size_t,Json>>& areas) {
    ws_.map.beginEdit();
    for(const auto& [index,area]:areas){
        auto& extra=ws_.map.data.entities[index].extra;
        Json components=extra["components"];
        components.set("EvolveArea",area);extra.set("components",std::move(components));
    }
    ws_.map.touched();
}
// Several regions in one step of the history, or an error and no change.
Json regionsTogether(const char* step,const Json& params) {
    Json objects=Json::array();
    std::vector<size_t> at;
    const auto& ids=params["entityIds"];
    for(size_t i=0;i<ids.size() && i<256;++i){
        const auto id=ids[i].str();
        Json o=Json::object();
        const bool locked=lockedIds().contains(id)||hiddenIds().contains(id);
        if(!locked && id.starts_with("entity:@"))try{
            at.push_back(size_t(indexFor(id)));
            o=regionFacts(ws_.map.data.entities[at.back()]);
        }catch(const std::exception& e){o.set("wrong",str(e.what()));}
        o.set("id",ids[i]);o.set("locked",Json::fromBool(locked));
        objects.push(std::move(o));
    }
    Json asked=Json::object();
    asked.set("params",params);asked.set("objects",std::move(objects));
    const Json areas=fledge::editorStep("studio_regions",step,asked)["result"]["areas"];
    std::vector<std::pair<size_t,Json>> edits;
    for(size_t i=0;i<areas.size();++i)edits.emplace_back(at.at(i),areas[i]);
    if(!edits.empty())editRegions(edits);
    return num(int64_t(ids.size()));
}

Json brush(const Json& params){Json reply=Json::object();
            Json asked=Json::object();
            asked.set("brush",brushJson(brush_));asked.set("params",params);
            asked.set("players",num(int64_t(ws_.map.data.players.size())));
            for(const auto& t:params["scatterTypes"].items())
                if(t.isString() && ws_.project.rules.findType(t.str())<0){asked.set("unknown",t);break;}
            asked.set("planet",Json::fromBool(ws_.map.data.planet()));asked.set("world",Json::fromBool(ws_.map.data.worldSpace));
            asked.set("project",str(ws_.project.dir));asked.set("map",str(ws_.map.path.empty()?"":ws_.relative(ws_.map.path)));
            int caverns=0;
            for(const auto& op:ws_.ops())caverns+=op.name=="terraweave_caverns_paint"||op.name=="terraweave_caverns_pick";
            asked.set("caverns",Json::fromBool(caverns==2));
            auto next=brushFrom(brush_,fledge::editorStep("studio_brush","set",asked)["result"]);
            if(next.armed && next.kind=="caverns" && ws_.map.data.planet()){
                (void)editor::planet_caves::read(ws_.map.data);
                next.caveRegionId=editor::planet_caves::activeRegionId(ws_.map.data);
            }
            brush_=std::move(next);

return reply["result"];}
Json sceneBrushJson() const {
    const auto& map=ws_.map.data;
    const auto& sparse=map.extra["terraweaveSparse"];
    Json facts=Json::object();
    facts.set("planet",Json::fromBool(map.planet()));
    if(brush_.kind=="paint"){
        game::TerrainLook look;
        game::applyTerrainLook(look,ws_.project.rulesJson["terrain"]);
        game::applyTerrainLook(look,ws_.project.manifest["terrain"]);
        Json names=Json::array();
        for(const auto& layer:look.layers)names.push(str(layer.id));
        facts.set("layerNames",std::move(names));
    }
    facts.set("detailScale",num(int64_t(map.detailScale)));
    facts.set("chunkMetres",num(sparse.getInt("chunkMetres",brush_.chunkMetres)));
    facts.set("sparseChunks",num(int64_t(sparse["chunks"].size())));
    Json asked=Json::object();
    asked.set("brush",brushJson(brush_));asked.set("facts",std::move(facts));
    return fledge::editorStep("studio_brush","view",asked)["result"];
}
Json resize(const Json& params){Json reply=Json::object();
reply.set("result",regionsTogether("resize",params));
return reply["result"];}
Json move(const Json& params){Json reply=Json::object();
reply.set("result",regionsTogether("move",params));
return reply["result"];}
Json areaSet(const Json& params){Json reply=Json::object();
            // Exactly one MapDoc Undo snapshot for one final gizmo release.
            // Runtime EVOLVE region bounds are not inferred from this visual radius.
            const std::string entityId=params.getStr("entityId");
            const std::string area=params.getStr("componentId");
            const std::string key=params.getStr("key");
            if(entityId.rfind("entity:@",0)!=0)
                throw std::runtime_error("World-process resize requires stable map ID");
            if(lockedIds().contains(entityId)||hiddenIds().contains(entityId))
                throw std::runtime_error("World-process resize requires an editable entity");
            const int index=indexFor(entityId);
            const auto& source=ws_.map.data.entities[size_t(index)];
            if(params.has("expectedRevision")&&
               (!params["expectedRevision"].isNumber()||params["expectedRevision"].integer(-1)!=int64_t(ws_.map.revision)))
                throw std::runtime_error("Stale world-process edit revision");
            if((area=="EvolveArea"&&(key=="bounds"||key=="halfWidthCm"||key=="halfDepthCm"||key=="offsetXcm"||key=="offsetZcm"))||
               (area=="EvolveRegion"&&key=="radiusMetres")){
                Json asked=regionFacts(source);
                asked.set("params",params);asked.set("planet",Json::fromBool(ws_.map.data.planet()));
                const Json next=fledge::editorStep("studio_regions","set",asked)["result"];
                if(next.has("area"))editRegions({{size_t(index),next["area"]}});
                else if(next.has("radius")){
                    ws_.map.beginEdit();
                    auto& extra=ws_.map.data.entities[size_t(index)].extra;
                    Json meta=extra["worldProcessGizmo"].isObject()?extra["worldProcessGizmo"]:Json::object();
                    meta.set("radiusMetres",next["radius"]);extra.set("worldProcessGizmo",std::move(meta));
                    ws_.map.touched();
                }
}else throw std::runtime_error("Unsupported world-process gizmo edit");
return reply["result"];}
Json rulesDocument(const std::string& method,const Json& params){Json reply=Json::object();
            if (ws_.project.dir.empty()) throw std::runtime_error("Open a project first");
            const auto section=params.getStr("section");
            const auto step=[&](const char* name,Json asked){
                asked.set("section",str(section));asked.set("actor",Json::fromBool(ws_.project.actorSession()));
                return fledge::editorStep("studio_rules",name,asked)["result"];
            };
            step("known",Json::object());
            const auto readSection=[&](){
                Json asked=Json::object();
                if(section!="actorMovement" && section!="actorSimulation"){
                    if(section=="document")return ws_.project.rulesJson;
                    asked.set("rules",ws_.project.rulesJson);
                    return step("section",std::move(asked));
                }
                const auto config=actor::readConfig(ws_.project.rulesJson);
                if(section=="actorMovement"){
                    asked.set("speed",Json::number(config.motor.speed));asked.set("sprintSpeed",Json::number(config.motor.sprintSpeed));
                    return asked;
                }
                asked.set("tickRate",num(config.tickRate));asked.set("snapshotRate",num(config.snapshotRate));
                asked.set("maxPlayers",num(config.maxPlayers));
                return asked;
            };
            Json current=readSection();
            if(method=="studio.rulesDocumentSave"){
                if(params.getStr("projectPath")!=ws_.project.dir || params.getStr("original")!=current.dump())
                    throw std::runtime_error("The project or rules changed. Reload this section before saving.");
                Json asked=Json::object();
                asked.set("current",std::move(current));asked.set("value",params["value"]);
                asked.set("players",num(int64_t(ws_.map.data.extra["players"].size())));
                if(section=="global")asked.set("rules",ws_.project.rulesJson);
                const Json change=step("save",std::move(asked));
                if(change.has("op"))runChange(ws_,change);
                current=readSection();
            }
            Json out=Json::object();out.set("text",str(current.dump()));reply.set("result",std::move(out));
return reply["result"];}
Json rulesSet(const Json& params){Json reply=Json::object();
                runChange(ws_,fledge::editorStep("studio_rules","field",params)["result"]);

return reply["result"];}
Json stats(const Json& params){Json reply=Json::object();
            if (ws_.project.dir.empty()) throw std::runtime_error("Open a project first");
            const auto& d=ws_.map.data;
            std::map<std::string,int64_t> byType;std::map<int,int64_t> byOwner;
            for (const auto& e:d.entities){++byType[e.type];++byOwner[e.owner];}
            Json asked=Json::object(),types=Json::object(),owners=Json::array(),players=Json::array();
            for (const auto& [t,n]:byType)types.set(t,num(n));
            for (const auto& [o,n]:byOwner){Json row=Json::array();row.push(num(int64_t(o)));row.push(num(n));owners.push(std::move(row));}
            for (const auto& p:d.players)players.push(str(p.name));
            asked.set("types",std::move(types));asked.set("owners",std::move(owners));asked.set("players",std::move(players));
            const Json counts=fledge::editorStep("studio_rules","counts",asked)["result"];
            Json out=Json::object();
            out.set("types",counts["types"]);out.set("owners",counts["owners"]);
return out;}
Json estimate(const Json& rep){Json out=Json::object();
    Json asked=Json::object();
    asked.set("files",rep["files"]);
    Json files=fledge::editorStep("studio_rules","heaviest",asked)["result"],first=Json::array();
    for (size_t i = 0; i < files.size() && i < 25; ++i) first.push(files[i]);
    out.set("heaviest", std::move(first));
    out.set("files",std::move(files));
    return out;
}Json keep(const Json& params){Json reply=Json::object();
            // Play → map: positions and resource amounts of map entities as the running game has them now,
            // optionally removing the ones that died. Matched by index AND type (a map edited during play
            // is not touched where they disagree). One History step "Keep play changes".
            const auto& map=ws_.map.data;
            const bool dryRun=params.getBool("dryRun");
            Json asked=Json::object(),objects=Json::array(),roads=Json::array();
            std::set<int64_t> named;
            for (const auto& st:params["entities"].items()) {
                const int64_t i=st["index"].integer(-1);
                if (i<0 || i>=int64_t(map.entities.size()) || !named.insert(i).second) continue;
                const auto& e=map.entities[size_t(i)];
                Json row=Json::array();
                row.push(num(i));row.push(str(e.type));
                for (const float v:{e.x,e.z,e.amount}) row.push(editor::exactNumber(double(v)));
                objects.push(std::move(row));
            }
            if (params.getBool("removeDead")) for (const auto& [a,b]:map.roads) {
                Json row=Json::array();row.push(num(int64_t(a)));row.push(num(int64_t(b)));roads.push(std::move(row));
            }
            asked.set("params",params);asked.set("objects",std::move(objects));asked.set("roads",std::move(roads));
            asked.set("count",num(int64_t(map.entities.size())));asked.set("spawns",map.extra["spawns"]);
            asked.set("actors",Json::fromBool(ws_.project.actorSession() && map.worldSpace));
            const Json kept=fledge::editorStep("studio_play","keep",asked)["result"];
            const auto& spawn=kept["spawn"];
            bool spawnMoved=false;
            for (size_t axis=0;axis<spawn["after"].size();++axis) spawnMoved|=spawn["before"][axis].fx()!=spawn["after"][axis].fx();
            const auto &places=kept["places"],&amounts=kept["amounts"],&dead=kept["dead"];
            const auto moved=kept["moved"].integer()+spawnMoved;
            if (!dryRun && (spawnMoved || places.size() || amounts.size() || dead.size())) {
                ws_.map.beginEdit();
                auto& d=ws_.map.data;
                if (spawnMoved) {
                    auto points=d.extra["spawns"];
                    points.at(size_t(spawn["slot"].integer()-1))=spawn["after"];
                    d.extra.set("spawns",std::move(points));
                }
                for (const auto& row:places.items()) {
                    auto& e=d.entities[size_t(row[size_t(0)].integer())];
                    e.x=float(row[size_t(1)].toDouble());e.z=float(row[size_t(2)].toDouble());
                    if (e.extra["components"]["Transform"].isObject()) {
                        Json comps=e.extra["components"],tr=comps["Transform"];
                        tr.set("x",Json::number(double(e.x),3));tr.set("z",Json::number(double(e.z),3));
                        comps.set("Transform",std::move(tr));e.extra.set("components",std::move(comps));
                    }
                }
                for (const auto& row:amounts.items()) d.entities[size_t(row[size_t(0)].integer())].amount=float(row[size_t(1)].toDouble());
                if (dead.size()) {
                    std::set<size_t> gone;
                    for (const auto& i:dead.items()) gone.insert(size_t(i.integer()));
                    size_t index=0;
                    std::erase_if(d.entities,[&](const auto&){return gone.contains(index++);});
                    d.roads.clear();
                    for (const auto& r:kept["roads"].items()) d.roads.push_back({int(r[size_t(0)].integer()),int(r[size_t(1)].integer())});
                    clearSelection();dropOrdinalFlags();
                }
                ws_.map.touched();
                ws_.log("studio","Keep play changes: "+std::to_string(moved)+" moved, "+kept["refilled"].numberLiteral()+" amounts, "+std::to_string(dead.size())+" removed");
            }
            Json out=Json::object();
            if (spawn.isObject()) out.set("spawn",spawn);
            out.set("moved",num(moved));out.set("amounts",kept["refilled"]);out.set("removed",num(int64_t(dead.size())));
            out.set("skipped",kept["skipped"]);if(!dryRun)out.set("snapshot",snapshot());
            reply.set("result",std::move(out));

return reply["result"];}
};
