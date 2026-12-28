// Typed materialized compute ABI. Source generation only, no device calls.
#pragma once
#include "engine/gfx/BufferTextureCopy.h"
#include "engine/render/shaders/generated/macro_morph.h"
#include "engine/render/shaders/generated/texture_formula.h"
#include "engine/render/shaders/generated/texture_patterns.h"
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>
#include <utility>

namespace nemi::render::texture_graph::gpu {
struct Source {std::string msl,reason,glsl;};
enum class KernelValue { Scalar, Vector, PackedBytes };
inline void replaceShaderToken(std::string& source,const std::string& from,const std::string& to){
    size_t at=0;
    while((at=source.find(from,at))!=std::string::npos){source.replace(at,from.size(),to);at+=to.size();}
}
// The functions of engine/render/shaders that a shader made here calls. Each stands in its text as one of these lines until the
// text for Metal or for GLSL is made of it.
inline constexpr const char* useMacroMorph="//use macro_morph\n";
inline constexpr const char* useTexturePatterns="//use texture_patterns\n";
inline constexpr const char* useTextureFormula="//use texture_formula\n";
inline std::string withFunctions(std::string s,bool metal){
    replaceShaderToken(s,useMacroMorph,metal?macro_morph::kMetal:macro_morph::kGlsl);
    replaceShaderToken(s,useTexturePatterns,metal?texture_patterns::kMetal:texture_patterns::kGlsl);
    replaceShaderToken(s,useTextureFormula,metal?texture_formula::kMetal:texture_formula::kGlsl);
    return s;
}
inline std::string metalSource(std::string s){return withFunctions(std::move(s),true);}
inline std::string materializedGlsl(std::string s){
    replaceShaderToken(s,"float2","vec2");replaceShaderToken(s,"float3","vec3");
    replaceShaderToken(s,"float4","vec4");replaceShaderToken(s,"uint3","uvec3");
    replaceShaderToken(s,"int2","ivec2");return withFunctions(std::move(s),false);
}
inline const char* kernelType(KernelValue type){
    switch(type){case KernelValue::Scalar:return "float";case KernelValue::Vector:return "float4";case KernelValue::PackedBytes:return "uint";}
    throw std::invalid_argument("invalid kernel value type");
}
inline Source materializedKernel(KernelValue output,const std::vector<KernelValue>& inputs,int n,
        const std::string& body,const std::string& common={},bool imageSource=false){
    if(n<8||n>1024||inputs.size()>3||body.empty())throw std::invalid_argument("invalid materialized kernel shape");
    std::string msl="#include <metal_stdlib>\nusing namespace metal;\n"+common+"\nkernel void cs_main(device "+kernelType(output)+"* result [[buffer(0)]]";
    std::string glsl=common+"\nlayout(std430,set=0,binding=12) writeonly buffer Result { "+kernelType(output)+" result[]; };\n";
    for(size_t i=0;i<inputs.size();++i){
        if(inputs[i]==KernelValue::PackedBytes&&!(imageSource&&inputs.size()==1&&(output==KernelValue::Vector||output==KernelValue::Scalar)))throw std::invalid_argument("packed bytes cannot feed graph node");
        const auto index=std::to_string(i),binding=std::to_string(i+1);
        msl+=",device const "+std::string(kernelType(inputs[i]))+"* input"+index+" [[buffer("+binding+")]]";
        glsl+="layout(std430,set=0,binding="+std::to_string(13+i)+") readonly buffer Input"+index+" { "+kernelType(inputs[i])+" input"+index+"[]; };\n";
    }
    const std::string guard="const uint n="+std::to_string(n)+"u;if(tid>=n*n)return;\n";
    msl+=",uint tid [[thread_position_in_grid]]){\n"+guard+body+"\n}\n";
    glsl+="void main(){uint tid=gl_GlobalInvocationID.x;\n"+guard+body+"\n}\n";
    return {metalSource(std::move(msl)),{},materializedGlsl(std::move(glsl))};
}
inline Source packMaterializedKernelAt(KernelValue input,int n,const std::string& index,bool radiancePreview=false){
    if(input==KernelValue::PackedBytes)throw std::invalid_argument("already packed");
    const std::string sample=input==KernelValue::Scalar?"float3(input0[tid])":"input0[tid].xyz";
    const std::string exposed="max("+sample+",float3(0.0f))";
    const std::string display=radiancePreview?"("+exposed+"/(float3(1.0f)+"+exposed+"))":sample;
    return materializedKernel(KernelValue::PackedBytes,{input},n,
        "uint3 rgb=uint3(floor(clamp("+display+",0.0f,1.0f)*255.0f+0.5f));\n"
        "result["+index+"]=rgb.x|(rgb.y<<8)|(rgb.z<<16)|0xff000000u;");
}
inline Source packRadianceFloatKernel(int n){
    return materializedKernel(KernelValue::Vector,{KernelValue::Vector},n,"result[tid]=input0[tid];");
}
inline Source packMaterializedKernel(KernelValue input,int n){
    return packMaterializedKernelAt(input,n,"tid");
}
// GPU transfer uses the same quantization as the tight CPU-oracle readback
// path but writes only logical texels in the portable padded row layout.
struct TextureTransferPack {
    Source source;
    gfx::BufferTextureCopy2D copy;
    size_t bufferBytes=0;
};
inline TextureTransferPack packRadianceTextureKernel(int n,size_t bpp){
    if(n<8||n>1024||(bpp!=8&&bpp!=16))throw std::invalid_argument("invalid HDR texture transfer layout");
    const auto layout=gfx::rgbaCopyLayout(n,n,bpp);
    const auto stride=std::to_string(layout.rowPitchBytes/bpp);
    const std::string index="(tid/n)*"+stride+"u+tid%n";
    Source source;
    if(bpp==16)source=materializedKernel(KernelValue::Vector,{KernelValue::Vector},n,"result["+index+"]=input0[tid];");
    else{
        const std::string base="uint dst=2u*("+index+");float4 value=input0[tid];";
        source=materializedKernel(KernelValue::PackedBytes,{KernelValue::Vector},n,
            base+"result[dst]=as_type<uint>(half2(value.xy));result[dst+1u]=as_type<uint>(half2(value.zw));");
        replaceShaderToken(source.glsl,"as_type<uint>(half2(value.xy))","packHalf2x16(value.xy)");
        replaceShaderToken(source.glsl,"as_type<uint>(half2(value.zw))","packHalf2x16(value.zw)");
    }
    return {std::move(source),{n,n,0,layout.rowPitchBytes,false,bpp},layout.bytes};
}
inline TextureTransferPack packMaterializedTextureKernel(KernelValue input,int n){
    if(n<8||n>1024)throw std::invalid_argument("invalid texture transfer extent");
    const auto layout=gfx::rgba8CopyLayout(n,n);
    const auto stride=std::to_string(layout.rowPitchBytes/4);
    return {packMaterializedKernelAt(input,n,"(tid/n)*"+stride+"u+tid%n"),
        {n,n,0,layout.rowPitchBytes},layout.bytes};
}
} // namespace nemi::render::texture_graph::gpu
