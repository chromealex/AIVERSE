#include "HumanMaterials.h"
#include "engine/fledge/Call.h"
#include "engine/render/Subsurface.h"
#include <memory>
#include <stdexcept>
#include <type_traits>

namespace nemi::vivid {
using namespace fledge::detail;

render::Material humanMaterial(HumanSurface surface,const HumanDNA& dna,
                               HumanMaterialQuality quality) {
    static constexpr const char* names[]={"VIVID skin","VIVID layered iris","VIVID sclera","VIVID cornea","VIVID groom","VIVID eyelash","VIVID teeth"};
    dna.validate();
    PersonMaterial made{};
    const ThreadMemory memory;
    const auto graph=text(nemi_fdg_person_surface(int(surface),value(dna.skin),value(dna.eyes),value(dna.groom),int(quality),{&made,1}));
    render::Material m;
    m.name=names[std::size_t(surface)];
    m.baseColor={made.colour.x,made.colour.y,made.colour.z,made.alpha};
    m.roughness=made.roughness;
    m.metallic=0;
    m.vertexColors=false;
    m.shading=render::ShadingModel(made.shading);
    m.humanProfile={made.gloss_a,made.gloss_b};
    if(made.clear) {
        m.alpha=render::AlphaMode::Blend;
        m.castShadow=false;
    }
    if(made.thin)m.doubleSided=true;
    // The universal subsurface block, preset "skin" (engine/assets/materials/subsurface-presets.json).
    if(made.scatter>=0)m.subsurface=render::scaledSubsurface(render::subsurfacePreset("skin"),made.scatter);
    if(!graph.empty()) {
        m.shaderGraph=std::make_shared<const render::graph::Program>(render::graph::compile(Json::parse(graph),"material"));
        const auto budget=humanMaterialBudget(quality);
        if(m.shaderGraph->nodes>budget.maxNodes||m.shaderGraph->samples>budget.maxSamples)
            throw std::runtime_error("VIVID material graph exceeded quality budget");
    }
    return m;
}
render::Material humanMaterial(HumanSurface surface,const HumanDNA& dna) {
    return humanMaterial(surface,dna,HumanMaterialQuality::High);
}
render::Material humanMaterialFromSource(HumanSurface surface,
                                        const HumanDNA& dna,
                                        const render::Material& source,
                                        HumanMaterialQuality quality) {
    auto dst=humanMaterial(surface,dna,quality);
    // The imported texture array remains in the owning render::Model; its
    // integer indices are still valid after remapping the material factors.
    dst.baseTex=source.baseTex;
    dst.mrTex=source.mrTex;
    dst.normalTex=source.normalTex;
    dst.occlusionTex=source.occlusionTex;
    dst.emissiveTex=source.emissiveTex;
    dst.teamTex=source.teamTex;
    dst.normalScale=source.normalScale;
    dst.occlusionStrength=source.occlusionStrength;
    dst.uvScale=source.uvScale;
    dst.uvOffset=source.uvOffset;
    dst.uvRotation=source.uvRotation;
    dst.emissive=source.emissive;
    dst.emissiveStrength=source.emissiveStrength;
    dst.name=source.name;
    if(surface==HumanSurface::Hair || surface==HumanSurface::Eyelash) {
        dst.doubleSided=true;
        dst.alpha=source.alpha;   // preserve artist alpha-masked hair cards
        dst.alphaCutoff=source.alphaCutoff;
        dst.transparent=source.transparent;
        dst.baseColor.w=source.baseColor.w;
    }
    // Cornea always retains the DNA tear-film transparent material; imported
    // alpha modes do not turn the corneal shell into an opaque depth writer.
    return dst;
}

render::Material humanMaterialFromSource(HumanSurface surface,
                                        const HumanDNA& dna,
                                        const render::Material& source) {
    return humanMaterialFromSource(surface,dna,source,
                                   HumanMaterialQuality::High);
}
HumanSurfaceMaterials humanMaterials(const HumanDNA& dna,
                                     HumanMaterialQuality quality) {
    return {humanMaterial(HumanSurface::Skin,dna,quality),
            humanMaterial(HumanSurface::Iris,dna,quality),
            humanMaterial(HumanSurface::Sclera,dna,quality),
            humanMaterial(HumanSurface::Cornea,dna,quality),
            humanMaterial(HumanSurface::Hair,dna,quality),
            humanMaterial(HumanSurface::Eyelash,dna,quality),
            humanMaterial(HumanSurface::Teeth,dna,quality)};
}
HumanSurfaceMaterials humanMaterials(const HumanDNA& dna) {
    return humanMaterials(dna,HumanMaterialQuality::High);
}

} // namespace nemi::vivid
