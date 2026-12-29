Json scanStep(const char* name, const Json& scan, const Json& values = {}) {
    Json asked = Json::object();
    asked.set("scan", scan);
    asked.set("values", values);
    return fledge::editorStep("scan_cards", name, asked)["result"];
}
Json objectsStep(const char* name, const Json& asked) { return fledge::editorStep("studio_objects", name, asked)["result"]; }
// The objects that may point to others, without those that go.
Json objectsWithParts(const editor::MapDoc& map,const std::set<int>& without={}) {
    Json out=Json::array();
    for(size_t i=0;i<map.data.entities.size();++i){
        const auto& entity=map.data.entities[i];
        const auto& components=entity.extra["components"];
        if(without.count(int(i))||!components.isObject())continue;
        Json row=Json::object();row.set("id",str(entity.id));row.set("components",components);
        out.push(std::move(row));
    }
    return out;
}
// A Scene/Hierarchy deletion cannot leave a survivor with an orphaned
// persistent ECHO/FRACTURE/AETHER reference. Batch deletion is permitted
// when ALL referring entities are deleted in the same atomic map edit.
void validateWorldProcessEntityDeletion(const editor::MapDoc& map,const std::vector<int>& indexes) {
    Json ids=Json::array();
    for(int index:indexes){
        if(index<0||size_t(index)>=map.data.entities.size())
            throw std::runtime_error("Invalid map entity deletion index");
        const auto& id=map.data.entities[size_t(index)].id;
        if(!id.empty())ids.push(str(id));
    }
    if(!ids.size())return;
    Json asked=Json::object();
    asked.set("removed",std::move(ids));
    asked.set("others",objectsWithParts(map,{indexes.begin(),indexes.end()}));
    objectsStep("delete",asked);
}
inline void takeOff(const editor::MapDoc& map,const editor::DocEntity& source,const std::string& componentId){                    Json asked=Json::object();
                    asked.set("id",str(source.id));asked.set("component",str(componentId));asked.set("others",objectsWithParts(map));
                    objectsStep("take_off",asked);
                }
inline std::string align(const editor::MapDoc& map,const std::string& mode,const std::vector<std::string>& ids){auto indexFor=[](const std::string&s){return std::stoi(s);};            Json asked=Json::object();
            asked.set("mode",str(mode));asked.set("count",num(int64_t(ids.size())));
            objectsStep("may_align",asked);
            const char* key=mode=="ground"?"y":mode.back()=='X'?"x":"z";
            std::vector<std::pair<std::string,Json>> edits;   // object -> its new coordinate
            Json at=Json::array();
            for(const auto& id:ids){
                const auto& e=map.data.entities.at(size_t(indexFor(id)));
                if(mode=="ground")edits.push_back({id,Json::number(double(terrainPreviewHeight(map.data,e.x,e.z,float(1.0))),4)});
                else at.push(editor::exactNumber(double(*key=='x'?e.x:e.z)));
            }
            asked.set("at",std::move(at));
            const Json moved=objectsStep("align",asked);
            for(const auto& row:moved.items())edits.push_back({ids[size_t(row[0].integer())],row[1]});
std::map<std::string,std::string> out;for(auto&[i,v]:edits){Json j=Json::object();j.set(key,v);out[i]=j.dump(-1);}std::string s;for(auto&[i,v]:out)s+=i+v;return s;}
