#pragma once
#include "LumaWeaveHybridSdfGpuCsg.h"
#include <limits>
namespace aiverse::render::hybrid {
struct SdfGpuVolumePacket {std::vector<SdfGpuVolume> volumes;};
inline std::optional<SdfGpuVolumePacket> packSdfGpuVolumes(
 const SdfVolumeSnapshot& snapshot,uint64_t world,uint64_t region,
 uint64_t byteBudget,double coordinateLimit=1000000.0){
 if(!snapshot.complete||snapshot.world!=world||snapshot.region!=region||
 !std::isfinite(coordinateLimit)||coordinateLimit<=0||coordinateLimit>1000000||
 snapshot.ordered.size()>UINT32_MAX||snapshot.ordered.size()>byteBudget/sizeof(SdfGpuVolume))return std::nullopt;
 SdfGpuVolumePacket packet;packet.volumes.reserve(snapshot.ordered.size());
 for(const auto& e:snapshot.ordered){
  if(!e.entity||!e.generation||!e.revision||!e.a.finite()||!e.b.finite()||
   !std::isfinite(e.radius)||!evaluateSdfVolume(e,e.a))return std::nullopt;
  SdfGpuVolume v{};
  double a[]={e.a.x,e.a.y,e.a.z,e.kind==SdfVolumeKind::Box?0.0:e.radius};
  double b[]={e.b.x,e.b.y,e.b.z};
  double err=e.error;
  for(unsigned i=0;i<4;++i){
   if(std::abs(a[i])>coordinateLimit)return std::nullopt;
   v.a[i]=float(a[i]);err+=std::abs(a[i]-double(v.a[i]));
  }
  for(unsigned i=0;i<3;++i){
   if(std::abs(b[i])>coordinateLimit)return std::nullopt;
   v.b[i]=float(b[i]);err+=std::abs(b[i]-double(v.b[i]));
  }
  switch(e.kind){
   case SdfVolumeKind::Sphere:v.mode[0]=0;break;
   case SdfVolumeKind::Box:v.mode[0]=1;if(!(v.b[0]>0&&v.b[1]>0&&v.b[2]>0))return std::nullopt;break;
   case SdfVolumeKind::Capsule:v.mode[0]=2;break;
   default:return std::nullopt;
  }
  if(v.mode[0]!=1&&!(v.a[3]>0))return std::nullopt;
  switch(e.operation){
   case SdfCsgOp::Union:v.mode[1]=0;break;
   case SdfCsgOp::Intersection:v.mode[1]=1;break;
   case SdfCsgOp::Subtraction:v.mode[1]=2;break;
   default:return std::nullopt;
  }
  if(!std::isfinite(err)||err>std::numeric_limits<float>::max())return std::nullopt;
  v.b[3]=std::nextafter(float(err),std::numeric_limits<float>::infinity());
  if(!std::isfinite(v.b[3]))return std::nullopt;
  packet.volumes.push_back(v);
 }
 return packet;
}
// Input already uses the brick's regional frame. Packet error covers
// parameter conversion, not shader arithmetic or sample coordinate error.
}
