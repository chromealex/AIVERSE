#pragma once
#include "HumanAppearance.h"
#include <memory>
namespace nemi::vivid {
// An optional rigid groom inherits the portrait bind frame and age.
bool isPortraitGroom(const render::Model&,size_t node);
// Topology-preserving identity edits in the selected head's world bind frame.
// Landmarks use normalized head bounds; photo XY landmarks preserve depth.
struct HumanFaceShape {
 std::vector<std::string> meshes;
 std::map<std::string,float> values;
 struct Landmark {render::float3 from,to;float radius=.25f,weight=1;};
 std::vector<Landmark> landmarks;
 // Named glTF identity targets, blended from the unchanged bind mesh.
 // The residual weight belongs to the source. Expression channels are separate.
 std::map<std::string,float> identities;
 // Transient glTF age channels. Rebuild from the look, never serialize.
 std::map<std::string,float> ageTargets;
 // An actor and a standalone portrait share the same face shape schema.
 bool isPortraitLibrary() const {return meshes.size()==1 && meshes.front()=="VividHead";}
 static HumanFaceShape fromJson(const Json&);
 Json toJson() const;
 static Json schema();
};
// Portable appearance v1, or a v2 preset binding sculpt data to one project asset.
// The bridge returns the v1 look separately so it remains usable by older panels.
struct HumanLookPreset {
    Json look;
    std::string modelGuid;
    Json face;
    static constexpr size_t maxBytes=512u*1024u;
    static HumanLookPreset read(const Json& doc);
    Json document() const;
    Json result(const std::string& name) const;
};
// An appearance-only edit can infer a unique catalog head. Never infer a
// generic body or replace an explicit sculpt selection.
const HumanFaceShape* portraitSelection(const render::Model&,const HumanFaceShape* authored);
// Resolve from the original profile on each edit. Never save derived offsets.
HumanFaceShape resolveHumanAge(HumanFaceShape shape,const HumanAppearance* look,const render::Model* source=nullptr);
// A static preview of a single unskinned portrait. Capture from the bind
// model with resolved age targets before applying gaze. Up to 32 regions
// share one mask. Only landmark destinations and strengths can vary
// until the next capture. Does not edit export morphs.
class HumanFaceBrushPreview {
    struct Snapshot;
    std::shared_ptr<const Snapshot> snapshot_;
public:
    void capture(const render::Model&,const HumanFaceShape& regions);
    // Returns conservative world bind bounds for the sampled stream.
    std::pair<render::float3,render::float3> sample(
                const std::vector<HumanFaceShape::Landmark>&,
                std::vector<render::ModelVertex>& output) const;
};
void applyHumanFaceShape(render::Model&,const HumanFaceShape&);
// A scan supplies sparse surface correspondences in aligned world coordinates.
// This is bounded template fitting, not topology/rig generation from a scan.
HumanFaceShape faceShapeFromScan(const render::Model& head,const render::Model& scan,
 const HumanFaceShape& selection,float maximumDistance,float strength);
// Viewport sculpt: intersect a model-space ray with the selected face meshes
// in bind pose (same space as the landmarks) and return the hit and surface
// normal in normalized head coordinates (0..1 box of the selected meshes).
struct HumanFaceHit {render::float3 point,normal;float distance=0;};
// CPU triangles of the selected face meshes in bind pose plus their bounds:
// built while the Model still has CPU geometry (before GPU publication).
struct HumanFacePickSurface {std::vector<render::float3> triangles;render::float3 lo{},hi{};bool empty() const noexcept{return triangles.empty();}};
HumanFacePickSurface humanFacePickSurface(const render::Model& model,const HumanFaceShape& selection);
// Skin texture UV at a point of the normalized head box (x,y in 0..1, front
// face preferred): finds the nearest front vertex of the selected meshes whose
// material is one of skinMaterials (empty = any). Used to place makeup layers.
bool humanFaceUvAt(const render::Model& model,const HumanFaceShape& selection,
                   const std::vector<std::string>& skinMaterials,float x,float y,float& u,float& v);
bool raycastHumanFace(const HumanFacePickSurface& surface,render::float3 origin,render::float3 direction,HumanFaceHit& hit);
bool raycastHumanFace(const render::Model& model,const HumanFaceShape& selection,
 render::float3 origin,render::float3 direction,HumanFaceHit& hit);
// One brush stroke: a landmark pushing (strength>0) or pulling (<0) the
// surface along its normal. radius is in normalized head units (0.01..1).
HumanFaceShape::Landmark humanSculptLandmark(const HumanFaceHit& hit,float radius,float strength);
}
