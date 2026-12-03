#pragma once
#include "engine/render/TerrainControlStreamedHeight.h"
#include "engine/render/graph/TextureGraph.h"

namespace aiverse::render {
// Asset-time bridge for the canonical CPU graph evaluator and its mip builder.
// Only the scalar height output is accepted; no GPU handle is treated as CPU data.
inline std::vector<TerrainDisplacementHeightMip> bakeTerrainControlGraphHeight(const texture_graph::Program& program){
    const auto target=program.outputs.find("height");
    if(target==program.outputs.end()||program.size<=0||!std::has_single_bit(unsigned(program.size)))return {};
    const auto image=texture_graph::evaluate(program,target->second);
    texture_graph::ImageSource samples;
    samples.width=image.width;samples.height=image.height;
    samples.rgb.reserve(size_t(image.width)*image.height);
    for(size_t p=0;p<image.rgba.size();p+=4)samples.rgb.push_back(uint32_t(image.rgba[p])<<16);
    texture_graph::buildImageMips(samples,texture_graph::maxImageSourceBytes);
    std::vector<TerrainDisplacementHeightMip> result;
    for(const auto& mip:samples.mips){
        const auto count=size_t(mip.width)*mip.height;
        auto red=std::make_shared<std::vector<uint8_t>>(count);
        for(size_t i=0;i<count;++i)(*red)[i]=uint8_t(samples.rgb[mip.offset+i]>>16);
        result.push_back({uint32_t(mip.width),uint32_t(mip.height),std::move(red)});
    }
    return result;
}
}
