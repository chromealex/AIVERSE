// VIVID non-destructive facial rig correction layer.
// Authored offsets apply after MotionWeave, never rewriting imported binds.
#pragma once
#include "EditHistory.h"
#include "engine/render/Model.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <span>
#include <string>
#include <vector>

namespace nemi::vivid {
struct RigTranslationEdit {
    std::string node;
    render::float3 local{};
};
class RigAuthoring {
public:
    // Edits are named so they survive stable node-index reordering on import.
    bool setTranslation(const std::string& name,render::float3 translation) {
        if(!valid(name,translation))return false;
        auto next=edits_;
        if(translation.x==0&&translation.y==0&&translation.z==0)
            next.erase(name);
        else {
            if(next.size()>=128 && next.find(name)==next.end())return false;
            next[name]=translation;
        }
        const auto old=edits_.find(name);
        if(next.size()==edits_.size() &&
           ((old==edits_.end() && translation.x==0 && translation.y==0 && translation.z==0) ||
            (old!=edits_.end() && old->second.x==translation.x &&
             old->second.y==translation.y && old->second.z==translation.z)))return true;
        history_.push(std::move(edits_));edits_=std::move(next);
        return true;
    }
    Json toJson() const; // both in HumanEdits.cpp
    static RigAuthoring fromJson(const Json& data);
    bool undo() {return history_.undo(edits_);}
    bool redo() {return history_.redo(edits_);}
    bool canUndo() const noexcept{return history_.canUndo();}
    bool canRedo() const noexcept{return history_.canRedo();}
    const std::map<std::string,render::float3>& edits() const noexcept {
        return edits_;
    }
    // Stage a hierarchy-aware world-pose overlay. Translation is relative
    // to the selected node's coordinate frame. Every descendant receives
    // the exact same world-space correction, keeping attachments coherent.
    bool apply(const render::Model& model,
               std::span<const render::mat4> input,
               std::span<render::mat4> output) const; // in Fledge: engine/fledge/people_rig.fdg
private:
    static bool valid(const std::string& name,render::float3 by);
    std::map<std::string,render::float3> edits_;
    EditHistory<std::map<std::string,render::float3>> history_;
};
} // namespace nemi::vivid
