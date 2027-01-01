// Exact full-resolution STRATA leaf coverage for sun-shadow pages.
// No camera LOD, new geometry, GPU allocation or residency mutation.
// The functions are in engine/fledge/shadow_leaves.fdg.
#pragma once
#include "StrataBuilder.h"
#include "Model.h"
#include "SunShadowProjection.h"
#include <array>
#include <cstdint>
#include <span>
#include <memory>
#include <vector>

namespace nemi::render {
struct SunVsmStrataLeaf {
    uint32_t firstIndex=0,indexCount=0; // relative to primitive sidecar
    SunVsmWorldBounds local{};
    uint32_t node=strata::invalidNode;
};
struct SunVsmStrataPageRange {uint32_t firstIndex=0,indexCount=0;};
struct SunVsmStrataBinding {
    gfx::BufferHandle index{};
    uint32_t firstIndex=0;
    std::shared_ptr<const std::vector<SunVsmStrataLeaf>> leaves;
    // Streamed ranges are absolute GPU index offsets, in proof leaf order.
    // Zero count marks a missing leaf. The owner revokes the epoch before
    // any residency mutation, even when the arena buffer handle is reused.
    std::shared_ptr<const std::vector<SunVsmStrataPageRange>> residentRanges;
    std::weak_ptr<const uint8_t> residencyEpoch;
    bool valid()const{return index.valid()&&leaves&&!leaves->empty()&&
        (!residentRanges||(residentRanges->size()==leaves->size()&&!residencyEpoch.expired()));}
};
inline constexpr size_t kSunVsmMaxStrataLeaves=4096;
inline constexpr size_t kSunVsmMaxStrataProofIndices=3u*1024u*1024u;

// Leaves in the order of their indices, if they are exactly the oriented triangles of the original, each as often. Equal counts are not
// enough, since a malformed or cooked hierarchy can omit a triangle.
bool sunVsmBuildStrataLeaves(const strata::Asset& asset,std::span<const uint32_t> original,
        std::span<const ModelVertex> vertices,std::vector<SunVsmStrataLeaf>& out);
// Whether the parents use only vertices of the original and lie in their bounds. `budget`: indices that may be looked at; what is left of it.
bool sunVsmStrataParentsFit(const strata::Asset& asset,std::span<const uint32_t> original,
        std::span<const ModelVertex> vertices,size_t& budget);
// Translate selected logical ranges to current absolute GPU offsets. A
// missing leaf or stale epoch refuses the entire primitive/page selection.
// No parent approximation and no demand/upload from the shadow pass.
bool sunVsmResolveStrataRanges(const SunVsmStrataBinding& binding,std::span<const SunVsmStrataPageRange> selected,
        std::vector<SunVsmStrataPageRange>& out,size_t maxRanges=64);
// Preproject once per immutable caster/view, then use the same conservative
// intersection predicate as ordinary VSM caster records.
bool sunVsmProjectStrataLeaves(std::span<const SunVsmStrataLeaf> leaves,const mat4& world,
        const SunVsmProjection& projection,std::vector<SunVsmBounds>& out);
// An empty list is a fully verified empty page.
bool sunVsmSelectStrataPageRanges(std::span<const SunVsmStrataLeaf> leaves,std::span<const SunVsmBounds> projected,
        SunVsmPage page,std::vector<SunVsmStrataPageRange>& out);
// Advisory streaming demand only. Direct feedback requests precede the
// halo in the existing ranked list. Bounds and work budgets are independent
// of GPU upload budgets; missing leaves never change raster completeness.
struct SunVsmStrataDemandHit {uint32_t node=0;float priority=0;};
bool sunVsmCollectStrataDemandHits(std::span<const SunVsmStrataLeaf> leaves,std::span<const SunVsmBounds> projected,
        std::span<const SunVsmRequest> requests,const SunVsmFrame& frame,size_t& remainingTests,size_t limit,
        std::vector<SunVsmStrataDemandHit>& out);
// A transient light-plane BVH over already proven full-resolution leaves.
// Spatial partitioning does not depend on index order or camera LOD. Internal
// bounds are unions of projected children, not simplified parent geometry.
class SunVsmStrataPageTree {
public:
    struct Node{
        SunVsmBounds bounds{};
        int32_t first=0,count=0,left=0,right=0;
    };
    bool build(std::span<const SunVsmStrataLeaf> leaves,std::span<const SunVsmBounds> projected);
    bool valid()const noexcept{return !nodes_.empty();}
    // A work-limit refusal is transactional: no partial list may reach raster.
    bool select(std::span<const SunVsmStrataLeaf> leaves,std::span<const SunVsmBounds> projected,SunVsmPage page,
            std::vector<SunVsmStrataPageRange>& out,size_t& visits,size_t maxVisits=2*kSunVsmMaxStrataLeaves)const;
private:
    std::vector<Node> nodes_;
    std::vector<int32_t> order_;
};
} // namespace nemi::render
