// VIVID game-independent skin weight authoring.
// Edits refer to model-global vertex IDs and *named* joints, never transient
// palette slots. The arithmetic is Fledge: engine/fledge/skin_weights.fdg. Validate all owning primitive palettes before publication.
#pragma once
#include "engine/render/Model.h"
#include "engine/data/Json.h"
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace nemi::vivid {
class SkinWeightAuthoring final {
public:
    struct Edit {
        std::uint32_t vertex=0;
        std::string joint;   // exact Model::Node name
        float weight=0.0f;   // requested share of 255 normalized bytes
        bool operator==(const Edit&) const = default;
    };
    struct Result {
        std::size_t verticesChanged=0;
        std::size_t primitivesValidated=0;
    };
    bool set(std::uint32_t vertex,std::string joint,float weight) {
        if(strokeStart_ || joint.empty()||joint.size()>128 ||
           joint.find_first_of("\n\r")!=std::string::npos ||
           !std::isfinite(weight)||weight<0||weight>1 ||
           (edits_.size()>=65536 && !edits_.count(vertex)))
            return false;
        auto next=edits_;
        next[vertex]={vertex,std::move(joint),weight};
        publish(std::move(next));
        return true;
    }
    bool erase(std::uint32_t vertex) {
        if(strokeStart_ || !edits_.count(vertex))return false;
        auto next=edits_;
        next.erase(vertex);
        publish(std::move(next));
        return true;
    }
    void clear() {if(!strokeStart_ && !edits_.empty())publish({});}
    bool canUndo() const noexcept {return !undo_.empty();}
    bool canRedo() const noexcept {return !redo_.empty();}
    bool undo() {
        if(strokeStart_ || undo_.empty())return false;
        if(redo_.size()==kHistory)redo_.erase(redo_.begin());
        redo_.push_back(std::move(edits_));
        edits_=std::move(undo_.back());
        undo_.pop_back();
        return true;
    }
    bool redo() {
        if(strokeStart_ || redo_.empty())return false;
        if(undo_.size()==kHistory)undo_.erase(undo_.begin());
        undo_.push_back(std::move(edits_));
        edits_=std::move(redo_.back());
        redo_.pop_back();
        return true;
    }
    const std::map<std::uint32_t,Edit>& edits() const noexcept {return edits_;}
    // Clone any authored edit when seam splitting duplicates a model-global
    // vertex. This is only a candidate-side derivative; source authoring IDs
    // and undo history retain their original imported vertex identities.
    template<class CloneRange>
    SkinWeightAuthoring withSplitClones(const CloneRange& clones) const {
        SkinWeightAuthoring next=*this;
        if(strokeStart_)throw std::invalid_argument(
            "VIVID skin weights: cannot split while a paint gesture is active");
        for(const auto& clone:clones) {
            const auto found=edits_.find(clone.source);
            if(found==edits_.end())continue;
            if(next.edits_.size()>=65536 || next.edits_.count(clone.target))
                throw std::invalid_argument(
                    "VIVID skin weights: cloned edit budget/identity conflict");
            auto copy=found->second;
            copy.vertex=clone.target;
            next.edits_.emplace(clone.target,std::move(copy));
        }
        next.undo_.clear();
        next.redo_.clear();
        return next;
    }
    // A drag gesture is one reversible history operation, regardless of
    // how many ray hits were sampled. In-progress edits are used only by
    // the editor and never applied to the uploaded Model until mouse-up.
    bool beginStroke() {
        if(strokeStart_)return false;
        strokeStart_=edits_;
        strokeChanged_=false;
        return true;
    }
    bool strokeActive() const noexcept{return strokeStart_.has_value();}
    bool endStroke(bool commit=true) {
        if(!strokeStart_)return false;
        const bool changed=strokeChanged_ && edits_!=*strokeStart_;
        if(!commit) {
            edits_=std::move(*strokeStart_);
        }else if(changed) {
            if(undo_.size()==kHistory)undo_.erase(undo_.begin());
            undo_.push_back(std::move(*strokeStart_));
            redo_.clear();
        }
        strokeStart_.reset();
        strokeChanged_=false;
        return commit&&changed;
    }
    bool strokeBrush(const render::Model& model,std::size_t meshIndex,
                     std::uint32_t center,const std::string& joint,
                     float target,float radius,float strength,bool mirrorX=false) {
        if(!strokeStart_)return false;
        const bool result=brush(model,meshIndex,center,joint,
                                target,radius,strength,mirrorX,false);
        if(result)strokeChanged_=true;
        return result;
    }

    // Read the currently presented weight for one named node. The caller
    // supplies a skinned mesh owning the global source vertex. This is also
    // used by the brush preview to show the exact quantized U8 share.
    static float weightAt(const render::Model& model,std::size_t meshIndex,
                          std::uint32_t vertex,const std::string& joint);

    // A stroke is one undo step. Local-space (mesh) radius, smooth cubic
    // falloff and optional bilateral X mirror. Uses explicit mesh vertex IDs
    // so disconnected surfaces and unrelated meshes cannot be painted.
    // One name/target per vertex; all failed operations preserve history.
    bool brush(const render::Model& model,std::size_t meshIndex,
               std::uint32_t center,const std::string& joint,
               float target,float radius,float strength,bool mirrorX=false,
               bool recordHistory=true);

    Json toJson() const {
        Json root=Json::object();
        root.set("version",Json::number(std::int64_t(1)));
        Json entries=Json::array();
        for(const auto& [id,edit]:edits_) {
            Json item=Json::object();
            item.set("vertex",Json::number(std::int64_t(id)));
            item.set("joint",Json::string(edit.joint));
            item.set("weight",Json::number(double(edit.weight),9));
            entries.push(std::move(item));
        }
        root.set("edits",std::move(entries));
        return root;
    }
    static SkinWeightAuthoring fromJson(const Json& root) {
        if(!root.isObject()||root["version"].integer(-1)!=1 ||
           !root["edits"].isArray()||root["edits"].size()>65536)
            throw std::invalid_argument("VIVID skin weights: invalid authoring schema");
        SkinWeightAuthoring authoring;
        for(const auto& e:root["edits"].items()) {
            if(!e.isObject()||!e["vertex"].isNumber()||
               !e["joint"].isString()||!e["weight"].isNumber())
                throw std::invalid_argument("VIVID skin weights: malformed edit");
            const auto id=e["vertex"].integer(-1);
            if(id<0||id>std::numeric_limits<std::uint32_t>::max() ||
               authoring.edits_.count(std::uint32_t(id)))
                throw std::invalid_argument("VIVID skin weights: invalid or repeated edit");
            const auto joint=e["joint"].str();
            const float weight=float(e["weight"].toDouble());
            if(joint.empty()||joint.size()>128 ||
               joint.find_first_of("\n\r")!=std::string::npos ||
               !std::isfinite(weight)||weight<0||weight>1)
                throw std::invalid_argument("VIVID skin weights: invalid joint/weight");
            // Import builds a single immutable snapshot, not 65k undo
            // records or quadratic copies of the entire edit map.
            authoring.edits_.emplace(std::uint32_t(id),
                Edit{std::uint32_t(id),joint,weight});
        }
        return authoring;
    }

    // Requires pre-upload private Model. Multi-node and multi-primitive
    // ownership is legal ONLY when all references to an edited vertex
    // resolve identical skin/joint palette slots. A shared seam with
    // conflicting palettes must first be split by a mesh authoring tool.
    // All writes are delayed until every edit is independently validated.
    Result apply(render::Model& model) const;
private:
    void publish(std::map<std::uint32_t,Edit> next) {
        if(undo_.size()==kHistory)undo_.erase(undo_.begin());
        undo_.push_back(std::move(edits_));
        edits_=std::move(next);
        redo_.clear();
    }
    static constexpr std::size_t kHistory=32;
    std::map<std::uint32_t,Edit> edits_;
    std::vector<std::map<std::uint32_t,Edit>> undo_,redo_;
    std::optional<std::map<std::uint32_t,Edit>> strokeStart_;
    bool strokeChanged_=false;
};
} // namespace nemi::vivid
