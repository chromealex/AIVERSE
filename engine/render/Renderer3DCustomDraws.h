// Per-scene draws of custom renderers (terrain, sprites, foliage): ordinary, checked and replayable callbacks with the
// evidence of what they encoded.
#pragma once
#include "CheckedSurfaceReceiverFrame.h"
#include "MacroSelectedCommands.h"
#include "Renderer3DFwd.h"
#include "Renderer3DMotion.h"
#include "StaticSurfaceHistory.h"
#include "../gfx/Gfx.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace aiverse::render {
class PostProcess;
class Renderer3D;

class CustomDrawQueue {
public:
    using DisplayDraw = ObjectMotionPass::MotionReactiveDraw;   // Renderer3D::addDisplayDraw
    // Extra renderers (sprites, tiles) that draw with their own pipelines inside the main pass: run
    // after opaque and translucent meshes, before overlays (fog of war stays on top).
    // Cleared by beginScene.
    using CustomDraw = std::function<void(gfx::Device&)>;
    // Audited custom producer, not a global customSourcesCertified bypass.
    // Always queue the ordinary draw. During automatic AO the indexed
    // sources must describe its complete opaque domain. Replay writes
    // identical HDR colour, oct normal and indirect diffuse in the existing
    // three-attachment depth-equal, read-only-depth pass.
    using CustomAoReplay=std::function<bool(gfx::Device&)>;
    using CustomOpaqueRecord=std::function<bool(macro::SelectedOpaqueCommand)>;
    using ReplayableCustomOpaqueDraw=std::function<bool(gfx::Device&,const CustomOpaqueRecord&)>;
    using ReplayableCustomOpaqueBind=std::function<bool(
        gfx::Device&,const macro::TileReplayContext&,const macro::SelectedOpaqueCommand&)>;
    // Separate checked auxiliary passes; legacy sun casters and ordinary
    // custom opaque draws never become spot/mirror draws implicitly.
    using CheckedCustomDepthDraw=std::function<bool(gfx::Device&)>;
    using CheckedCustomColourDraw=std::function<bool(gfx::Device&,gfx::PixelFormat)>;
    struct CustomAuxiliaryStats {
        uint32_t spotAttempted=0,spotFailed=0,mirrorAttempted=0,mirrorFailed=0;
        uint32_t opaqueAttempted=0,opaqueFailed=0;
        uint32_t receiverAttempted=0,receiverFailed=0;
    };
    struct CustomOpaqueItem {
        CustomDraw ordinary;
        ReplayableCustomOpaqueDraw selected;
        ReplayableCustomOpaqueBind bind;
        bool sunVsmTerrain=false;
    };
    void drawOpaqueAo(Renderer3D& r, CustomDraw draw,std::span<const RtSourceItem> sources,
                            CustomAoReplay replay);
    void drawAoBackground(Renderer3D& r, CustomDraw draw);
    bool drawCheckedSurfaceReceivers(Renderer3D& r, const PostProcess* post,CheckedSurfaceReceiverPlan plan,
            std::function<bool(gfx::Device&)> colour,
            std::function<bool(gfx::Device&)> material,
            std::function<bool(gfx::Device&)> surface);
    bool drawOpaqueChecked(Renderer3D& r, std::function<bool(gfx::Device&)> fn);
    bool drawStaticSurfaceOpaque(Renderer3D& r, const PostProcess* post,StaticSurfaceHistoryKey key,
            std::function<bool(gfx::Device&)> fn);
    bool drawOpaqueReplayable(Renderer3D& r, ReplayableCustomOpaqueDraw draw,ReplayableCustomOpaqueBind bind);
    const CheckedSurfaceReceiverFrame& checkedReceiverFrame() const { return checkedReceiverFrame_; }
    const PostProcess* checkedReceiverPost() const { return checkedReceiverPost_; }
    size_t customAoCertifiedOpaque() const { return customAoCertifiedOpaque_; }
    bool customAoReplayFailed() const { return customAoReplayFailed_; }
    const std::vector<CustomAoReplay>& customAoReplays() const { return customAoReplays_; }
    const std::vector<CustomOpaqueItem>& customOpaque() const { return customOpaque_; }
    const std::vector<CheckedCustomColourDraw>& customPlanarMirror() const { return customPlanarMirror_; }
    const std::vector<CustomDraw>& customShadow() const { return customShadow_; }
    const std::vector<CustomDraw>& custom() const { return custom_; }
    size_t sunVsmGameplayOverlayCount() const { return sunVsmGameplayOverlayCount_; }
    size_t sunVsmGroundOverlayCount() const { return sunVsmGroundOverlayCount_; }
    size_t sunVsmRoadOverlayCount() const { return sunVsmRoadOverlayCount_; }
    void setCustomAoReplayFailed(bool value) { customAoReplayFailed_ = value; }
    void countMirrorAttempt() { ++customAuxiliaryStats_.mirrorAttempted; }
    void countMirrorFailure() { ++customAuxiliaryStats_.mirrorFailed; }
    void invalidateCheckedReceivers() { checkedReceiverFrame_.invalidate(); }
    void clearScene() noexcept;   // drop every callback and its evidence

private:
    friend class Renderer3D;   // the frame schedule and the public API
    std::vector<CustomDraw> customMaterialReceiver_,customSurfaceReceiver_;
    std::vector<CustomAoReplay> customAoReplays_;
    size_t customAoCertifiedOpaque_{};
    bool customAoReplayFailed_{};
    std::vector<CustomDraw> custom_, customShadow_;
    size_t sunVsmRoadOverlayCount_=0,sunVsmGroundOverlayCount_=0,sunVsmGameplayOverlayCount_=0;
    std::vector<CheckedCustomDepthDraw> customSpotShadow_;
    std::vector<CheckedCustomColourDraw> customPlanarMirror_;
    CustomAuxiliaryStats customAuxiliaryStats_{};
    std::vector<CustomOpaqueItem> customOpaque_;
    StaticSurfaceHistoryFrame staticSurfaceFrame_;
    const PostProcess* staticSurfacePost_=nullptr; // borrowed only for this scene
    CheckedSurfaceReceiverFrame checkedReceiverFrame_;
    const PostProcess* checkedReceiverPost_=nullptr; // borrowed only for this scene
    std::vector<DisplayDraw> displayDraws_;
};

} // namespace aiverse::render
