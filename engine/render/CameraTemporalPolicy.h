// Nemi LENS temporal history invalidation policy. GPU-independent.
// Per-camera view variant must have isolated state for TAA, SSR, exposure.
#pragma once
#include "EcsCameraRender.h"
#include <cstdint>
namespace nemi::render {
struct CameraTemporalSignature {
    Camera camera{};
    int width=0,height=0;
    uint64_t target=0;
    bool hdr=false, valid=false;
};
// engine/fledge/camera_views.fdg
bool invalidateCameraHistory(const CameraTemporalSignature& previous,const CameraTemporalSignature& current);
inline CameraTemporalSignature cameraSignature(const EcsCameraView& view,int w,int h) {
    CameraTemporalSignature sig;
    sig.camera=view.camera;sig.width=w;sig.height=h;
    sig.target=view.output.kind==CameraOutputKind::Texture?view.output.targetAssetKey:0;
    sig.hdr=view.output.hdr;sig.valid=(w>0&&h>0);
    return sig;
}
} // namespace nemi::render
