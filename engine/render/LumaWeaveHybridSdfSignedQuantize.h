#pragma once
#include "LumaWeaveHybridSdfSignedInterval.h"
#include <vector>
#include <cstdint>
#include <limits>
namespace aiverse::render::hybrid {
struct SdfSignedPackedBrick {
 float scale{},error{};
 uint32_t count{},invalid{};
 std::vector<uint32_t> words;
};
inline std::optional<SdfSignedPackedBrick> quantizeSdfSigned(
 const std::vector<std::optional<SdfSignedInterval>>& input,double extraError,uint64_t byteBudget){
 if(input.empty()||input.size()>42875||!std::isfinite(extraError)||extraError<0||
 ((input.size()+1)/2)*4+16>byteBudget)return std::nullopt;
 double maximum=0;
 for(const auto& v:input)if(v&&v->valid())maximum=std::max({maximum,std::abs(v->lo),std::abs(v->hi)});
 double scale=std::max(maximum/32760.0,double(std::numeric_limits<float>::min()));
 if(scale>std::numeric_limits<float>::max())return std::nullopt;
 SdfSignedPackedBrick out;
 out.scale=std::nextafter(float(scale),std::numeric_limits<float>::infinity());
 if(!std::isfinite(out.scale))return std::nullopt;
 out.count=uint32_t(input.size());out.words.assign((input.size()+1)/2,0x80008000u);
 double error=0;
 for(size_t i=0;i<input.size();++i){
  const auto& v=input[i];
  if(!v||!v->valid()){++out.invalid;continue;}
  double mid=v->lo*0.5+v->hi*0.5;
  int32_t q=int32_t(std::clamp(std::round(mid/out.scale),-32760.0,32760.0));
  double decoded=double(q)*out.scale;
  error=std::max({error,std::abs(decoded-v->lo),std::abs(decoded-v->hi)});
  uint32_t shift=uint32_t(i%2)*16,mask=0xffffu<<shift;
  out.words[i/2]=(out.words[i/2]&~mask)|((uint32_t(q)&0xffffu)<<shift);
 }
 error+=extraError;
 if(!std::isfinite(error)||error>std::numeric_limits<float>::max())return std::nullopt;
 out.error=std::nextafter(float(error),std::numeric_limits<float>::infinity());
 if(!std::isfinite(out.error))return std::nullopt;
 return out;
}
inline std::optional<SdfSignedInterval> decodeSdfSigned(const SdfSignedPackedBrick& b,uint32_t i){
 if(i>=b.count||i/2>=b.words.size()||!std::isfinite(b.scale)||b.scale<=0||!std::isfinite(b.error)||b.error<0)return std::nullopt;
 uint32_t bits=(b.words[i/2]>>((i%2)*16))&0xffffu;
 if(bits==0x8000u)return std::nullopt;
 int32_t q=bits>=0x8000u?int32_t(bits)-65536:int32_t(bits);
 if(q<-32760||q>32760)return std::nullopt;
 double d=double(q)*b.scale;
 return SdfSignedInterval{d-b.error,d+b.error};
}
// Extra error must cover interpolation and arithmetic rounding.
// Signed codec is distinct from the existing unsigned atlas contract.
}
