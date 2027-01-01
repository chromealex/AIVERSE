#pragma once
#include "LumaWeaveHybridSdfTriangle.h"
#include "LumaWeaveHybridSdfGpuGenerate.h"
#include <cstdint>
#include <optional>
#include <vector>
namespace nemi::render::hybrid {
struct alignas(16) SdfGpuNode {float lo[4],hi[4];uint32_t links[4];};
static_assert(sizeof(SdfGpuNode)==48);
struct SdfGpuBvhPacket {std::vector<SdfGpuNode> nodes;std::vector<SdfGpuTriangle> triangles;double coordinateError{};SdfVec3 origin{};bool originKnown{};};
enum class SdfBvhUpdate {Rejected,Unchanged,Refitted,Rebuilt,DeferredRebuild};
// Nearest triangles of a scene: engine/fledge/distance_tree.fdg.
class SdfBvh {
 struct Node {SdfVec3 lo,hi;uint32_t first{},count{},left{},right{};};
 friend class SdfBvhController;
 std::vector<Node> nodes_;
 std::vector<SdfTriangle> triangles_;
 std::vector<uint32_t> order_;
public:
 bool build(const std::vector<SdfTriangle>& triangles,uint64_t budget);
 double qualityCost()const;
 // Refit preserves original triangle indices and tree topology.
 bool refit(const std::vector<SdfTriangle>& triangles);
 std::optional<SdfGpuBvhPacket> exportGpu(SdfVec3 origin,uint64_t budget)const;
 // Exhausted query is unknown, not a conservative distance.
 std::optional<double> nearest(SdfVec3 p,uint32_t visitLimit)const;
};
}
