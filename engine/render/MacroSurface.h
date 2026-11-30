#pragma once
// CPU reference surface candidates. Renderer3D still owns uploads and draws.
#include "Macro.h"
#include "MacroNormal.h"

namespace aiverse::render::macro {

// Post-transform periodic material coordinates. The host supplies the chart's
// UV origin modulo one in double precision and its two metric derivatives.
// Each adjacent patch must use the same canonical source mapping.
struct SurfaceUv {
    double originU = 0, originV = 0; // [0,1)
    double uPerU = 1, vPerU = 0;     // UV per metre along patch axisU
    double uPerV = 0, vPerV = 1;     // UV per metre along patch axisV
};

// Metric spacing of a relief cell; normal/height maps are surface grids, NOT
// randomized grains. The caller must use this pitch in its canonical chart.
float reliefCellMetres(const MaterialProfile& profile,const NormalHeightTile& tile);
bool configureReliefPatch(const MaterialProfile& profile,const NormalHeightTile& tile,
                          Patch& patch);
bool validateSurfaceUv(const MaterialProfile& profile,const SurfaceUv& mapping);

struct ReliefVertex {
    // (u, signed height, v) metres in the patch frame.
    float3 localPosition{};
    float3 localGeometryNormal{0,1,0};
    float3 textureNormal{0,0,1}; // original tangent-space sample; not a residual normal
    float2 uv{}; // post-transform unwrapped UV, rebased by whole repeat(s)
};

struct ReliefMesh {
    std::vector<ReliefVertex> vertices;
    std::vector<uint32_t> indices;
};

struct SurfaceBudget {
    uint32_t maxVertices = 65536;
    uint32_t maxIndices = 393216;
    uint32_t maxGrainCandidates = 65536;
};

// Generate actual indexed micro-mesh data for a selected Macro3 relief region.
// Same-resolution neighbouring regions share matching boundary positions/UV
// samples. Winding is outward after mapping into (axisU,cross(U,V),axisV).
// No transition stitching, base-depth replacement, or draw submission yet.
// On failure, including budget exhaustion, preserve out and use base fallback.
bool buildReliefMesh(const Patch& patch,const MaterialProfile& profile,
                     const NormalHeightTile& tile,const SurfaceUv& mapping,
                     const Region& region,const SurfaceBudget& budget,
                     ReliefMesh& out,std::string* error=nullptr);

// Material-independent granular sampling API; UV is supplied by the
// canonical chart owner. Grain local Y follows the reconstructed relief.
bool configureGranularPatch(const MaterialProfile& profile,Patch& patch);
enum class GrainSampleStatus : uint8_t { Invalid, Absent, Present };
struct MaterialGrainSample {
    Grain grain;
    float3 tangentNormal{0,0,1};
};
GrainSampleStatus sampleMaterialGrain(const MaterialProfile& profile,
        const Patch& patch,uint32_t u,uint32_t v,const NormalHeightTile& tile,
        float2 uv,MaterialGrainSample& out);

struct SurfaceGrain {
    Grain grain;
    float3 textureNormal{0,0,1};
    float2 uv{}; // wrapped periodic material UV at grain centre
};

// Explicit candidate cells only; absent grains leave substrate coverage intact.
// Stable density, orientation/height from the normal/height tile, bounded work.
bool buildGranularRegion(const Patch& patch,const MaterialProfile& profile,
                         const NormalHeightTile& tile,const SurfaceUv& mapping,
                         const Region& region,const SurfaceBudget& budget,
                         std::vector<SurfaceGrain>& out,std::string* error=nullptr);

float3 surfaceToWorld(const Patch& patch,float3 local);

} // namespace aiverse::render::macro
