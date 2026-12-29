// VIVID non-destructive facial rig correction layer.
// Authored offsets apply after MotionWeave, never rewriting imported binds.
#pragma once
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
        if(name.empty()||name.size()>128 ||
           name.find_first_of("\n\r\0",0)!=std::string::npos ||
           !finite(translation) ||
           std::fabs(translation.x)>1 || std::fabs(translation.y)>1 ||
           std::fabs(translation.z)>1)return false;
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
        if(undo_.size()==kHistory)undo_.erase(undo_.begin());
        undo_.push_back(edits_);edits_=std::move(next);redo_.clear();
        return true;
    }
    Json toJson() const {
        Json root=Json::object();
        root.set("version",Json::number(std::int64_t(1)));
        Json offsets=Json::array();
        for(const auto& [name,delta]:edits_) {
            Json entry=Json::object();
            entry.set("node",Json::string(name));
            Json array=Json::array();
            for(float value:{delta.x,delta.y,delta.z})
                array.push(Json::number(double(value),7));
            entry.set("translation",std::move(array));
            offsets.push(std::move(entry));
        }
        root.set("offsets",std::move(offsets));
        return root;
    }
    static RigAuthoring fromJson(const Json& data) {
        if(!data.isObject()||!data.has("version")||
           data["version"].integer(-1)!=1||
           !data.has("offsets") || !data["offsets"].isArray() ||
           data["offsets"].size()>128)
            throw std::invalid_argument("VIVID rig correction: invalid version/offsets");
        RigAuthoring result;
        for(const auto& entry:data["offsets"].items()) {
            if(!entry.isObject()||!entry["node"].isString()||
               !entry["translation"].isArray()||
               entry["translation"].size()!=3)
                throw std::invalid_argument("VIVID rig correction: malformed entry");
            const auto& p=entry["translation"];
            if(!p[0].isNumber()||!p[1].isNumber()||!p[2].isNumber())
                throw std::invalid_argument("VIVID rig correction: nonnumeric offset");
            const auto node=entry["node"].str();
            if(result.edits_.count(node)||
               !result.setTranslation(node,{
                    float(p[0].toDouble()),float(p[1].toDouble()),
                    float(p[2].toDouble())}))
                throw std::invalid_argument("VIVID rig correction: duplicate or invalid node");
        }
        result.undo_.clear();result.redo_.clear();
        return result;
    }
    bool undo() {
        if(undo_.empty())return false;
        if(redo_.size()==kHistory)redo_.erase(redo_.begin());
        redo_.push_back(edits_);edits_=std::move(undo_.back());
        undo_.pop_back();return true;
    }
    bool redo() {
        if(redo_.empty())return false;
        if(undo_.size()==kHistory)undo_.erase(undo_.begin());
        undo_.push_back(edits_);edits_=std::move(redo_.back());
        redo_.pop_back();return true;
    }
    bool canUndo() const noexcept{return !undo_.empty();}
    bool canRedo() const noexcept{return !redo_.empty();}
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
    static bool finite(render::float3 p) {
        return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);
    }
    static constexpr std::size_t kHistory=32;
    std::map<std::string,render::float3> edits_;
    std::vector<std::map<std::string,render::float3>> undo_,redo_;
};
} // namespace nemi::vivid
