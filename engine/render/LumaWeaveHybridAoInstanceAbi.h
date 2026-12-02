#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>

namespace aiverse::render::hybrid {
// Instance leaf occupies a regular 48-byte BVH node. links.y is the sentinel,
// links.x indexes this separate record and links.z is the object-local root.
inline constexpr uint32_t kHybridAoInstanceLeaf=UINT32_MAX;
struct alignas(16) HybridAoGpuInstanceRecord {
 float inverse[3][4]{}; // row-major affine: regional-local -> object-local
 float metrics[4]{};    // conservative inverse linear norm, valid marker
};
static_assert(sizeof(HybridAoGpuInstanceRecord)==64);

struct alignas(16) HybridAoGpuInstanceBuildRow {
 uint32_t addresses[4]{}; // TLAS leaf, BLAS root, instance record, reserved
 float forward[3][4]{};  // object-local -> regional-local
 HybridAoGpuInstanceRecord record{};
};
static_assert(sizeof(HybridAoGpuInstanceBuildRow)==128);

// Invert the EXACT rounded forward matrix used by the GPU bounds builder.
// Reject singular, excessively scaled or ill-conditioned transforms. Shear,
// nonuniform scale and mirrors are supported within these limits. The host
// certificate still covers residual float arithmetic/inverse/box errors.
inline std::optional<HybridAoGpuInstanceBuildRow> hybridAoPrepareInstance(
 const std::array<float,16>& world,const float (&origin)[3]){
 for(float x:world)if(!std::isfinite(x))return std::nullopt;
 for(float x:origin)if(!std::isfinite(x)||std::abs(x)>1e6f)return std::nullopt;
 if(world[3]!=0||world[7]!=0||world[11]!=0||world[15]!=1)return std::nullopt;
 HybridAoGpuInstanceBuildRow out{};
 double a[3][3]{},t[3]{},norm2=0;
 for(unsigned r=0;r<3;++r){
  for(unsigned c=0;c<3;++c){
   out.forward[r][c]=world[c*4+r];a[r][c]=out.forward[r][c];norm2+=a[r][c]*a[r][c];
  }
  const double v=double(world[12+r])-double(origin[r]);
  if(!std::isfinite(v)||std::abs(v)>1e6)return std::nullopt;
  out.forward[r][3]=float(v);t[r]=out.forward[r][3];
 }
 if(!(norm2>0&&norm2<=128.0*128.0))return std::nullopt;
 const double det=a[0][0]*(a[1][1]*a[2][2]-a[1][2]*a[2][1])
  -a[0][1]*(a[1][0]*a[2][2]-a[1][2]*a[2][0])
  +a[0][2]*(a[1][0]*a[2][1]-a[1][1]*a[2][0]);
 if(!std::isfinite(det)||det==0)return std::nullopt;
 double invNorm2=0;
 for(unsigned r=0;r<3;++r)for(unsigned c=0;c<3;++c){
  // Transposed cofactor. Cyclic row/column order incorporates the sign.
  const unsigned i=(c+1)%3,j=(c+2)%3,k=(r+1)%3,l=(r+2)%3;
  const double x=(a[i][k]*a[j][l]-a[i][l]*a[j][k])/det;
  if(!std::isfinite(x)||std::abs(x)>128)return std::nullopt;
  out.record.inverse[r][c]=float(x);invNorm2+=x*x;
 }
 if(!(invNorm2>0&&invNorm2<=128.0*128.0&&norm2*invNorm2<=256.0*256.0))return std::nullopt;
 double roundedNorm2=0;
 for(unsigned r=0;r<3;++r){
  double shift=0;
  for(unsigned c=0;c<3;++c){
   const double x=out.record.inverse[r][c];roundedNorm2+=x*x;shift-=x*t[c];
  }
  if(!std::isfinite(shift)||std::abs(shift)>1e9)return std::nullopt;
  out.record.inverse[r][3]=float(shift);
 }
 const double norm=std::max(1.0,std::sqrt(std::max(invNorm2,roundedNorm2)));
 out.record.metrics[0]=std::nextafter(float(norm),INFINITY);
 out.record.metrics[1]=1;
 return out;
}
}
