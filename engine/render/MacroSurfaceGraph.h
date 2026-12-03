#pragma once
// Asset-time adapter: retain a validated analytical closure when possible,
// with the ordinary baked normal/height chart as the authoritative fallback.
#include "MacroSurfaceRayBinding.h"

namespace aiverse::render::macro {
inline constexpr uint32_t maxSurfaceGraphCharts=16;
inline constexpr size_t maxSurfaceGraphTexels=1024u*1024u;

// The material explicitly requests that the graph supply BOTH images.
// Reject existing authored normal/height bindings instead of replacing
// them implicitly. Alpha Mask can use ordinary normal-map shading; its
// analytical depth and thin-transmission parity are not enabled here.
inline bool prepareMacroSurfaceGraph(Model& model,Material& material,
        const Json& authored,MaterialProfile profile,std::string* error=nullptr){
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(model.uploadPrepared||model.vb.valid()||model.ib.valid()||
       material.normalTex>=0||material.macroDerivedHeightTex>=0||
       material.shading!=ShadingModel::Pbr||material.shaderGraph||material.transparent||
       (material.alpha!=AlphaMode::Opaque&&material.alpha!=AlphaMode::Mask)||
       profile.mode!=MaterialMode::NormalHeight||!validMaterialProfile(profile))
        return fail("MACRO surface graph needs an unpublished ordinary PBR material without a competing normal or height source");
    try{
        // No filesystem or GPU resolver in embedded asset graphs. External
        // image references use the existing editor bake-set workflow.
        const auto program=texture_graph::compile(authored);
        texture_graph::MetricNormalSpec metric;
        if(!surfaceGraphMetric(program,metric,error))return false;
        if(profile.tileMetresU!=metric.tileU||profile.tileMetresV!=metric.tileV||
           profile.maxDisplacementMetres!=metric.bound)
            return fail("MACRO material and surface graph metric/bound mismatch");
        size_t used=0;uint32_t charts=0;
        for(const auto& image:model.images){
            if(image.tex.valid())return fail("MACRO surface graph requires unuploaded Model images");
            if(image.name.starts_with("#macro-surface/height/")){
                ++charts;
                if(image.width>0&&image.height>0){
                    const uint64_t count=uint64_t(image.width)*uint64_t(image.height);
                    if(count>maxSurfaceGraphTexels-used)return fail("MACRO surface graph model budget exceeded");
                    used+=size_t(count);
                }
            }
        }
        const size_t count=size_t(program.size)*program.size;
        if(charts>=maxSurfaceGraphCharts||count>maxSurfaceGraphTexels-used||
           model.images.size()>size_t(std::numeric_limits<int>::max())-2)
            return fail("MACRO surface graph model budget exceeded");
        auto images=texture_graph::evaluateMany(program,{program.outputs.at("height"),program.outputs.at("normal")});
        if(images.size()!=2||images[0].rgba.size()!=count*4||images[1].rgba.size()!=count*4)
            return fail("MACRO surface graph output extent mismatch");
        const int base=int(model.images.size());
        for(auto& image:images){
            image.repeat=true;image.nearest=false;image.preserveAlphaCoverage=false;
        }
        images[0].name="#macro-surface/height/"+std::to_string(base);
        images[1].name="#macro-surface/normal/"+std::to_string(base);
        // Optional analytic source, compiled from the SAME checked program.
        // Unsupported pure closures keep the previous baked route unchanged.
        std::shared_ptr<const SurfaceRayBinding> rayBinding;
        if(auto ray=SurfaceRayProgram::compile(program)){
            for(auto& image:images)
                image.sharedRgba=std::make_shared<const std::vector<uint8_t>>(std::move(image.rgba));
            rayBinding=std::make_shared<const SurfaceRayBinding>(std::move(*ray),images[0],images[1],program.size);
        }
        // Reserve before publication. No texture ownership transfer or
        // graph evaluation occurs after material bindings become visible.
        model.images.reserve(model.images.size()+2);
        model.images.push_back(std::move(images[0]));
        model.images.push_back(std::move(images[1]));
        profile.heightTex=base;
        material.normalTex=base+1;material.normalScale=1.f;material.macro=profile;
        material.macroSurfaceRay=std::move(rayBinding);
        model.markMaterialChanged();
        if(error)error->clear();return true;
    }catch(const std::exception& e){if(error)*error=e.what();return false;}
}
} // namespace aiverse::render::macro
