#pragma once
#include <array>
#include <vector>
#include <cstdint>
#include <cmath>
#include <limits>
#include <algorithm>
namespace aiverse::render::hybrid {
enum class DdgiProbeState:uint32_t { Uninitialized,Active,Inactive };
struct alignas(16) DdgiProbe {
 float offset[3]{}; float confidence{};
 uint32_t state{},lastUpdate{},revisionLow{},revisionHigh{};
};
static_assert(sizeof(DdgiProbe)==32);
struct DdgiVolumeDesc {
 uint64_t grid{},volume{};
 std::array<double,3> origin{};
 std::array<uint32_t,3> dimensions{};
 double spacing{1};
 uint32_t cascade{};
};
class DdgiVolume {
 DdgiVolumeDesc desc_{};
 std::vector<DdgiProbe> probes_;
 uint64_t revision_{},offsetRevision_{};
public:
 bool initialize(const DdgiVolumeDesc& d,uint64_t metadataBudget){
  if(!d.grid||!d.volume||!std::isfinite(d.spacing)||d.spacing<=0)return false;
  uint64_t n=1;
  for(unsigned i=0;i<3;++i){
   if(!d.dimensions[i]||!std::isfinite(d.origin[i])||
      !std::isfinite(d.origin[i]+double(d.dimensions[i]-1)*d.spacing)||
      n>UINT32_MAX/d.dimensions[i])return false;
   n*=d.dimensions[i];
  }
  if(n>metadataBudget/sizeof(DdgiProbe)||n>SIZE_MAX/sizeof(DdgiProbe))return false;
  std::vector<DdgiProbe> next(size_t(n),DdgiProbe{});
  probes_.swap(next);desc_=d;revision_=0;offsetRevision_=0;return true;
 }
 const DdgiVolumeDesc& desc()const{return desc_;}
 size_t size()const{return probes_.size();}
 const DdgiProbe* probe(uint32_t i)const{return i<probes_.size()?&probes_[i]:nullptr;}
 bool index(uint32_t x,uint32_t y,uint32_t z,uint32_t& out)const{
  if(x>=desc_.dimensions[0]||y>=desc_.dimensions[1]||z>=desc_.dimensions[2])return false;
  out=x+desc_.dimensions[0]*(y+desc_.dimensions[1]*z);return true;
 }
 bool position(uint32_t i,std::array<double,3>& out)const{
  if(i>=probes_.size())return false;
  auto x=i%desc_.dimensions[0];i/=desc_.dimensions[0];
  auto y=i%desc_.dimensions[1];auto z=i/desc_.dimensions[1];
  out={desc_.origin[0]+x*desc_.spacing,desc_.origin[1]+y*desc_.spacing,desc_.origin[2]+z*desc_.spacing};return true;
 }
 bool advanceRevision(uint64_t revision){
  if(!revision||revision<revision_)return false;
  if(revision!=revision_){std::fill(probes_.begin(),probes_.end(),DdgiProbe{});revision_=revision;}
  return true;
 }
 bool setOffset(uint32_t i,const std::array<double,3>& offset){
  if(i>=probes_.size()||offsetRevision_==UINT64_MAX)return false;
  double n=std::hypot(offset[0],offset[1],offset[2]);
  if(!std::isfinite(n)||n>desc_.spacing*.45)return false;
  float v[3];for(int j=0;j<3;++j){v[j]=float(offset[j]);if(!std::isfinite(v[j]))return false;}
  auto& p=probes_[i];if(p.offset[0]==v[0]&&p.offset[1]==v[1]&&p.offset[2]==v[2])return true;
  p=DdgiProbe{};for(int j=0;j<3;++j)p.offset[j]=v[j];++offsetRevision_;return true;
 }
 // Caller supplies validated new-to-old mapping and synchronizes GPU history.
 bool remap(const DdgiVolumeDesc& next,const std::vector<uint32_t>& previous){
  if(next.grid!=desc_.grid||next.volume!=desc_.volume||next.cascade!=desc_.cascade||
     next.dimensions!=desc_.dimensions||next.spacing!=desc_.spacing||
     previous.size()!=probes_.size()||offsetRevision_==UINT64_MAX)return false;
  for(double x:next.origin)if(!std::isfinite(x))return false;
  std::vector<DdgiProbe> data(probes_.size());
  for(size_t i=0;i<previous.size();++i){
   if(previous[i]==UINT32_MAX)continue;
   if(previous[i]>=probes_.size())return false;
   data[i]=probes_[previous[i]];
  }
  probes_.swap(data);desc_=next;++offsetRevision_;return true;
 }
 uint64_t offsetRevision()const{return offsetRevision_;}
 const DdgiProbe* metadata()const{return probes_.data();}
 uint64_t revision()const{return revision_;}
};
}
