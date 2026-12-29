inline render::wind::WindDebugView parseWindDebugView(const Json& value) {
    const std::string v = value.str();
    using V = render::wind::WindDebugView;
    if (v == "off") return V::Off;
    else if (v == "parts") return V::Parts;
    else if (v == "depth") return V::Depth;
    else if (v == "weight") return V::Weight;
    else if (v == "skeleton") return V::Skeleton;
    else throw std::invalid_argument("Wind 'debug' must be off|parts|depth|weight|skeleton");
}

// Atomic: validates every field before changing state.
inline void applyStudioWindPatch(StudioWindState& s, const Json& patch) {
    if (!patch.isObject()) throw std::invalid_argument("Wind patch must be an object");
    StudioWindState next = s;
    for (const auto& [key, value] : patch.members()) {
        const auto number = [&](float lo, float hi) {
            if (!value.isNumber()) throw std::invalid_argument("Wind '" + key + "' must be a number");
            const double v = value.toDouble();
            if (!std::isfinite(v) || v < lo || v > hi)
                throw std::invalid_argument("Wind '" + key + "' out of range");
            return float(v);
        };
        if (key == "enabled") {
            if (value.type() != Json::Type::Bool) throw std::invalid_argument("Wind 'enabled' must be boolean");
            next.enabled = value.boolean();
        } else if (key == "speed") next.speed = number(0, 60);
        else if (key == "direction") next.directionDeg = number(-360, 360);
        else if (key == "gust") next.gust = number(0, 1);
        else if (key == "scale") next.scale = number(0, 0.5f);
        else if (key == "debug") {
            next.debug = parseWindDebugView(value);
        } else throw std::invalid_argument("Unknown wind setting '" + key + "'");
    }
    next.revision = s.revision + 1;
    s = next;
}

    namespace scans=render::splat;
struct ScanField {
    const char* key;
    const char* label;
    const char* member;
    int axis;
    double minimum, maximum;
};
constexpr ScanField scanFields[] = {
    {"offsetX", "Offset X (m)", "offset", 0, -1e6, 1e6},
    {"offsetY", "Offset Y (m)", "offset", 1, -1e6, 1e6},
    {"offsetZ", "Offset Z (m)", "offset", 2, -1e6, 1e6},
    {"yaw", "Yaw (deg)", "rotation", 0, -3600, 3600},
    {"pitch", "Pitch (deg)", "rotation", 1, -3600, 3600},
    {"roll", "Roll (deg)", "rotation", 2, -3600, 3600},
    {"scale", "Scale", "scale", -1, .001, 1000},
    {"lodBias", "LOD bias", "lodBias", -1, 0, 1000},
};
// A card of a component that the engine knows, see _card in studio_inspector.fdg.
Json cardRow(const char* key, const char* label, Json value) {
    Json row = Json::array();
    row.push(str(key));
    row.push(str(label));
    row.push(std::move(value));
    return row;
}
Json cardNumber(const char* key, const char* label, Json value, double low, double high, double step = .1, bool whole = false) {
    Json row = cardRow(key, label, std::move(value));
    for (const double n : {low, high, step}) row.push(editor::exactNumber(n));
    if (whole) row.push(Json::fromBool(true));
    return row;
}
Json card(const char* id, const char* title, Json fields, const char* note) {
    Json out = Json::object();
    out.set("id", str(id));
    out.set("title", str(title));
    out.set("fields", std::move(fields));
    out.set("note", str(note));
    return out;
}
Json scanCard(const Json& source) {
    const auto doc = scans::writeSplatSceneDocument(scans::readSplatSceneDocument(source));
    Json fields = Json::array();
    fields.push(cardRow("path", "Scan file", doc["path"]));
    for (const auto& spec : scanFields) {
        const auto& member = doc[spec.member];
        fields.push(cardNumber(spec.key, spec.label, spec.axis < 0 ? member : member[size_t(spec.axis)], spec.minimum, spec.maximum, .001));
    }
    fields.push(cardRow("visible", "Visible", doc["visible"]));
    return card(scans::kSplatSceneDocumentKey, "Gaussian scan", std::move(fields),
        "Rebake the collision and navigation proxy after moving or scaling the scan.");
}
Json editScanPlacement(const Json& source, const Json& values) {
    const auto before = scans::readSplatSceneDocument(source);
    auto doc = scans::writeSplatSceneDocument(before);
    for (const auto& [key, value] : values.members()) {
        if (key == "visible") {
            doc.set(key, value);
            continue;
        }
        const auto field = std::find_if(std::begin(scanFields), std::end(scanFields),
            [&](const ScanField& spec) { return key == spec.key; });
        if (field == std::end(scanFields)) throw std::runtime_error("Unknown or read-only scan property");
        if (field->axis < 0) doc.set(field->member, value);
        else doc.member(field->member).at(size_t(field->axis)) = value;
    }
    const auto after = scans::readSplatSceneDocument(doc);
    if (after == before) return source;
    // Keep unedited optional fields and project extensions exactly as authored.
    const auto canonical = scans::writeSplatSceneDocument(after);
    const auto original = scans::writeSplatSceneDocument(before);
    Json edited = source;
    for (const auto& [key, value] : canonical.members())
        if (original[key] != value) edited.set(key, value);
    return edited;
}
void validateWorldProcessEntityDeletion(const editor::MapDoc& map,
                                        const std::vector<int>& indexes) {
    std::set<int> removed(indexes.begin(),indexes.end());
    std::set<std::string> removedIds;
    for(int index:indexes){
        if(index<0||size_t(index)>=map.data.entities.size())
            throw std::runtime_error("Invalid map entity deletion index");
        const auto& id=map.data.entities[size_t(index)].id;
        if(!id.empty())removedIds.insert(id);
    }
    if(removedIds.empty())return;
    for(size_t i=0;i<map.data.entities.size();++i){
        if(removed.count(int(i)))continue;
        const auto& components=map.data.entities[i].extra["components"];
        if(!components.isObject())continue;
        for(const auto& [name,value]:components.members()){
            if(!(lib::worldprocess::linked::supports(name)||
                 lib::worldprocess::extendedLinks::supports(name))||!value.isObject())continue;
            for(const auto& [key,ref]:value.members()){
                if(!(lib::worldprocess::linked::isReference(name,key)||
                     lib::worldprocess::extendedLinks::isReference(name,key))||
                   !ref.isString()||!removedIds.count(ref.str()))continue;
                throw std::runtime_error(
                    "Map object '"+ref.str()+"' is referenced by "+name+
                    " on '"+map.data.entities[i].id+
                    "'; clear or relink that field before deleting the target");
            }
        }
    }
}
inline void takeOff(const MapDoc& map,const editor::DocEntity& source,const std::string& componentId){                    for(const auto& other:map.data.entities)
                        for(const char* kind:{"EchoPortal","EchoEmitter","EchoReceiver",
                                            "FractureBond","AetherDuct","AetherFlux",
                                            "MorphSpring","MorphForce","CrowdPreference",
                                            "ImprintLink","ImprintDeposit","ImprintTracker","CircuitWire","CircuitGate","CircuitSwitch","CircuitDevice",
                                            "GranularSource","EvolvePressure","SocietyContact","SocietyMessage","SocietyNpcTrigger"}){
                            const auto& linkedDoc=other.extra["components"][kind];
                            if(!linkedDoc.isObject())continue;
                            for(const auto& [key,value]:linkedDoc.members()){
                                const std::string target{lib::worldprocess::extendedLinks::supports(kind)?
                                    lib::worldprocess::extendedLinks::referenceTarget(kind,key):
                                    lib::worldprocess::linked::isReference(kind,key)?
                                    lib::worldprocess::linked::targetType(kind):std::string_view{}};
                                if(target==componentId&&value.isString()&&
                                   value.str()==source.id)
                                    throw std::runtime_error(
                                        "This component is referenced by "+std::string(kind)+
                                        "; clear its link before removal");
                            }
                        }
                }
