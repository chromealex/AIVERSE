// VIVID editor-side sparse facial sculpt data. Never mutates the source mesh.
#pragma once
#include "EditHistory.h"
#include "SparseMorph.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace nemi::vivid {
class MorphAuthoring {
public:
    static MorphAuthoring fromCompiled(const SparseMorphLibrary& compiled) {
        MorphAuthoring out;
        out.vertices_=compiled.vertices();
        for(std::size_t i=0;i<compiled.targets();++i) {
            MorphTargetInput target;
            target.name=std::string(compiled.targetName(i));
            const auto range=compiled.gpuRanges()[i];
            for(std::uint32_t k=0;k<range.count;++k) {
                const auto& gpu=compiled.gpuDeltas()[range.first+k];
                MorphDelta delta;
                delta.vertex=gpu.vertex;
                for(int n=0;n<3;++n) {
                    delta.position[std::size_t(n)]=gpu.position[n];
                    delta.normal[std::size_t(n)]=gpu.normal[n];
                    delta.tangent[std::size_t(n)]=gpu.tangent[n];
                }
                target.deltas.push_back(delta);
            }
            out.targets_.push_back(std::move(target));
        }
        return out;
    }
    std::size_t vertices() const noexcept {return vertices_;}
    std::size_t targets() const noexcept {return targets_.size();}
    const std::vector<MorphTargetInput>& shapes() const noexcept {return targets_;}
    bool canUndo() const noexcept {return history_.canUndo();}
    bool canRedo() const noexcept {return history_.canRedo();}
    // Edits sparse offsets by source model vertex ID. A zero triplet removes
    // an existing sparse entry. Failed edits are fully transactional.
    bool addTarget(const std::string& name) {
        if(name.empty()||name.size()>128 || targets_.size()>=4096)return false;
        for(const auto& target:targets_)if(target.name==name)return false;
        auto next=targets_;
        next.push_back({name,{}});
        if(!fits(next,next.size()-1))return false;
        commit(std::move(next));
        return true;
    }
    bool removeTarget(std::size_t index) {
        if(index>=targets_.size())return false;
        auto next=targets_;
        next.erase(next.begin()+std::ptrdiff_t(index));
        commit(std::move(next));
        return true;
    }
    bool setPosition(std::size_t target,std::uint32_t vertex,MorphVec3 value) {
        if(target>=targets_.size() || vertex>=vertices_)return false;
        for(float c:value)if(!std::isfinite(c)||std::fabs(c)>10.0f)return false;
        auto next=targets_;
        auto& deltas=next[target].deltas;
        auto it=std::find_if(deltas.begin(),deltas.end(),
            [&](const MorphDelta& d){return d.vertex==vertex;});
        if(it==deltas.end()) {
            if(value==MorphVec3{})return true;
            MorphDelta delta;
            delta.vertex=vertex;
            delta.position=value;
            deltas.push_back(delta);
        }else {
            it->position=value;
            if(it->position==MorphVec3{} && it->normal==MorphVec3{} &&
               it->tangent==MorphVec3{})deltas.erase(it);
        }
        if(!fits(next,target))return false;
        commit(std::move(next));
        return true;
    }
    // One undoable brush stroke in source mesh coordinates.
    // Radius and offset are intentionally bounded for imported scans.
    // One undoable stroke with optional X-axis bilateral symmetry.
    // Mirroring is in the source mesh's local coordinates (X=0 plane).
    bool brush(std::size_t target,std::span<const MorphVec3> source,
               std::uint32_t center,float radius,MorphVec3 offset,
               bool mirrorX=false) {
        if(target>=targets_.size() || source.empty() ||
           source.size()>vertices_ || center>=source.size() ||
           !std::isfinite(radius) || radius<=0 || radius>10.0f)
            return false;
        for(float v:offset)if(!std::isfinite(v)||std::fabs(v)>10.0f)return false;
        for(const auto& p:source)
            for(float v:p)if(!std::isfinite(v))return false;
        auto next=targets_;
        auto& deltas=next[target].deltas;
        auto painted=SparseMorphLibrary::stroke(deltas,source,center,radius,offset,mirrorX);
        if(painted.empty())return true;
        deltas=std::move(painted);
        if(!fits(next,target))return false;
        commit(std::move(next));
        return true;
    }
    bool undo() {return history_.undo(targets_);}
    bool redo() {return history_.redo(targets_);}
    SparseMorphLibrary compile() const {
        return SparseMorphLibrary::compile(vertices_,targets_);
    }
    Json toJson(std::size_t originalVertexCount) const; // in HumanEdits.cpp
private:
    // The other shapes were checked when they were changed.
    bool fits(const std::vector<MorphTargetInput>& next,std::size_t changed) const {
        std::size_t all=0;
        for(const auto& target:next)all+=target.deltas.size();
        if(all>16'000'000)return false;
        try { (void)SparseMorphLibrary::compile(vertices_,{next[changed]}); }
        catch(...) {return false;}
        return true;
    }
    void commit(std::vector<MorphTargetInput> next) {
        history_.push(std::move(targets_));
        targets_=std::move(next);
    }
    std::size_t vertices_=0;
    std::vector<MorphTargetInput> targets_;
    EditHistory<std::vector<MorphTargetInput>> history_;
};
} // namespace nemi::vivid
