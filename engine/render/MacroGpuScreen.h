#pragma once
// Meshless screen-point compute. The renderer owns the already visible
// LOD0/STRATA surface and all borrowed storage, shading and depth composition.
#include "MacroTileComposition.h"
#include "MacroTileFeather.h"
#include "RenderDeviceLifetime.h"
#include "engine/compute/shaders/Kernel.h"
#include <cstddef>
#include <cstdint>

namespace nemi::render::macro {

// A bounded batch of screen sample sites, not a resident world point cloud.
// Hosts can recycle storage after its real GPU completion/ordered consumption.
constexpr uint32_t maxGpuScreenBatchSamples=65536;

// Six vec4s shared by CPU, Metal and Vulkan. One record at the exact
// sample site (firstSample + localIndex); zero detail denotes no eligible
// frontmost surface, including occluders without MACRO.
struct alignas(16) GpuScreenSurface {
    float positionDepth[4]{}; // render-origin-relative xyz, source depth01
    float normalHeight[4]{};  // unit geometric normal xyz, signed height metres
    float tangentSign[4]{};   // unit tangent xyz, handedness +/-1
    float mappedNormalDetail[4]{}; // decoded unit tangent normal xyz, cap 1..3 or 0
    float dxU[4]{},dyV[4]{};  // position derivatives / pixel, transformed UV
};
static_assert(sizeof(GpuScreenSurface)==96&&alignof(GpuScreenSurface)==16);

// Four vec4s plus UV/base depth. A zero tier is an invalid/non-MACRO
// candidate and must leave the existing base shading/depth untouched.
// This is transient shader data, not a vertex buffer or mesh.
struct alignas(16) GpuScreenPoint {
    float positionDepth[4]{}; // displaced centre xyz, projected depth01
    float normalDetail[4]{};  // world shading normal xyz, effective tier
    float halfAxisX[4]{},halfAxisY[4]{};
    float uvBaseDepth[4]{};   // transformed UV, original depth01, reserved
};
static_assert(sizeof(GpuScreenPoint)==80&&alignof(GpuScreenPoint)==16);

struct alignas(16) GpuScreenParams {
    float worldToClip[16]{};
    uint32_t width=0,height=0,columns=0,stridePixels=1;
    uint32_t samplesPerAxis=1,detail=0,firstSample=0,count=0;
    uint32_t zeroToOne=1,rows=0,reserved0=0,reserved1=0;
};
static_assert(sizeof(GpuScreenParams)==112&&alignof(GpuScreenParams)==16);

// CPU packing/reference functions. Invalid inputs preserve out. An ineligible
// site should instead be explicitly initialized with GpuScreenSurface{}.
bool packGpuScreenSurface(const VisibleSurfaceSample& surface,float3 tangentNormal,
                          float heightMetres,DetailLevel materialCap,GpuScreenSurface& out);
bool makeGpuScreenParams(const ScreenGrid& grid,const mat4& worldToClip,
                         uint64_t firstSample,uint32_t count,GpuScreenParams& out);
// A well-formed dispatch with an invalid/hidden surface produces a zero point.
// False means malformed dispatch metadata/index, not an ordinary invalid site.
bool evaluateGpuScreenPoint(const GpuScreenParams& params,uint32_t localIndex,
                            const GpuScreenSurface& surface,GpuScreenPoint& out);

struct GpuScreenBudget {
    uint64_t remainingSamples=64ull*1024*1024;
    uint32_t remainingDispatches=2048;
};
struct GpuScreenSubmission {
    uint64_t fence=0,firstSample=0;
    uint32_t count=0;
    gfx::BufferHandle points{};
    bool valid()const{return fence&&count&&points.valid();}
};

struct alignas(16) GpuScreenResolveParams {
    uint32_t pixelCount=0,samplesPerPixel=0,firstPixel=0,viewportWidth=0;
    uint32_t rowPixels=0,viewportHeight=0,reserved0=0,reserved1=0; // 0 rowPixels: legacy contiguous range
};
static_assert(sizeof(GpuScreenResolveParams)==32&&alignof(GpuScreenResolveParams)==16);
bool makeGpuScreenResolveParams(const ScreenGrid& grid,uint64_t firstPixel,
                               uint32_t pixelCount,GpuScreenResolveParams& out);
bool makeGpuScreenTileResolveParams(const ScreenGrid& grid,const ScreenTile& tile,
                                   GpuScreenResolveParams& out);
struct GpuScreenResolveSubmission {
    uint64_t fence=0,firstPixel=0;
    uint32_t pixelCount=0,samplesPerPixel=0;
    gfx::BufferHandle pixels{};
    uint32_t rowPixels=0,viewportWidth=0; // tile row width, or 0 for contiguous range
    TileCaptureKey captureKey{}; // published only by checked captured resolve
    gfx::BufferHandle captureSamples{}; // exact source records, retained by host
    bool valid()const{return fence&&pixelCount&&validPixelResolveCount(samplesPerPixel)&&pixels.valid();}
};

struct alignas(16) GpuTileCaptureParams {
    uint32_t viewport[4]{}; // viewport width/height, tile x/y
    uint32_t tile[4]{}; // clipped width/height, rate, physical row zero is top
};
static_assert(sizeof(GpuTileCaptureParams)==32&&alignof(GpuTileCaptureParams)==16);

struct GpuTileRasterCapture {
    TileCaptureKey key{};
    gfx::TextureHandle color{},metadata{};
    // Producer must publish actual single-sample mip0 2D tile attachments.
    // Orientation is explicit for both captures (readback is not involved).
    bool rowZeroTop=true;
};
// Actual native opaque target and matching centre metadata. Both are
// mip0 single-sample 2D textures. Full-view metadata shares scene orientation;
// optional cropped native metadata uses its own explicit row orientation.
// Colour is existing scene-linear RGBA16F with storage usage, never a new
// empty allocation. Native metadata must be depth tested against ALL opaque
// occluders and use the exact same owner namespace as tile attachments.
struct GpuNativeTileTarget {
    TileCaptureKey key{};
    gfx::TextureHandle sceneColor{},nativeMetadata{};
    bool rowZeroTop=true;
    bool nativeMetadataTileLocal=false;
    bool nativeMetadataRowZeroTop=true; // used only for cropped metadata
    gfx::TextureHandle sceneDepth{}; // actual full-view native depth; mandatory, read-only
    uint32_t featherPixels=0; // 0 preserves exact legacy composition
    gfx::BufferHandle featheredPixels{}; // distinct local output, required when featherPixels>0
};
struct GpuTileCaptureSubmission {
    TileCaptureKey key{};
    uint32_t count=0;
    gfx::BufferHandle samples{};
    bool valid()const{return key.valid()&&count&&samples.valid();}
};

// Explicit owner of optional point, coverage and capture compute pipelines. No allocation
// of a full point cloud and no synchronous readback. Host stages exact frontmost sample
// records, owns Storage buffers, orders consumers and retains them to fence.
// Use one shared budget per view; failures never authorize suppressing base.
class GpuScreenEvaluator {
public:
    GpuScreenEvaluator()=default;
    GpuScreenEvaluator(const GpuScreenEvaluator&)=delete;
    GpuScreenEvaluator& operator=(const GpuScreenEvaluator&)=delete;
    ~GpuScreenEvaluator();
    bool init(gfx::Device& dev,RenderDeviceLifetime::Lease lease);
    bool initResolve(gfx::Device& dev,RenderDeviceLifetime::Lease lease);
    bool initTileCapture(gfx::Device& dev,RenderDeviceLifetime::Lease lease);
    bool initTileComposition(gfx::Device& dev,RenderDeviceLifetime::Lease lease);
    bool initTileFeather(gfx::Device& dev,RenderDeviceLifetime::Lease lease);
    // Within a GPU frame and outside render/compute passes. A successful
    // return means encoded, not completed or visible. Output only on success.
    bool dispatch(gfx::Device& dev,const ScreenGrid& grid,const mat4& worldToClip,
                  uint64_t firstSample,uint32_t count,gfx::BufferHandle surfaces,
                  gfx::BufferHandle points,GpuScreenBudget& budget,GpuScreenSubmission& out);
    // Input is pixel-major exact groups (screenPixelSampleId maps to the
    // existing global grid); every record is stamped with that exact site
    // and source eligibility. Every group contains 1/4/16 fully published
    // base samples. Never resolve a partial pixel or invent coverage from
    // a coarse stride. Output is a colour/coverage/depth-range record;
    // mixed depth requires the original samples and selectedMask.
    bool dispatchResolve(gfx::Device& dev,const ScreenGrid& grid,uint64_t firstPixel,
                         uint32_t pixelCount,gfx::BufferHandle samples,
                         gfx::BufferHandle pixels,GpuScreenBudget& budget,
                         GpuScreenResolveSubmission& out);
    // Tile-major rectangular group: one dispatch per complete clipped tile.
    // Stamps remain global; never substitute tile-local IDs. Different rates
    // must use their own matching logical full-viewport ScreenGrid.
    bool dispatchResolveTile(gfx::Device& dev,const ScreenGrid& grid,const ScreenTile& tile,
                             gfx::BufferHandle samples,gfx::BufferHandle pixels,
                             GpuScreenBudget& budget,GpuScreenResolveSubmission& out);
    // Gather borrowed, already rasterized same-ray tile attachments. The
    // host must supply matching current frame/view provenance and retain all
    // inputs/output until their real fence. No GPU wait or implicit allocation.
    // Candidate is a fully published capture with missing lanes cleared.
    bool dispatchTileCapture(gfx::Device& dev,const ScreenGrid& grid,const ScreenTile& tile,
            const TileCaptureKey& current,const GpuTileRasterCapture& base,
            const GpuTileRasterCapture& candidate,gfx::BufferHandle samples,
            GpuScreenBudget& budget,GpuTileCaptureSubmission& out);
    // Checked handoff: only consume a capture encoded for this exact
    // current tile/view and actual submission fence.
    bool dispatchCapturedTileResolve(gfx::Device& dev,const ScreenGrid& grid,const ScreenTile& tile,
            const TileCaptureKey& current,const GpuTileCaptureSubmission& captured,
            gfx::BufferHandle pixels,GpuScreenBudget& budget,GpuScreenResolveSubmission& out);
    // Optional in-place opaque HDR colour composition, outside all passes.
    // Requires exact current captured resolve and native centre provenance
    // agreeing with the actual full-view native scene depth (same physical
    // orientation as scene colour). Ineligible pixels receive no store.
    // No depth write, no aliasing sampled
    // scene colour, no readback. Host retains all resources and must compose
    // before transparent/overlay passes and post processing.
    // Charges one budget sample per native pixel plus one dispatch attempt.
    // Optional feathering reads current HDR in a separate compute encoder,
    // writes distinct local records, then runs the same guarded composition.
    // It charges one additional sample per pixel and one dispatch attempt.
    // Raw resolve records remain unchanged; no temporal image history.
    bool dispatchTileComposition(gfx::Device& dev,const ScreenGrid& grid,const ScreenTile& tile,
            const GpuNativeTileTarget& target,const GpuScreenResolveSubmission& resolved,
            GpuScreenBudget& budget);
    // At a safe frame boundary after callers drop queued references. Does not
    // destroy borrowed buffers. False requires retaining owner and retrying.
    bool shutdown(gfx::Device& dev);
private:
    bool make(gfx::Device& dev,RenderDeviceLifetime::Lease& lease,gfx::ComputeHandle& pipeline,
              compute::Kernel (*kernel)(),const char* label);
    bool dispatchResolveParams(gfx::Device& dev,const GpuScreenResolveParams& params,
                               gfx::BufferHandle samples,gfx::BufferHandle pixels,
                               GpuScreenBudget& budget,GpuScreenResolveSubmission& out);
    gfx::ComputeHandle pipeline_{},resolvePipeline_{},capturePipeline_{},compositePipeline_{},featherPipeline_{};
    RenderDeviceLifetime::Lease lease_;
};

} // namespace nemi::render::macro
