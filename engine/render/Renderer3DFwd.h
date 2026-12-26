// Forward declarations shared by Renderer3D and its module headers.
#pragma once
#include <cstdint>

namespace aiverse::render {
namespace macro { struct TileReplayContext; struct TileModelUniforms; struct SurfaceRayShaderSource; class SurfaceRaySourceCache; }
namespace rt { struct RtDrawObject; class RtSceneTables; }
class Renderer3D;
class SunShadowReceiverFeedback;
struct SunVsmSecondaryDemand;
struct SunVsmWorldBounds;
class VirtualShadowLightRegistry;
class LocalShadowReceiverFeedback;
class LocalVsmCasterPages;
class LumaWeaveRegistry;
struct LumaGpuInputPacket;
struct LumaVsmGpuPacket;
class SunVsmCasterPages;
class SunVsmPagePublication;
class SunVsmCasterRoster;
struct SunVsmCasterDraw;
namespace hybrid { struct HybridAoGeometrySnapshot; struct HybridAoGpuGeometrySnapshot;
    struct HybridAoAutomaticCaptureSettings; struct HybridAoAutomaticCaptureStats; class HybridAoRendererCapture; }
namespace strata {
    struct ModelAsset;
    class GpuMetadataScene;
    class GpuClusterCulling;
    class StrataMetalIcbProbe;
    struct StrataMetalRendererRequest;
    struct GpuSceneInstance;
    struct GpuSelectionSubmission;
    struct GpuPassConfig;
    class PortableSource;
    class ResidentViewPacket;
}

class GiMainGpuBridge;
class RtScene;                          // hardware ray tracing scene (RtScene.h)
class RtDeform;                         // RT pose buffers of deforming geometry (RtDeform.h)
enum class RtDebugView : uint8_t;       // RtScene.h
struct RtSourceItem;                    // RtScene.h
class GiMainCpuBridge; // optional per-scene CPU-bounced-light producer

class BakedLighting;   // baked lightmaps + light probes of a map (BakedLighting.h, agent-lightbake)

} // namespace aiverse::render
