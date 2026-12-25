// Extra targets of the main opaque pass: surface, specular and indirect diffuse G-buffers, the opaque AO replay and AO
// receiver motion identity.
#pragma once
#include "LumaWeaveAoMotionRaster.h"
#include "MotionFrame.h"
#include "Renderer3DItems.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <map>
#include <vector>
#include <memory>
#include <string>
#include <tuple>

namespace aiverse::render {
class Renderer3D;

class SurfaceOutputPass {
public:
    struct SurfaceGBufferStatus {
        bool requested = false, written = false;
        int width = 0, height = 0;
        std::string reason;   // why a requested G-buffer was not written
        bool aoReplayRequested{},aoReplayEncoded{};
        uint32_t aoReplayDraws{};uint64_t aoReplayTriangles{};
        std::string aoReplayReason;
    };
    // Capture the actual successfully submitted primary direct/instanced
    // batch stream, including CPU cluster subranges. Replay never owns it.
    struct AoReplayBatch {uint32_t offset{},count{},firstIndex{},indexCount{};};
    struct AoMotionDeformedPose {
        hybrid::HybridAoPreviousPose pose{};
        hybrid::HybridAoPreviousMorph morph{};
        gfx::TextureHandle bakedAtlas{},morphAtlas{};
        bool skinned{},baked{},morphed{};
    };
    struct AoMotionRigidPose {
        const Model* model{};
        const Material* material{};
        mat4 world{};
        uint64_t geometryRevision{},materialRevision{};
        uint32_t firstIndex{},indexCount{},surfaceId{};
        std::shared_ptr<const AoMotionDeformedPose> deformation;
    };
    using AoMotionKey=std::tuple<uint64_t,int,uint32_t,uint32_t>;
    struct AoMotionView {
        uint64_t epoch{},revision{},sequence{};
        detail::MotionFrame<AoMotionKey,AoMotionRigidPose> previous;
    };
    bool prepareAoReplay(const hybrid::HybridAoReflectionReplayRequest&);
    void recordAoReplay(Renderer3D& r, const uint32_t*,uint32_t);
    bool executeAoReplay(Renderer3D& r, gfx::TextureHandle depth,int w,int h);
    void resetAoReplay();
    bool prepareAoMotionRows(Renderer3D& r, const hybrid::HybridAoMotionRasterRequest& request);
    bool beginPass(Renderer3D& r, gfx::TextureHandle color, gfx::TextureHandle depth, int w, int h);
    void endPass(Renderer3D& r, gfx::TextureHandle color, gfx::TextureHandle depth, int w, int h);
    bool aoReplayExecuting() const { return aoReplayExecuting_; }
    bool specularGBufferPass() const { return specularGBufferPass_; }
    bool surfaceGBufferPass() const { return surfaceGBufferPass_; }
    bool surfaceGBufferRequested() const { return surfaceGBufferRequested_; }
    bool aoMotionDeformedRasterPass() const { return aoMotionDeformedRasterPass_; }
    bool aoMotionRasterBroken() const { return aoMotionRasterBroken_; }
    bool aoMotionRasterPass() const { return aoMotionRasterPass_; }
    bool indirectDiffuseGBufferBroken() const { return indirectDiffuseGBufferBroken_; }
    bool indirectDiffuseGBufferPass() const { return indirectDiffuseGBufferPass_; }
    bool surfaceGBufferBroken() const { return surfaceGBufferBroken_; }
    void setAoMotionRasterBroken(bool value) { aoMotionRasterBroken_ = value; }
    void setIndirectDiffuseGBufferBroken(bool value) { indirectDiffuseGBufferBroken_ = value; }
    void setSpecularGBufferPass(bool value) { specularGBufferPass_ = value; }
    void setSurfaceGBufferBroken(bool value) { surfaceGBufferBroken_ = value; }
    void setSurfaceGBufferPass(bool value) { surfaceGBufferPass_ = value; }

private:
    friend class Renderer3D;   // the frame schedule and the public API
    // Surface G-buffer (stage 3): texture, request and the MRT model pass in flight.
    bool surfaceGBufferRequested_=false, surfaceGBufferPass_=false, surfaceGBufferBroken_=false;
    bool specularGBufferPass_=false;               // MRT 2/3: RT composite specular weight + env specular
    gfx::TextureHandle specularGBuffer_[2]{};      // W, E (RGBA16F), only while RT reflections are wanted
    bool indirectDiffuseGBufferPass_=false,indirectDiffuseGBufferBroken_=false;
    gfx::TextureHandle indirectDiffuseGBuffer_{},indirectDiffuseOutput_{},aoReplaySurface_{};
    std::vector<AoReplayBatch> aoReplayBatches_;
    std::vector<uint32_t> aoReplayIndices_;
    hybrid::HybridAoReflectionReplayRequest aoReplayLimits_{};
    uint64_t aoReplayTriangles_{};
    bool aoReplayCapture_{},aoReplayComplete_{},aoReplayExecuting_{},aoReplayMotion_{},aoReplayDeformed_{};
    bool aoMotionRasterPass_{},aoMotionRasterBroken_{},aoMotionDeformedRasterPass_{},aoMotionIdentityFloat32_{};
    gfx::TextureHandle aoMotionIdentity_{};
    std::map<std::pair<uint64_t,uint64_t>,AoMotionView> aoMotionViews_;
    std::vector<hybrid::HybridAoRigidMotionRow> aoMotionRows_;
    std::vector<std::shared_ptr<const AoMotionDeformedPose>> aoMotionPreviousPoses_;
    uint32_t aoMotionNextSurfaceId_=1;
    gfx::TextureHandle surfaceGBuffer_{};
    int surfaceGBufferW_=0, surfaceGBufferH_=0;
    SurfaceGBufferStatus surfaceGBufferStatus_;
};

} // namespace aiverse::render
