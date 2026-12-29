#pragma once
// Blocks of a map that have no window of their own. The rules are in apps/editor/fledge/studio_map.fdg.
#include "apps/editor/core/MapDoc.h"
#include "apps/editor/fledge/EditorOps.h"

namespace nemi::studio {
inline bool inspectableMapBlock(const editor::MapData& map,const std::string& key){
    return !map.worldSpace && map.extra.has(key) && fledge::editorStep("studio_map","is_open",Json::string(key))["result"].boolean();
}
// The names of the entries that the page shows one by one; none for a block that it shows as a whole.
inline Json mapBlockEntryNames(const std::string& key,const Json& value){
    Json rows=Json::array();
    if(value.isArray() && value.size()<=200 && value[0].isObject())for(const auto& entry:value.items()){
        Json row=Json::object();
        for(const char* name:{"id","name"})if(entry[name].isString())row.set(name,entry[name]);
        rows.push(std::move(row));
    }
    Json asked=Json::object();
    asked.set("key",Json::string(key));asked.set("entries",std::move(rows));
    return fledge::editorStep("studio_map","entries",asked)["result"];
}
inline size_t mapBlockEntryCount(const Json& value){return mapBlockEntryNames({},value).size();}
}
