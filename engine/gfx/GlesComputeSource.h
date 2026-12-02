#pragma once
#include <bit>
#include <cstdint>
#include <string>
#include <string_view>

namespace aiverse::gfx {
// Explicit portable compute subset: ordinary SSBOs, one std140 UBO,
// sampler2D inputs and an opt-in single write-only rgba16f image2D.
// Never translate arbitrary Vulkan descriptors, ray queries or push constants.
inline constexpr uint32_t kGlesComputeSlotMask=0xffu,kGlesComputeUniformBinding=8;
inline uint32_t glesComputeBinding(uint32_t mask,uint32_t slot){
 return slot<8&&(mask&(1u<<slot))?uint32_t(std::popcount(mask&((1u<<slot)-1u))):UINT32_MAX;
}
inline std::string makeGlesComputeSource(std::string_view source,bool mixed,
 uint32_t buffers,uint32_t sampled,bool rgba16fOutput=false){
 if(!buffers||(buffers&~kGlesComputeSlotMask)||(sampled&~kGlesComputeSlotMask)||(!mixed&&(sampled||rgba16fOutput)))return {};
 std::string out="#version 310 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\n";
 if(rgba16fOutput)out+="precision highp image2D;\n";
 constexpr std::string_view version="#version 450";
 if(source.starts_with(version)){
  const auto nl=source.find('\n');if(nl==source.npos)return {};
  source.remove_prefix(nl+1);
 }else if(source.find("#version")!=source.npos)return {};
 // Callers opt in only for their own known compute shaders. The compact
 // physical binding namespace is distinct from the Vulkan binding layout.
 // Inactive preprocessor branches can contain unused slot declarations.
 size_t pos=0;uint32_t uniformBlocks=0,imageBlocks=0;
 while(pos<source.size()){
  const auto at=source.find("layout(",pos);
  if(at==source.npos){out.append(source.substr(pos));break;}
  out.append(source.substr(pos,at-pos));
  const auto end=source.find(')',at+7);if(end==source.npos)return {};
  auto layout=source.substr(at+7,end-at-7);
  std::string compact;
  for(char ch:layout)if(ch!=' '&&ch!='\t'&&ch!='\r'&&ch!='\n')compact+=ch;
  // Only the storage-buffer RtDeform variant may retain an inactive
  // buffer_reference declaration; the ES compiler removes that branch.
  const auto bind=compact.find("binding=");
  if(bind==compact.npos){
   if(compact.find("push_constant")!=compact.npos||compact.find("set=")!=compact.npos)return {};
   out.append(source.substr(at,end-at+1));pos=end+1;continue;
  }
  if(compact.starts_with("set=0,"))compact.erase(0,6);
  if(compact.find("set=")!=compact.npos)return {};
  const auto b=compact.find("binding=");
  size_t digit=b+8,stop=digit;
  uint32_t binding=0;
  while(stop<compact.size()&&compact[stop]>='0'&&compact[stop]<='9'){
   if(binding>1000)return {};
   binding=binding*10+uint32_t(compact[stop++]-'0');
  }
  if(stop==digit)return {};
  const bool storage=compact.find("std430")!=compact.npos;
  const bool uniform=compact.find("std140")!=compact.npos;
  // Do not discard extra qualifiers such as image formats or nonzero sets.
  const std::string bindingText="binding="+std::to_string(binding);
  if(storage&&compact!="std430,"+bindingText&&compact!=bindingText+",std430")return {};
  if(uniform&&compact!="std140,"+bindingText&&compact!=bindingText+",std140")return {};
  const bool image=compact==bindingText+",rgba16f"||compact=="rgba16f,"+bindingText;
  if(!storage&&!uniform){
   if(!image&&compact!=bindingText)return {};
   auto tail=source.substr(end+1);
   const auto start=tail.find_first_not_of(" \t\r\n");
   if(start==tail.npos)return {};
   tail.remove_prefix(start);
   if(image){
    if(!mixed||!rgba16fOutput||binding!=0||++imageBlocks!=1||
       (!tail.starts_with("writeonly uniform image2D ")&&!tail.starts_with("writeonly uniform highp image2D ")))return {};
   }else if(!tail.starts_with("uniform sampler2D ")&&!tail.starts_with("uniform highp sampler2D "))return {};
  }
  if(storage&&uniform)return {};
  if(storage){
   if(binding<(mixed?12u:0u)||binding>=(mixed?20u:8u))return {};
   const auto slot=binding-(mixed?12u:0u);
   auto mapped=glesComputeBinding(buffers,slot);
   // A disabled #ifdef declaration has no active block. If it becomes
   // active unexpectedly, link reflection rejects the binding/count.
   if(mapped==UINT32_MAX)mapped=8u+slot;
   out+="layout(std430,binding="+std::to_string(mapped)+")";
  }else if(uniform){
   if(binding!=(mixed?16u:8u)||++uniformBlocks!=1)return {};
   out+="layout(std140,binding=8)";
  }else if(image){
   out+="layout(rgba16f,binding=0)";
  }else{
   if(!mixed||binding<4||binding>=12)return {};
   const auto mapped=glesComputeBinding(sampled,binding-4);
   if(mapped==UINT32_MAX)return {};
   out+="layout(binding="+std::to_string(mapped)+")";
  }
  pos=end+1;
 }
 return uniformBlocks==1&&imageBlocks==(rgba16fOutput?1u:0u)?out:std::string{};
}
}
