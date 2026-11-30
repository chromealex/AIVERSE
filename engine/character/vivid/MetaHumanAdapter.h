#pragma once
// MetaHuman compatibility adapter (no Unreal at runtime).
//
// Input: an ordinary render::Model imported from a permitted MetaHuman export
// (glTF/GLB/FBX produced by Unreal's exporter or the metahuman-to-glb
// companion). The adapter never reads proprietary .dna at runtime and never
// links Epic code: it recognises MetaHuman naming conventions and produces the
// VIVID setup for that character, plus an explicit report of what is and is
// not supported:
//  - detection (UE5 MetaHuman skeleton + FaceMesh / head shader naming);
//  - material roles for HumanAppearance (skin, eyes, lashes, hair, cloth;
//    eye shells, tear/edge, saliva and cartilage are reported as hidden);
//  - face mesh selection for HumanFaceShape (face, brows, lashes);
//  - ARKit facial channel coverage per face mesh against VIVID's 52 channels;
//  - skeleton facts: head bone, FACIAL_* joints, corrective joints (whose
//    RigLogic drivers are NOT evaluated), skins, LOD levels.
#include "engine/data/Json.h"
#include "engine/render/Model.h"
#include "engine/render/Animation.h"
#include <string>
#include <vector>
namespace aiverse::vivid {
struct MetaHumanReport {
    bool detected=false;
    int score=0;                          // evidence count (>=3 = MetaHuman)
    std::string headBone;
    std::vector<std::string> faceMeshes;  // for HumanFaceShape::meshes
    std::vector<std::pair<std::string,std::string>> materialRoles; // material -> role
    std::vector<std::string> hiddenMaterials; // eye shell / edge / saliva / cartilage
    std::vector<std::string> channelsFound,channelsMissing; // ARKit vs VIVID 52
    int facialJoints=0,correctiveJoints=0,skins=0,lodLevels=1;
    std::vector<std::string> notes;       // unsupported / partial features, plainly
    // Look values measured from the package (baked eye maps: painted iris, iris centre and radius).
    std::vector<std::pair<std::string,float>> lookValues;
    Json toJson() const;
    Json look() const;                    // HumanAppearance JSON with the roles
    Json face() const;                    // HumanFaceShape JSON with the meshes
};
MetaHumanReport adaptMetaHuman(const render::Model& model);

struct HumanAppearance;
// metahuman-to-glb companion material spec (mh_materials.json:
// {materials:[{material_name, kind: skin|hair|cloth|..., face_slot?, params{...}}]}).
// Adds the material roles it names to `look` (skin, hair, cloth, eyelashes ->
// lashes, eye materials with params.eye_pole_uv -> eyes; their pole, iris and
// pupil radii and iris colour become the look's eye optics, in the material's
// transformed UV). For cloth, the UE packed
// region mask in the glTF colour slot is baked into a new sRGB image
// mix(diffuse_color_1, diffuse_color_2, mask[mask_channel]) when the model still
// holds the mask pixels (as tools/vivid-dna-import/bake_materials.cjs does
// offline); otherwise colour 1 is used uniformly. Unknown materials and
// malformed entries are skipped. Returns the number of matched materials.
// `baked`: the model is the output of the offline package step (tools/vivid-dna-import/package_metahuman.cjs,
// the same baker as Studio's packages): cloth colours, coverage and iris are already in its images, so
// only the roles and eye optics are taken (painted iris: eyes.bakedIris, pole in mesh UV).
int applyMetaHumanMaterialSpec(render::Model& model,const Json& spec,HumanAppearance& look,bool baked=false);
// Groom cards exported as UNSKINNED meshes beside the skeleton (hair, eyebrows,
// beard, mustache, lashes, peach fuzz) are re-parented to the head joint of the
// face skin, keeping their bind world transform, so they follow the animated
// head like the face. Nodes already under a head joint are left alone.
// Re-finalizes the Model; returns how many card nodes were attached.
int bindMetaHumanGrooms(render::Model& model);
// Alpha-blended groom cards (hair, brows, beard, lashes) become alpha-tested
// (cutoff `cutoff`): order-independent and stable frame to frame under TAA,
// instead of per-frame re-sorted blending. Returns how many materials changed.
int maskMetaHumanCards(render::Model& model,float cutoff=0.33f);
// MetaHuman hides body regions under each garment with outfit masks that the
// glTF exports do not carry; without them the skinned body pokes through cloth
// in motion. Conservative replacement: a body-skin triangle is removed when all
// three bind-pose vertices lie within `radius` of a garment vertex AND behind
// that garment surface (opposite its normal), or up to 1.5 cm in front of it but
// within 1.2 cm of the garment vertex sideways (already poking through at bind),
// AND it is enclosed: of rays over its outward hemisphere (at the vertex and 2.5 cm
// up and down the surface from it), cosine-weighted, less than `visibleFraction` escapes the
// garments within 40 cm. Skin seen through an open collar, neckline, sleeve or hem
// opening is therefore kept, with a margin; skin under the cloth that only leaks
// grazing rays along the gap is hidden.
// Positions are the skinned bind pose. Body = skinned meshes with a body-skin
// material (BodySynthesized / Body_Baked) plus the skin primitives of the face
// mesh (head_shader / Face_Skin: it reaches down the neck); garments = the other skinned
// meshes except face and groom cards. Call on the CPU model before upload.
// Returns the number of hidden body triangles.
int cullMetaHumanBodyUnderClothing(render::Model& model,float radius=0.03f,float visibleFraction=0.05f);
// Strand direction for groom cards: every card (connected component of a card mesh primitive) gets
// its principal (longest) axis as the vertex tangent, oriented root -> tip (away from the head
// centre), so VIVID's anisotropic hair lobes run along the strands. Call before upload; returns the
// number of cards oriented.
int orientMetaHumanCardTangents(render::Model& model);
// Some MetaHuman Creator exports (seen on garments and bodies of "baked" packages) carry skin weights
// that jump between unrelated joints from one vertex to the next (a third of all edges change more
// than half their weight; clean meshes: < 1 %). Linear-blend skinning then tears such a garment as
// soon as a joint leaves the bind pose. A mesh is repaired when more than 8 % of its edges jump:
// weights are diffused over the mesh welded across all its primitives (the joint-palette split cuts
// a garment into several; seams between them must get identical weights), and the four strongest
// joints that every primitive sharing a position can address are kept (palettes unchanged, so no
// draw changes). Call before upload; returns the repaired primitives.
int repairMetaHumanSkinWeights(render::Model& model,int iterations=6);
// Make the report's hidden materials (eye shell/edge, saliva, cartilage)
// fully transparent and shadowless; returns how many were hidden.
int hideMetaHumanMaterials(render::Model& model,const MetaHumanReport& report);

// Presentation-only runtime drivers for a MetaHuman skeleton (NOT RigLogic):
//  - "<bone>_half_<side>" joints follow half of their base joint's rotation;
//  - "lowerarm_twist_0N_<side>" share the hand's roll (N/3);
//  - FACIAL_C_Jaw / FACIAL_L_Eye / FACIAL_R_Eye follow the ARKit channels
//    (jawOpen, eyeLook*) ONLY when the face morphs do not already move the
//    teeth / eyeballs (measured once from the morph deltas).
// Build once per model (needs CPU morph deltas), apply after the clip pose.
struct MetaHumanRig {
    struct Driver{int node=-1,base=-1;render::quat bindNode,bindBase;float factor=0;bool twist=false;};
    std::vector<Driver> drivers;
    int jaw=-1,eyeL=-1,eyeR=-1;
    // Face mesh nodes and the ARKit morph slots they carry: channel -> (node, slot).
    std::vector<std::pair<int,int>> jawOpen,lookUpL,lookDownL,lookInL,lookOutL,lookUpR,lookDownR,lookInR,lookOutR;
    bool empty() const {return drivers.empty()&&jaw<0&&eyeL<0&&eyeR<0;}
    Json toJson() const;
};
MetaHumanRig buildMetaHumanRig(const render::Model& model);
void applyMetaHumanRig(const MetaHumanRig& rig,const render::Model& model,render::Pose& pose);
}
