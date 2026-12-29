// VIVID game-independent skin weight authoring.
// Edits refer to model-global vertex IDs and *named* joints, never transient
// palette slots. The arithmetic is Fledge: engine/fledge/skin_weights.fdg. Validate all owning primitive palettes before publication.
#pragma once
#include "EditHistory.h"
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
        if(strokeStart_ || !valid(joint,weight) ||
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
    bool canUndo() const noexcept {return history_.canUndo();}
    bool canRedo() const noexcept {return history_.canRedo();}
    bool undo() {return !strokeStart_ && history_.undo(edits_);}
    bool redo() {return !strokeStart_ && history_.redo(edits_);}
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
        next.history_.clear();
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
            history_.push(std::move(*strokeStart_));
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

    // Both in HumanEdits.cpp; an import has no steps back.
    Json toJson() const;
    static SkinWeightAuthoring fromJson(const Json& root);

    // Requires pre-upload private Model. Multi-node and multi-primitive
    // ownership is legal ONLY when all references to an edited vertex
    // resolve identical skin/joint palette slots. A shared seam with
    // conflicting palettes must first be split by a mesh authoring tool.
    // All writes are delayed until every edit is independently validated.
    Result apply(render::Model& model) const;
private:
    static bool valid(const std::string& joint,float weight);
    void publish(std::map<std::uint32_t,Edit> next) {
        history_.push(std::move(edits_));
        edits_=std::move(next);
    }
    std::map<std::uint32_t,Edit> edits_;
    EditHistory<std::map<std::uint32_t,Edit>> history_;
    std::optional<std::map<std::uint32_t,Edit>> strokeStart_;
    bool strokeChanged_=false;
};
} // namespace nemi::vivid
