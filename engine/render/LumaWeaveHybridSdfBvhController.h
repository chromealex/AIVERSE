#pragma once
#include "LumaWeaveHybridSdfBvh.h"
namespace nemi::render::hybrid {
// Moves a tree with its triangles and builds it again when it became bad: `follow` in engine/fledge/distance_tree.fdg.
class SdfBvhController {
 SdfBvh bvh_;
 uint64_t topology_{},geometry_{};
 double baseline_{};
 bool rebuildPending_{};
public:
 SdfBvhUpdate update(const std::vector<SdfTriangle>& triangles,uint64_t topology,
 uint64_t geometry,uint64_t buildBudget,bool allowRebuild,double ratio=1.5);
 const SdfBvh& bvh()const{return bvh_;}
 uint64_t revision()const{return geometry_;}
};
}
