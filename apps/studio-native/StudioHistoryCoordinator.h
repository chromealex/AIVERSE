// Which steps are made together is in apps/editor/fledge/agent_session.fdg.
// Existing-file transactions merge consecutive byte transitions, never overwrite
// an inconsistent intermediate state.
#pragma once
#include "apps/editor/core/ProjectFileEdits.h"
#include "apps/studio-native/StudioModelRepairBytes.h"
#include <map>
#include <set>
#include <array>
#include <algorithm>
namespace nemi::studio {
class HistoryFileBatch {
    std::map<std::filesystem::path,editor::ProjectFileEdit> files_;
public:
    void append(const std::vector<editor::ProjectFileEdit>& edits){
        for(const auto& edit:edits){
            const auto path=std::filesystem::canonical(edit.path);
            auto it=files_.find(path);
            if(it==files_.end()){
                auto copy=edit;copy.path=path;files_.emplace(path,std::move(copy));
            }else{
                if(it->second.after!=edit.before||it->second.tailDigest!=edit.tailDigest||it->second.tailBytes!=edit.tailBytes)
                    throw std::runtime_error("Inconsistent history file chain: "+path.string());
                it->second.after=edit.after;
            }
        }
    }
    std::vector<editor::ProjectFileEdit> plan()const{
        std::vector<editor::ProjectFileEdit> result;
        for(const auto& [path,edit]:files_){
            if(!studioResourceMatches(path,edit))throw std::runtime_error("External file change: "+path.string());
            result.push_back(edit);
        }
        return result;
    }
};
}
