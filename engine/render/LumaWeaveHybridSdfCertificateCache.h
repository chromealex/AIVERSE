#pragma once
#include "LumaWeaveHybridSdfSurfaceCertificate.h"
#include <array>
#include <cstring>
#include <limits>
namespace aiverse::render::hybrid {
// Content digests supplied by trusted cook pipeline; include geometry,
// coordinate frame, transform, numeric policy and certification algorithm.
struct SdfCertificateKey {
 std::array<uint8_t,32> original{},proxy{},policy{};
 bool operator==(const SdfCertificateKey& b)const{
  return original==b.original&&proxy==b.proxy&&policy==b.policy;
 }
};
struct SdfCertificateRecord {SdfCertificateKey key;SdfSurfaceCertificate certificate;};
inline bool validSdfCertificate(const SdfCertificateRecord& r){
 return std::isfinite(r.certificate.upperBound)&&r.certificate.upperBound>=0&&r.certificate.samples>0;
}
class SdfCertificateCache {
 size_t capacity_;
 std::vector<SdfCertificateRecord> records_;
public:
 explicit SdfCertificateCache(size_t capacity):capacity_(capacity){}
 bool put(const SdfCertificateRecord& r){
  if(!validSdfCertificate(r)||!capacity_)return false;
  for(auto& e:records_)if(e.key==r.key){e=r;return true;}
  if(records_.size()>=capacity_)return false;
  records_.push_back(r);return true;
 }
 std::optional<double> find(const SdfCertificateKey& key,double tolerance)const{
  if(!std::isfinite(tolerance)||tolerance<0)return std::nullopt;
  for(const auto& e:records_)if(e.key==key&&e.certificate.upperBound<=tolerance)return e.certificate.upperBound;
  return std::nullopt;
 }
 void clear(){records_.clear();}
};
// Fixed little-endian record: magic/version, 3 digests, binary64 bound,
// sample count. Trusted content only; codec does not authenticate records.
using SdfCertificateBytes=std::array<uint8_t,120>;
inline std::optional<SdfCertificateBytes> encodeSdfCertificate(const SdfCertificateRecord& r){
 static_assert(sizeof(double)==8&&std::numeric_limits<double>::is_iec559);
 if(!validSdfCertificate(r))return std::nullopt;
 SdfCertificateBytes b{};b[0]='S';b[1]='D';b[2]='F';b[3]='C';b[4]=1;
 std::copy(r.key.original.begin(),r.key.original.end(),b.begin()+8);
 std::copy(r.key.proxy.begin(),r.key.proxy.end(),b.begin()+40);
 std::copy(r.key.policy.begin(),r.key.policy.end(),b.begin()+72);
 uint64_t bits;std::memcpy(&bits,&r.certificate.upperBound,8);
 for(unsigned i=0;i<8;++i){b[104+i]=uint8_t(bits>>(8*i));b[112+i]=uint8_t(r.certificate.samples>>(8*i));}
 return b;
}
inline std::optional<SdfCertificateRecord> decodeSdfCertificate(const SdfCertificateBytes& b){
 if(b[0]!='S'||b[1]!='D'||b[2]!='F'||b[3]!='C'||b[4]!=1||b[5]||b[6]||b[7])return std::nullopt;
 SdfCertificateRecord r{};
 std::copy_n(b.begin()+8,32,r.key.original.begin());
 std::copy_n(b.begin()+40,32,r.key.proxy.begin());
 std::copy_n(b.begin()+72,32,r.key.policy.begin());
 uint64_t bits=0;for(unsigned i=0;i<8;++i){bits|=uint64_t(b[104+i])<<(8*i);r.certificate.samples|=uint64_t(b[112+i])<<(8*i);}
 std::memcpy(&r.certificate.upperBound,&bits,8);
 if(!validSdfCertificate(r))return std::nullopt;return r;
}
}
