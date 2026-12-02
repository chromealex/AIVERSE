#pragma once
#include "LumaWeaveHybridSdfCertificateCache.h"
#include <filesystem>
#include <fstream>
namespace aiverse::render::hybrid {
class SdfCertificateStore {
 std::filesystem::path directory_;
 std::filesystem::path path(const SdfCertificateKey& key)const{
  constexpr char hex[]="0123456789abcdef";
  std::string name;name.reserve(197);
  for(const auto* digest:{&key.original,&key.proxy,&key.policy})
   for(auto b:*digest){name+=hex[b>>4];name+=hex[b&15];}
  return directory_/(name+".sdfc");
 }
public:
 explicit SdfCertificateStore(std::filesystem::path directory):directory_(std::move(directory)){}
 std::optional<SdfCertificateRecord> load(const SdfCertificateKey& key)const{
  std::ifstream in(path(key),std::ios::binary);
  SdfCertificateBytes bytes{};
  if(!in.read(reinterpret_cast<char*>(bytes.data()),bytes.size()))return std::nullopt;
  if(in.peek()!=std::char_traits<char>::eof()||in.bad())return std::nullopt;
  auto r=decodeSdfCertificate(bytes);
  if(!r||!(r->key==key))return std::nullopt;
  return r;
 }
 // Single writer per directory, trusted local cook output. Rename provides
 // atomic visibility where supported; no power-loss durability guarantee.
 bool save(const SdfCertificateRecord& r)const{
  auto bytes=encodeSdfCertificate(r);if(!bytes)return false;
  std::error_code ec;std::filesystem::create_directories(directory_,ec);if(ec)return false;
  auto dst=path(r.key),tmp=dst;tmp+=".tmp";
  {
   std::ofstream out(tmp,std::ios::binary|std::ios::trunc);
   if(!out)return false;
   out.write(reinterpret_cast<const char*>(bytes->data()),bytes->size());
   out.close();if(!out){std::filesystem::remove(tmp,ec);return false;}
  }
  std::filesystem::rename(tmp,dst,ec);
  if(ec){std::filesystem::remove(tmp,ec);return false;}
  return true;
 }
};
}
