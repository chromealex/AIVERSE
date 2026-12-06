// Opt-in hybrid variants of the existing diffuse/PBR direct kernels.
// Keep the original shader strings unchanged, including checked alpha,
// relief and GPU-refit variants. Exact and stochastic use the same lookup.
#pragma once
#include "LumaWeaveFullscreenMetalShader.h"
#include "LumaWeavePbrMetalShader.h"
#include "LumaWeaveVulkanShaders.h"
#include "VirtualShadowLocalSamplingShaders.h"
#include <string>
#include <string_view>

namespace aiverse::render {
namespace luma_vsm_kernel {
inline bool replaceOnce(std::string& s,std::string_view from,std::string_view to){
    const auto at=s.find(from);
    if(at==std::string::npos||s.find(from,at+from.size())!=std::string::npos)return false;
    s.replace(at,from.size(),to);return true;
}
// Decode the compact sidecar as 16-byte words. CPU validates all lengths,
// ordinal/identity, stamp and map bytes; kernel rechecks version, route,
// ordinal and both key halves. No lookup by truncated key.
inline constexpr char lookupBody[]=R"(
LVK_FN float lumaVsmLookup(uint id,LumaLight light,vec3 world,vec3 normal,LVK_ARGS){
    if(light.settings.z<=.5)return 1.0;
    uvec4 head=LVK_WORD(0u);
    if(head.x!=1u||head.y!=LVK_COUNT||id>=head.y||head.z>16u||
       head.w!=48u+32u*head.y)return -1.0;
    uvec4 identity=LVK_WORD(3u+id*2u),route=LVK_WORD(4u+id*2u);
    if(identity.x!=light.identity.x||identity.y!=light.identity.y||
       route.z!=id||route.w!=light.identity.z)return -1.0;
    if(route.x==4u)return 1.0;
    if(route.x==2u||route.x>4u||route.y>=head.z||route.w>1u||
       (identity.z==0u&&identity.w==0u))return -1.0;
    uint start=head.w/16u+route.y*26u;
    LocalVsmSampleU u;
    u.position=LVK_FLOAT(LVK_WORD(start));
    u.layoutInfo=LVK_FLOAT(LVK_WORD(start+1u));
    for(uint f=0u;f<6u;++f){
        uint row=start+2u+f*4u;
        u.faces[f].right=LVK_FLOAT(LVK_WORD(row));
        u.faces[f].up=LVK_FLOAT(LVK_WORD(row+1u));
        u.faces[f].forward=LVK_FLOAT(LVK_WORD(row+2u));
        u.faces[f].params=LVK_FLOAT(LVK_WORD(row+3u));
    }
    // Same receiver offset as the existing BVH path. Near-plane/edge
    // failures or incomplete filters return negative and trace normally.
    return localVsmVisibility(u,world+normal*.02,0.0,atlas,table);
}
)";
inline std::string metalLookup(){
    auto helpers=local_vsm_sampling_shader::metalHelpers();
    if(!replaceOnce(helpers,"constant LocalVsmSampleU& u","thread const LocalVsmSampleU& u"))return {};
    return std::string(local_vsm_sampling_shader::metalStruct)+helpers+R"(
#define vec3 float3
#define uvec4 uint4
#define LVK_FN inline
#define LVK_ARGS device const uint4* words,uint sourceCount,depth2d<float> atlas,texture2d_array<float,access::read> table
#define LVK_COUNT sourceCount
#define LVK_WORD(i) words[i]
#define LVK_FLOAT(v) as_type<float4>(v)
)"+lookupBody+R"(
#undef vec3
#undef uvec4
#undef LVK_FN
#undef LVK_ARGS
#undef LVK_COUNT
#undef LVK_WORD
#undef LVK_FLOAT
)";
}
inline std::string glslLookup(){
    return std::string(local_vsm_sampling_shader::glslStruct)+local_vsm_sampling_shader::glslHelpers()+R"(
layout(set=0,binding=9) uniform sampler2D lumaVsmAtlas;
layout(set=0,binding=10) uniform sampler2DArray lumaVsmTable;
#define LVK_FN
#define LVK_ARGS uint wordBase,uint sourceCount,sampler2D atlas,sampler2DArray table
#define LVK_COUNT sourceCount
#define LVK_WORD(i) cellData[wordBase+(i)]
#define LVK_FLOAT(v) uintBitsToFloat(v)
)"+lookupBody+R"(
#undef LVK_FN
#undef LVK_ARGS
#undef LVK_COUNT
#undef LVK_WORD
#undef LVK_FLOAT
)";
}
inline std::string metal(bool pbr){
    std::string s=pbr?AIVERSE_MSL_LUMAWEAVE_SCREEN_PBR:AIVERSE_MSL_LUMAWEAVE_FULLSCREEN;
    const auto helper=metalLookup();
    if(helper.empty()||!replaceOnce(s,"kernel void cs_main(",helper+"\nkernel void cs_main(")||
       !replaceOnce(s,"constant LumaScreenParams& p [[buffer(8)]],",
          "device const uint4* vsmWords [[buffer(6)]],\n    depth2d<float> vsmAtlas [[texture(6)]],\n    texture2d_array<float,access::read> vsmTable [[texture(7)]],\n    constant LumaScreenParams& p [[buffer(8)]],")||
       !replaceOnce(s,"LumaLight selected=lights[0];","LumaLight selected=lights[0];uint selectedId=0u;"))return {};
    if(pbr){
        if(!replaceOnce(s,"selected=light;","selected=light;selectedId=id;")||
           !replaceOnce(s,"if(light.settings.z>.5f && p.control.x!=0u) {",
              "float visibility=lumaVsmLookup(id,light,world,N,vsmWords,p.limits.x,vsmAtlas,vsmTable);\n"
              "            if(visibility>=0.0f){exact+=rgb*visibility;continue;}\n"
              "            if(light.settings.z>.5f && p.control.x!=0u) {")||
           !replaceOnce(s,"bool occluded=false;","float visibility=lumaVsmLookup(selectedId,selected,world,N,vsmWords,p.limits.x,vsmAtlas,vsmTable);\n"
              "        bool occluded=false;")||
           !replaceOnce(s,"if(selected.settings.z>.5f && p.control.x!=0u) {",
              "if(visibility<0.0f && selected.settings.z>.5f && p.control.x!=0u) {")||
           !replaceOnce(s,"if(!occluded)direct+=contribution*(totalWeight/selectedWeight);",
              "if(!occluded)direct+=contribution*(totalWeight/selectedWeight)*(visibility>=0.0f?visibility:1.0f);"))return {};
    }else{
        if(!replaceOnce(s,"weight=w;selected=l;contribution=c;break;","weight=w;selected=l;selectedId=id;contribution=c;break;")||
           !replaceOnce(s,"if(l.settings.z>.5f && p.control.x!=0u) {",
              "float visibility=lumaVsmLookup(id,l,world,normal,vsmWords,p.limits.x,vsmAtlas,vsmTable);\n"
              "            if(visibility>=0.0f){exact+=c*visibility;continue;}\n"
              "            if(l.settings.z>.5f && p.control.x!=0u) {")||
           !replaceOnce(s,"bool blocked=false;","float visibility=lumaVsmLookup(selectedId,selected,world,normal,vsmWords,p.limits.x,vsmAtlas,vsmTable);\n"
              "        bool blocked=false;")||
           !replaceOnce(s,"if(selected.settings.z>.5f && p.control.x!=0u) {",
              "if(visibility<0.0f && selected.settings.z>.5f && p.control.x!=0u) {")||
           !replaceOnce(s,"if(!blocked)direct+=contribution*(totalWeight/weight);",
              "if(!blocked)direct+=contribution*(totalWeight/weight)*(visibility>=0.0f?visibility:1.0f);"))return {};
    }
    return s;
}
inline std::string glsl(bool pbr){
    std::string s=pbr?luma_vk::kDirectPbr:luma_vk::kDirect;
    if(!replaceOnce(s,"void main() {",glslLookup()+"\nvoid main() {")||
       !replaceOnce(s,"LumaLight selected=lights[0];","LumaLight selected=lights[0];uint selectedId=0u;")||
       !replaceOnce(s,"weight=w;selected=l;contribution=c;break;","weight=w;selected=l;selectedId=id;contribution=c;break;")||
       !replaceOnce(s,"if(l.settings.z>0.5 && p.control.x!=0u) {",
          "float visibility=lumaVsmLookup(id,l,world,normal,uint(p.prevEye.x),p.limits.x,lumaVsmAtlas,lumaVsmTable);\n"
          "            if(visibility>=0.0){exact+=c*visibility;continue;}\n"
          "            if(l.settings.z>0.5 && p.control.x!=0u) {")||
       !replaceOnce(s,"bool blocked=false;","float visibility=lumaVsmLookup(selectedId,selected,world,normal,uint(p.prevEye.x),p.limits.x,lumaVsmAtlas,lumaVsmTable);\n"
          "        bool blocked=false;")||
       !replaceOnce(s,"if(selected.settings.z>0.5 && p.control.x!=0u) {",
          "if(visibility<0.0 && selected.settings.z>0.5 && p.control.x!=0u) {")||
       !replaceOnce(s,"if(!blocked)direct+=contribution*(totalWeight/weight);",
          "if(!blocked)direct+=contribution*(totalWeight/weight)*(visibility>=0.0?visibility:1.0);"))return {};
    return s;
}
} // namespace luma_vsm_kernel
} // namespace aiverse::render
