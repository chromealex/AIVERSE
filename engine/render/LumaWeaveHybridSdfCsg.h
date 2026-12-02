#pragma once
#include "LumaWeaveHybridSdfSignedInterval.h"
#include "LumaWeaveHybridSdfTriangle.h"
namespace aiverse::render::hybrid {
enum class SdfCsgOp {Union,Intersection,Subtraction};
inline std::optional<SdfSignedInterval> sdfCsg(SdfCsgOp op,SdfSignedInterval a,SdfSignedInterval b){
 if(!a.valid()||!b.valid())return std::nullopt;
 switch(op){
 case SdfCsgOp::Union:return SdfSignedInterval{std::min(a.lo,b.lo),std::min(a.hi,b.hi)};
 case SdfCsgOp::Intersection:return SdfSignedInterval{std::max(a.lo,b.lo),std::max(a.hi,b.hi)};
 case SdfCsgOp::Subtraction:return SdfSignedInterval{std::max(a.lo,-b.hi),std::max(a.hi,-b.lo)};
 }
 return std::nullopt;
}
inline std::optional<SdfSignedInterval> sdfPrimitiveInterval(double d,double error){
 if(!std::isfinite(d)||!std::isfinite(error)||error<0)return std::nullopt;
 SdfSignedInterval v{d-error,d+error};
 if(!v.valid())return std::nullopt;
 return v;
}
inline std::optional<SdfSignedInterval> sdfSphereVolume(SdfVec3 p,SdfVec3 center,double radius,double error){
 if(!std::isfinite(radius)||radius<=0)return std::nullopt;
 auto q=p-center;
 return sdfPrimitiveInterval(std::hypot(q.x,q.y,q.z)-radius,error);
}
inline std::optional<SdfSignedInterval> sdfBoxVolume(SdfVec3 p,SdfVec3 center,SdfVec3 half,double error){
 if(!(half.x>0&&half.y>0&&half.z>0)||!std::isfinite(half.x)||!std::isfinite(half.y)||!std::isfinite(half.z))return std::nullopt;
 auto v=p-center;
 if(!std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z))return std::nullopt;
 double x=std::abs(v.x)-half.x,y=std::abs(v.y)-half.y,z=std::abs(v.z)-half.z;
 return sdfPrimitiveInterval(std::hypot(std::max(x,0.0),std::max(y,0.0),std::max(z,0.0))+std::min(std::max({x,y,z}),0.0),error);
}
inline std::optional<SdfSignedInterval> sdfCapsuleVolume(SdfVec3 p,SdfVec3 a,SdfVec3 b,double radius,double error){
 if(!std::isfinite(radius)||radius<=0)return std::nullopt;
 auto v=b-a,q=p-a;
 double len=std::hypot(v.x,v.y,v.z);
 if(!std::isfinite(len))return std::nullopt;
 if(len==0)return sdfSphereVolume(p,a,radius,error);
 auto axis=v*(1.0/len);
 double projection=q.x*axis.x+q.y*axis.y+q.z*axis.z;
 if(!std::isfinite(projection))return std::nullopt;
 auto d=q-axis*std::clamp(projection,0.0,len);
 return sdfPrimitiveInterval(std::hypot(d.x,d.y,d.z)-radius,error);
}
// Min/max CSG preserves a common Lipschitz bound, but generally is not
// exact Euclidean signed distance. Caller certifies numeric error and zero set.
}
