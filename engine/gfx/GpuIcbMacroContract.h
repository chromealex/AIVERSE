#pragma once
// Shared shader/resource ABI for the opt-in homogeneous GPU-authored ICB
// MACRO permutations. These are physical shader modes, not logical tiers.
// U6 remains one shared material block; mode 3/4 additionally reads tex13.
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace nemi::gfx {
constexpr std::string_view gpuIcbMacroModeTag="#define NEMI_MACRO_GPU_ICB_MODE ";
constexpr uint8_t invalidGpuIcbMacroMode=255;
inline std::string gpuIcbMacroModeDefine(uint8_t mode){
    return mode>=1&&mode<=4?std::string(gpuIcbMacroModeTag)+char('0'+mode)+"\n":std::string{};
}
inline uint8_t gpuIcbMacroShaderMode(std::string_view source) noexcept {
    const auto at=source.find(gpuIcbMacroModeTag);
    if(at==std::string_view::npos)return 0;
    const auto pos=at+gpuIcbMacroModeTag.size();
    if(pos+1>=source.size()||source[pos]<'1'||source[pos]>'4'||source[pos+1]!='\n'||
       source.find(gpuIcbMacroModeTag,pos)!=std::string_view::npos)return invalidGpuIcbMacroMode;
    return uint8_t(source[pos]-'0');
}
// The mode that the shader itself is made for (NEMI_MACRO of model_macro.fdg), whoever draws it: 0 none.
inline uint8_t macroShaderMode(std::string_view source) noexcept {
    constexpr std::string_view tag="#define NEMI_MACRO ";
    const auto at=source.find(tag);
    if(at==std::string_view::npos)return 0;
    const auto pos=at+tag.size();
    return pos+1<source.size()&&source[pos]>='0'&&source[pos]<='4'&&source[pos+1]=='\n'?uint8_t(source[pos]-'0'):invalidGpuIcbMacroMode;
}
constexpr size_t gpuIcbMacroUniformBytes(uint8_t mode) noexcept {
    return mode==1?48u:mode>=2&&mode<=4?112u:0u;
}
constexpr bool gpuIcbMacroUsesHeight(uint8_t mode) noexcept {return mode==3||mode==4;}
} // namespace nemi::gfx
