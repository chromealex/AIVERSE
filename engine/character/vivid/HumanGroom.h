// VIVID scalable groom cards, deterministic guide topology and local
// presentation-only secondary motion. Supports mobile card LOD fallback.
#pragma once
#include <cmath>
#include "HumanDNA.h"
#include "HumanMaterials.h"
#include "engine/render/Model.h"
#include <cstdint>
#include <memory>
#include <cstddef>
#include <span>
#include <vector>

namespace nemi::vivid {
// One strand on its own, for tools that keep a few.
struct GroomGuide {
    render::float3 root{}, normal{};
    // Optional triangle/barycentric attachment to a deforming scalp proxy.
    std::uint32_t scalpTriangle=UINT32_MAX;
    render::float3 scalpBary{1,0,0};
    std::vector<render::float3> rest, position, previous;
};
// The same as a look into the lists of a groom; good until the groom changes.
struct GroomGuideView {
    render::float3 root{}, normal{};
    std::uint32_t scalpTriangle=UINT32_MAX;
    render::float3 scalpBary{1,0,0};
    std::span<const render::float3> rest, position, previous;
};
enum class GroomQuality : std::uint8_t { Low, Medium, High };
struct GroomSelfCollisionConfig {
    bool enabled=false;
    float separation=0.014f;
    float response=0.6f;
    std::size_t maxPairChecks=250000;
    bool segmentEnabled=false;  // optional capsule narrowphase
    float friction=0.2f;        // 0..1 tangential velocity attenuation
    float bendPreservation=0.25f; // 0..1 rest-shape bend projection
};
struct GroomSelfCollisionStats {
    std::size_t pairChecks=0;
    std::size_t contacts=0;
    bool budgetHit=false;
};
// Points of all strands one after another, which Fledge moves (engine/fledge/hair.fdg). Kept to use its memory again.
struct GroomPoints {
    std::vector<std::int32_t> firsts;              // where each strand begins, and the end
    std::vector<render::float3> rest, position, previous;
    void reset() noexcept {firsts.clear();rest.clear();position.clear();previous.clear();}
};
struct GroomStats {
    std::size_t guides=0,segments=0,triangles=0;
    float updatedMs=0.0f;
};
// Optional presentation shaping of the procedural groom. The default keeps the
// historical guides (lengths/curl in raw head units, 3.5 mm-unit cards, no
// draping). A host that knows the head's real size passes unitsPerMeter (head
// units per metre: 1.8 * headScale / real head height) so DNA metres become
// metres; `drape` lays the rest curves over the scalp ellipsoid and sweeps the
// front roots back, so static cards read as a hairstyle without a simulation.
struct GroomShape {
    float unitsPerMeter=1.0f;        // 0.1..100
    float cardHalfWidthMeters=0.0035f; // 0.0005..0.05
    bool drape=false;
    bool valid() const noexcept {
        return std::isfinite(unitsPerMeter)&&unitsPerMeter>=0.1f&&unitsPerMeter<=100&&
               std::isfinite(cardHalfWidthMeters)&&cardHalfWidthMeters>=0.0005f&&cardHalfWidthMeters<=0.05f;
    }
};
struct GroomCapsule {
    render::float3 a{},b{};
    float radius=0;
};
class HumanGroomRuntime {
public:
    // Distributes root guides across an ellipsoidal scalp cap using a
    // stable low-discrepancy pattern. Does NOT grow scalp geometry into eyes.
    void generate(const HumanDNA& dna, GroomQuality quality=GroomQuality::High);
    void generate(const HumanDNA& dna, GroomQuality quality, const GroomShape& shape);
    // Fixed-bounded verlet + constraint projection and coarse scalp
    // collision. Steps at most 1/20 second and never mutates simulation ECS.
    bool step(float dt,render::float3 wind={});
    // Contiguous root-to-tip curves in model metres. Use a dedicated runtime
    // for this mode and resubmit animated rest points and contacts each tick.
    bool stepAttached(float dt,std::span<const render::float3> rest,
                      std::size_t points,std::span<const GroomCapsule> contacts);
    bool setSelfCollision(GroomSelfCollisionConfig config) noexcept;
    GroomSelfCollisionConfig selfCollision() const noexcept {return selfCollision_;}
    GroomSelfCollisionStats selfCollisionStats() const noexcept {
        return selfCollisionStats_;
    }
    // Optional bounded closed triangle collider in the groom's local space.
    // Call after generate(); all triangles are validated before publication.
    // For imported meshes, caller owns model-to-groom coordinate conversion.
    bool setCollisionMesh(std::span<const render::float3> vertices,
                          std::span<const std::uint32_t> triangles);
    // One-shot bind-pose transfer of procedural roots onto the authored proxy.
    // Keeps each guide's rest/previous offsets coherent after relocation.
    bool attachRootsToCollisionMesh();
    // Refit animated proxy vertex positions while preserving stable BVH
    // topology and last-good state on rejection.
    bool refitCollisionMesh(std::span<const render::float3> vertices);
    void clearCollisionMesh() noexcept;
    bool hasCollisionMesh() const noexcept {return !collisionNodes_.empty();}
    std::unique_ptr<render::Model> makeCardModel(const HumanDNA& dna) const;
    std::unique_ptr<render::Model> makeCardModel(
        const HumanDNA& dna,HumanMaterialQuality quality) const;
    bool updateCardVertices(std::span<render::ModelVertex> output) const;
    std::size_t vertexCount() const noexcept {return roots_.size()*(segments_+1)*2;}
    std::size_t triangleCount() const noexcept {return roots_.size()*segments_*2;}
    class Guides {
        const HumanGroomRuntime* groom_;
    public:
        explicit Guides(const HumanGroomRuntime& groom) noexcept:groom_(&groom) {}
        std::size_t size() const noexcept {return groom_->roots_.size();}
        GroomGuideView operator[](std::size_t i) const noexcept;
        GroomGuideView front() const noexcept {return (*this)[0];}
        struct Step {
            const Guides* of;
            std::size_t i;
            GroomGuideView operator*() const noexcept {return (*of)[i];}
            Step& operator++() noexcept {++i;return *this;}
            bool operator!=(const Step& b) const noexcept {return i!=b.i;}
        };
        Step begin() const noexcept {return {this,0};}
        Step end() const noexcept {return {this,size()};}
    };
    Guides guides() const noexcept {return Guides(*this);}
    GroomStats stats() const noexcept {return {roots_.size(),segments_,triangleCount(),lastStepMs_};}
private:
    // The layouts of hair.fdg and near_surface.fdg.
    struct Root {
        render::float3 at{},normal{},shares{1,0,0};
        std::int32_t triangle=-1;
    };
    struct CollisionNode {
        render::float3 low{},high{};
        std::int32_t first=0,count=0;
    };
    bool integrate(float dt,render::float3 wind,std::span<const GroomCapsule> contacts);
    bool holdRoots(std::span<const CollisionNode> nodes,std::span<const render::float3> points,bool attach);
    bool attached_=false;
    std::vector<Root> roots_;
    GroomPoints points_;
    std::size_t segments_=0;
    GroomSelfCollisionConfig selfCollision_{};
    GroomSelfCollisionStats selfCollisionStats_{};
    float stiffness_=0.55f,damping_=0.25f,gravity_=0.65f,windStrength_=0.15f;
    // Scalp ellipsoid matches the DNA-generated guide root geometry.
    // Stored per instance, not inferred from a fixed human head preset.
    render::float3 scalpRadii_{0.72f,0.90f,0.75f};
    float cardHalfWidth_=0.0035f;
    // The closed surface below: as it was given, and in the order of the leaves of its tree.
    std::vector<render::float3> collisionPoints_;
    std::vector<std::uint32_t> collisionTriangles_;
    std::vector<std::int32_t> collisionCorners_,collisionIds_;
    std::vector<CollisionNode> collisionNodes_;
    float lastStepMs_=0;
};
} // namespace nemi::vivid