inline std::string align(const editor::MapDoc& map,const std::string& mode,const std::vector<std::string>& ids){auto indexFor=[](const std::string&s){return std::stoi(s);};            if(ids.size()>10000)throw std::runtime_error("Too many entities");
            static const std::set<std::string> modes={"minX","centerX","maxX","minZ","centerZ","maxZ","distributeX","distributeZ","ground"};
            if(!modes.count(mode))throw std::runtime_error("Unknown align mode");
            const bool distribute=mode.rfind("distribute",0)==0;
            if(ids.size()<(mode=="ground"?1u:distribute?3u:2u))throw std::runtime_error(distribute?"Select at least three objects":"Select at least two objects");
            struct Item{std::string id;double x,z;};
            std::vector<Item> items;
            for(const auto& id:ids){const auto& e=map.data.entities.at(size_t(indexFor(id)));items.push_back({id,double(e.x),double(e.z)});}
            const bool onX=mode.back()=='X';
            auto coord=[&](const Item& i){return onX?i.x:i.z;};
            double lo=1e300,hi=-1e300;for(const auto& i:items){lo=std::min(lo,coord(i));hi=std::max(hi,coord(i));}
            std::vector<std::pair<std::string,Json>> edits;   // id -> {key: value}
            if(mode=="ground") {
                const float level=float(1.0);
                for(const auto& i:items){Json v=Json::object();v.set("y",Json::number(double(terrainPreviewHeight(map.data,float(i.x),float(i.z),level)),4));edits.push_back({i.id,v});}
            } else if(distribute) {
                std::sort(items.begin(),items.end(),[&](const Item& a,const Item& b){return coord(a)<coord(b);});
                for(size_t k=0;k<items.size();++k){Json v=Json::object();
                    v.set(onX?"x":"z",Json::number(lo+(hi-lo)*double(k)/double(items.size()-1),4));edits.push_back({items[k].id,v});}
            } else {
                const double target=mode.rfind("min",0)==0?lo:mode.rfind("max",0)==0?hi:(lo+hi)*.5;
                for(const auto& i:items){Json v=Json::object();v.set(onX?"x":"z",Json::number(target,4));edits.push_back({i.id,v});}
            }
std::map<std::string,std::string> out;for(auto&[i,v]:edits)out[i]=v.dump(-1);std::string s;for(auto&[i,v]:out)s+=i+v;return s;}
