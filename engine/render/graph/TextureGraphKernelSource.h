// Typed materialized compute ABI. Source generation only, no device calls.
// The texts come from engine/fledge/texture_shaders.fdg.
#pragma once
#include "engine/gfx/BufferTextureCopy.h"
#include <cstddef>
#include <string>
#include <vector>

namespace nemi::render::texture_graph::gpu {
struct Source {std::string msl,reason,glsl;};
// The text for a graphics card of a text of texture_shaders.fdg: with the shader functions that it names.
std::string metalSource(std::string s);
std::string glslSource(std::string s);
enum class KernelValue { Scalar, Vector, PackedBytes };
Source materializedKernel(KernelValue output,const std::vector<KernelValue>& inputs,int n,
        const std::string& body,const std::string& common={},bool imageSource=false);
Source packMaterializedKernelAt(KernelValue input,int n,size_t rowTexels=0,bool radiancePreview=false);
Source packRadianceFloatKernel(int n);
inline Source packMaterializedKernel(KernelValue input,int n){return packMaterializedKernelAt(input,n);}
// GPU transfer uses the same quantization as the tight CPU-oracle readback
// path but writes only logical texels in the portable padded row layout.
struct TextureTransferPack {
    Source source;
    gfx::BufferTextureCopy2D copy;
    size_t bufferBytes=0;
};
TextureTransferPack packRadianceTextureKernel(int n,size_t bpp);
TextureTransferPack packMaterializedTextureKernel(KernelValue input,int n);
} // namespace nemi::render::texture_graph::gpu
