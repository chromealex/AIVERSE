// Generic bind-relative skeleton retargeting for compatible transform rigs.
// This is not humanoid muscle/Avatar retargeting and does not solve IK.
#pragma once
#include "engine/animation/fledge/Figures.h"
#include "engine/animation/fledge/PoseChange.h"
#include <cmath>
#include <algorithm>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::lib::animation {

inline std::string bonePath(const render::Model& m,int node) {
    if (node<0 || size_t(node)>=m.nodes.size())
        throw std::invalid_argument("invalid bone index");
    std::string path;
    size_t visited=0;
    while (node>=0) {
        if (size_t(node)>=m.nodes.size() || ++visited>m.nodes.size())
            throw std::invalid_argument("invalid/cyclic skeleton hierarchy");
        const auto& bone=m.nodes[size_t(node)];
        if (bone.name.empty()) throw std::invalid_argument("unnamed skeleton node");
        path=bone.name+(path.empty()?std::string{}:std::string("/") + path);
        node=bone.parent;
    }
    return path;
}


 // Resolve an exact hierarchy path (e.g. root/Hips/Head), not a loose
 // node name. Shared by humanoid avatar, montage and offline root baker.
 // Missing paths return -1; malformed model hierarchies fail via bonePath.
inline int findNodePath(const render::Model& model,const std::string& path) {
    if(path.empty())return -1;
    for(size_t i=0;i<model.nodes.size();++i)
        if(bonePath(model,int(i))==path)return int(i);
    return -1;
}

struct RetargetOptions {
    bool scaleTranslation = true;
    bool copyScale = false;
    bool copyMorph = false;
};
class GenericRetargetMap {
public:
    using Pair=fledge::FigurePair; // source, target, scale of translations
    struct NodeSignature {
        std::string name;
        int parent=-1;
        render::float3 t{},s{};
        render::quat r{};
    };
    // aliases: source full bone path -> destination full bone path.
    static GenericRetargetMap compile(
            const render::Model& src,const render::Model& dst,
            const std::map<std::string,std::string>& aliases={}) {
        GenericRetargetMap out;
        // Retain value-only rig signatures: stale indexed maps must not
        // silently bind a different hot-reimported skeleton.
        const auto capture=[](const render::Model& model) {
            std::vector<NodeSignature> result;
            result.reserve(model.nodes.size());
            for(const auto& n:model.nodes)
                result.push_back({n.name,n.parent,n.t,n.s,n.r});
            return result;
        };
        out.sourceRig_=capture(src);
        out.targetRig_=capture(dst);
        std::map<std::string,int> dstPaths;
        for (size_t i=0;i<dst.nodes.size();++i) {
            auto p=bonePath(dst,int(i));
            if (!dstPaths.emplace(p,int(i)).second)
                throw std::invalid_argument("ambiguous target bone path: "+p);
        }
        std::set<int> used;
        for (size_t i=0;i<src.nodes.size();++i) {
            std::string from=bonePath(src,int(i));
            const auto alias=aliases.find(from);
            const std::string& to=alias==aliases.end()?from:alias->second;
            const auto target=dstPaths.find(to);
            if (target==dstPaths.end()) continue;
            if (!used.insert(target->second).second)
                throw std::invalid_argument("multiple sources map to target: "+to);
            const float scale=fledge::figureRatio(src.nodes[i].t,dst.nodes[size_t(target->second)].t);
            if(!std::isfinite(scale) || scale<0.f)
                throw std::invalid_argument("nonfinite retarget translation ratio");
            out.pairs_.push_back({int(i),target->second,scale});
        }
        return out;
    }
    const std::vector<Pair>& pairs() const { return pairs_; }
    // Validate exact hierarchy+rest transforms before writing a single
    // target pose. Same-size reordered, reparented or reused Model memory
    // MUST NOT silently retarget through a stale index map.
    bool matches(const render::Model& src,const render::Model& dst) const noexcept {
        const auto equal=[](const render::Model& model,
                            const std::vector<NodeSignature>& saved) {
            if(model.nodes.size()!=saved.size())return false;
            for(size_t i=0;i<saved.size();++i) {
                const auto& a=model.nodes[i];
                const auto& b=saved[i];
                if(a.name!=b.name || a.parent!=b.parent ||
                   a.t.x!=b.t.x || a.t.y!=b.t.y || a.t.z!=b.t.z ||
                   a.s.x!=b.s.x || a.s.y!=b.s.y || a.s.z!=b.s.z ||
                   a.r.x!=b.r.x || a.r.y!=b.r.y ||
                   a.r.z!=b.r.z || a.r.w!=b.r.w)return false;
            }
            return true;
        };
        return equal(src,sourceRig_) && equal(dst,targetRig_);
    }

    // Strong output guarantee: malformed input or a changed rig leaves the
    // previous destination pose untouched. The evaluated pose is committed
    // only after all mapped local transforms and channels are validated.
    void apply(const render::Model& src,const render::Model& dst,
               const render::Pose& srcPose,render::Pose& dstPose,
               RetargetOptions options={}) const {
        if(srcPose.size()!=src.nodes.size() || !matches(src,dst))
            throw std::invalid_argument("retarget source/target rig changed");
        render::Pose next;
        render::bindPose(dst,next);
        // engine/fledge/figure_map.fdg
        switch(fledge::mapFigure(src,dst,pairs_,{options.scaleTranslation,options.copyScale},srcPose,next)) {
            case 1:throw std::invalid_argument("nonfinite retarget transform");
            case 2:throw std::invalid_argument("degenerate source bind scale");
            default:break;
        }
        if(options.copyMorph)
            for(const auto& pair:pairs_) {
                // Morph indices are mesh-local. Preserve the existing
                // opt-in index transfer only when channel counts match;
                // complex cross-LOD channel remaps use ModelPoseRetarget.
                const int from=fledge::shapesOf(src,size_t(pair.source));
                if(from!=fledge::shapesOf(dst,size_t(pair.target)))
                    throw std::invalid_argument("morph channels require explicit remap");
                for(int k=0;k<from && k<render::kMaxMorphTargets;++k) {
                    const float w=srcPose[size_t(pair.source)].w[k];
                    if(!std::isfinite(w))
                        throw std::invalid_argument("nonfinite morph weight");
                    next[size_t(pair.target)].w[k]=w;
                }
            }
        dstPose=std::move(next);
    }
private:
    std::vector<Pair> pairs_;
    std::vector<NodeSignature> sourceRig_,targetRig_;
};
} // namespace nemi::lib::animation
