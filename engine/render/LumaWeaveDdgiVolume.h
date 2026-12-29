#pragma once
// A grid of light probes. Written in Fledge: engine/fledge/probe_grids.fdg.
#include <array>
#include <vector>
#include <cstdint>
#include <cmath>
#include <limits>
#include <algorithm>
namespace nemi::render::hybrid {
enum class DdgiProbeState:uint32_t { Uninitialized,Active,Inactive };
struct alignas(16) DdgiProbe {
 float offset[3]{}; float confidence{};
 uint32_t state{},lastUpdate{},revisionLow{},revisionHigh{};
};
static_assert(sizeof(DdgiProbe)==32);
struct DdgiVolumeDesc {
 uint64_t grid{},volume{};
 std::array<double,3> origin{};
 std::array<uint32_t,3> dimensions{}; // at most 2^31-1 probes in all
 double spacing{1};
 uint32_t cascade{};
};
class DdgiVolume {
 DdgiVolumeDesc desc_{};
 std::vector<DdgiProbe> probes_;
 uint64_t revision_{},offsetRevision_{};
public:
 bool initialize(const DdgiVolumeDesc& d,uint64_t metadataBudget);
 const DdgiVolumeDesc& desc()const{return desc_;}
 size_t size()const{return probes_.size();}
 const DdgiProbe* probe(uint32_t i)const{return i<probes_.size()?&probes_[i]:nullptr;}
 bool index(uint32_t x,uint32_t y,uint32_t z,uint32_t& out)const{
  if(x>=desc_.dimensions[0]||y>=desc_.dimensions[1]||z>=desc_.dimensions[2])return false;
  out=x+desc_.dimensions[0]*(y+desc_.dimensions[1]*z);return true;
 }
 bool position(uint32_t i,std::array<double,3>& out)const;
 // A new revision forgets all probes.
 bool advanceRevision(uint64_t revision);
 bool setOffset(uint32_t i,const std::array<double,3>& offset);
 // `previous`: where each probe was, or UINT32_MAX. The caller moves the history on the GPU along.
 bool remap(const DdgiVolumeDesc& next,const std::vector<uint32_t>& previous);
 uint32_t uninitialized()const; // how many probes know nothing yet
 // The first probe that differs from `shadow` and the end of the last one. Nothing if there is none.
 std::array<size_t,2> changedSince(const std::vector<DdgiProbe>& shadow)const;
 uint64_t offsetRevision()const{return offsetRevision_;}
 const DdgiProbe* metadata()const{return probes_.data();}
 uint64_t revision()const{return revision_;}
};
}
