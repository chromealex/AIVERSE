// Asset-free VIVID character reference builder: head, facial joints,
// layered eyes, mouth, and a separate dynamic groom model.
// Real scanned glTF/FBX humans can use the same DNA/materials/rig APIs.
#pragma once
#include "HumanDNA.h"
#include "HumanGroom.h"
#include "HumanRig.h"
#include "HumanMaterials.h"
#include "SparseMorph.h"
#include "FaceShapeBinding.h"

#include <memory>

namespace aiverse::vivid {
struct HumanPreviewAsset {
    std::unique_ptr<render::Model> head;
    std::unique_ptr<render::Model> hair;
    HumanGroomRuntime groom;
    SparseMorphLibrary facialShapes;
    FaceShapeBinding facialBinding;
    HumanRigBinding rig;
};
// Procedural reference asset for editor/testing, NOT a realistic scan.
// It uses the standard render::Model/Material/ShaderGraph stack, so it
// works with Metal, GL and Vulkan when the underlying RHI supports them.
HumanPreviewAsset generateHumanPreview(const HumanDNA& dna,
                                        GroomQuality quality=GroomQuality::High);
HumanPreviewAsset generateHumanPreview(const HumanDNA& dna,GroomQuality quality,
                                       HumanMaterialQuality materialQuality);
struct VividPresentationSettings;
HumanPreviewAsset generateHumanPreview(const HumanDNA& dna,
                                       const VividPresentationSettings& settings);

// Full-body reference figure: the same procedural VIVID head, layered eyes,
// facial morphs and groom on a semantic presentation skeleton
//   root > pelvis > spine_01 > spine_02 > spine_03 > neck_01 > head
//   spine_03 > clavicle_* > upperarm_* > lowerarm_* > hand_*
//   pelvis > thigh_* > calf_* > foot_*          (_l = +X, _r = -X, faces +Z)
// with unrotated bind joints and rigid ellipsoid body/clothing parts parented
// to them, so MotionWeave's shared walk generator (HumanWalkPreview.h) and
// the preview idle clips (HumanPreviewAnimation.h) drive it unchanged.
// anatomy.heightMeters / shoulderWidth / bodyBuild set the proportions;
// the head keeps its own scale. Units are the head's (head height 1.8 *
// headScale); bounds give the feet (min y) and the stature for placement.
// Procedural pipeline art, NOT a scan or a production body.
struct HumanFigureOutfit {
    render::float3 top{0.16f,0.20f,0.27f};    // linear RGB: shirt and sleeves
    render::float3 bottom{0.09f,0.09f,0.11f}; // trousers
    render::float3 shoes{0.045f,0.04f,0.035f};
    float topRoughness=0.82f,bottomRoughness=0.86f,shoesRoughness=0.45f;
    bool valid() const noexcept;
};
HumanPreviewAsset generateHumanFigure(const HumanDNA& dna,GroomQuality quality,
                                      HumanMaterialQuality materialQuality,
                                      const HumanFigureOutfit& outfit={});
} // namespace aiverse::vivid
