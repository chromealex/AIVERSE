// Hierarchical wind masks on render::Model (CPU side, before GPU upload).
//
//   * WindMaskAtlas         one shared atlas per mask library (CPU bytes shared
//                           by every model; optional single GPU upload that all
//                           models borrow).
//   * bindWindRig           writes the per-vertex payload, attaches the rig
//                           table + atlas images and the shared windRigGraph().
//   * rigFromModelNodes     builds the hierarchy from the model's own node tree
//                           (glTF: trunk node -> branch nodes -> leaf nodes),
//                           flattening node transforms into model space.
//   * bindNearest           binds vertices of a single mesh to the nearest
//                           segment of an explicit skeleton.
//   * applyWindSidecar      "<model>.wind.json" + project "wind/masks.json" and
//                           "wind/profiles.json"; called from loadModel.
//
// The work on vertices and the reading of the files is done in Fledge: engine/fledge/wind_rig.fdg and wind_settings.fdg.
#pragma once
#include "engine/render/Model.h"
#include "engine/render/WindRig.h"
#include "engine/render/WindRigShader.h"
#include "engine/data/Json.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace nemi::render::wind {

class WindMaskAtlas {
public:
    static std::shared_ptr<WindMaskAtlas> fromLibrary(const WindMaskLibrary& lib);
    const std::shared_ptr<const std::vector<uint8_t>>& rgba() const { return rgba_; }
    int width() const { return width_; }
    int height() const { return height_; }
    uint64_t key() const { return key_; }
    size_t masks() const { return masks_; }
    // Optional: upload once; models created AFTER this borrow the texture.
    bool upload(gfx::Device& dev);
    // Owner releases after every borrowing model has been retired.
    void release(gfx::Device& dev) { if (tex_.valid()) dev.destroyTexture(tex_); tex_ = {}; }
    gfx::TextureHandle texture() const { return tex_; }
private:
    std::shared_ptr<const std::vector<uint8_t>> rgba_;
    int width_ = 0, height_ = 0;
    uint64_t key_ = 0;
    size_t masks_ = 0;
    gfx::TextureHandle tex_;
};

// Per-vertex binding, parallel to Model::vertices. node = kNoNode leaves the
// vertex rigid (the vertex still gets a payload so it stays still).
struct WindBinding {
    std::vector<uint16_t> node;
    std::vector<float> flutter;
};

struct WindBindReport {
    size_t vertices = 0, nodes = 0, materials = 0;
    size_t vertexColorMaterials = 0;   // materials that had used vertex colours
    uint64_t rigKey = 0;
};

// `materials`: indices to rig; empty = every material used by bound vertices.
WindBindReport bindWindRig(Model& model, const WindRig& rig, const WindMaskAtlas& atlas,
                           const WindBinding& binding, std::vector<int> materials = {},
                           const WindMaskLibrary* libraryForLegacyWeights = nullptr);

// ------------------------------------------------------- authoring rules

struct WindRule {
    std::string node;                 // exact or prefix* (case-insensitive) node name
    std::string mask;
    std::optional<float> stiffness, flex, flutter;
};

struct WindModelSpec {
    WindProfile profile;
    std::vector<WindRule> rules;
    std::vector<std::string> flutterMaterials;   // e.g. leaves: flutter 1
    std::vector<std::string> materials;          // rig only these (empty = all used)
    std::vector<WindNodeDesc> skeleton;          // explicit: vertices bound to nearest segment
    std::vector<std::string> skeletonNames;
    uint64_t seed = 1;
};

// Nearest-segment binding (squared distance to pivot..tip). Ties prefer the
// deeper node, so leaves on a twig bind to the twig, not the trunk.
WindBinding bindNearest(const Model& model, const WindRig& rig, const std::vector<uint8_t>* include = nullptr);

// Builds the rig from the model's node tree: every node with a mesh is one
// part; its parent part is the nearest ancestor with a mesh. Pivot = node
// origin, tip = the mesh vertex farthest from it. Node transforms are baked
// into model space (all nodes become identity), so one rig space serves all
// parts. Refuses skinned / animated models (their nodes must stay live).
WindRig rigFromModelNodes(Model& model, const WindModelSpec& spec, const WindMaskLibrary& lib, WindBinding& binding);

// --------------------------------------------------------- inspection

struct ModelWindRigView {
    std::shared_ptr<const std::vector<uint8_t>> rig, atlas;
    int rigWidth = 0, atlasWidth = 0;
    WindRig decoded;
};

// The rig bound to a model (first windRigGraph material), from the shared
// CPU bytes the images keep after upload. nullopt if the model is not rigged.
std::optional<ModelWindRigView> findWindRig(const Model& model);

struct WindDebugLine { V3 a, b; uint32_t rgba = 0xffffffffu; };

// Skeleton debug view: every part as a polyline pivot -> tip, displaced by the
// same reference math as the GPU, coloured by depth, brightness = mask value.
// `world` maps object space to the scene; `segments` per part (2..16).
void windRigDebugLines(const ModelWindRigView& view, const render::mat4& world,
                       const WindDrawParams& params, std::vector<WindDebugLine>& out,
                       int segments = 6, size_t maxParts = 4096);

// ------------------------------------------------------------- sidecars

// Process-wide reuse: one parsed library/atlas per masks.json content.
struct WindProjectData {
    WindMaskLibrary masks;
    std::shared_ptr<WindMaskAtlas> atlas;
    std::map<std::string, WindProfile> profiles;
};

std::shared_ptr<const WindProjectData> windProjectData(const FileReader& read,
                                                       std::vector<std::string>* warnings = nullptr);

WindModelSpec parseWindSpec(const std::string& json, const WindProjectData& project);

// Applies a parsed spec. Returns the bind report.
WindBindReport applyWindSpec(Model& model, const WindModelSpec& spec, const WindProjectData& project);

// "<model path>.wind.json" next to a model. Missing file = no change.
bool applyWindSidecar(Model& model, const std::string& path, const FileReader& read,
                      std::vector<std::string>* warnings);

} // namespace nemi::render::wind
