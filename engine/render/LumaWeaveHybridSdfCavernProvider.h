#pragma once
#include "LumaWeaveHybridSdfCsg.h"
#include <vector>
#include <cstdint>
namespace aiverse::render::hybrid {
enum class SdfVolumeKind:uint8_t {Sphere,Box,Capsule};
struct SdfVolumeEdit {
 uint64_t entity{},generation{},revision{};
 SdfVolumeKind kind{};
 SdfCsgOp operation{};
 SdfVec3 a{},b{}; // center and half extent for box, endpoints for capsule
 double radius{},error{};
};
struct SdfVolumeSnapshot {
 uint64_t world{},region{},tick{};
 bool complete{};
 std::vector<SdfVolumeEdit> ordered;
};
inline std::optional<SdfSignedInterval> evaluateSdfVolume(const SdfVolumeEdit& e,SdfVec3 p){
 switch(e.kind){
 case SdfVolumeKind::Sphere:return sdfSphereVolume(p,e.a,e.radius,e.error);
 case SdfVolumeKind::Box:return sdfBoxVolume(p,e.a,e.b,e.error);
 case SdfVolumeKind::Capsule:return sdfCapsuleVolume(p,e.a,e.b,e.radius,e.error);
 }
 return std::nullopt;
}
// Ordered edits are a left-fold CSG program, not an unordered spatial set.
// Host supplies immutable complete snapshot in the same frame as base field.
inline std::optional<SdfSignedInterval> evaluateSdfCaverns(
 const SdfVolumeSnapshot& s,uint64_t world,uint64_t region,SdfVec3 p,
 SdfSignedInterval base,uint64_t budget){
 if(!s.complete||s.world!=world||s.region!=region||!base.valid()||s.ordered.size()>budget)return std::nullopt;
 for(const auto& e:s.ordered){
  if(!e.entity||!e.generation||!e.revision)return std::nullopt;
  auto v=evaluateSdfVolume(e,p);if(!v)return std::nullopt;
  auto result=sdfCsg(e.operation,base,*v);if(!result)return std::nullopt;
  base=*result;
 }
 return base;
}
}
