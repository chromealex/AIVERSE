// Nemi LENS: thin-lens exposure and depth-of-field maths for physical cameras.
// Calculated in engine/fledge/camera_lens.fdg: no GPU, no ECS writes, no game-specific types. World units are
// treated as metres (focusDistance); lens lengths are millimetres.
#pragma once
#include "../sim/CameraRigComponents.h"
#include <algorithm>
#include <cmath>

namespace nemi::render {

struct CameraLensValues {
    double focalMm=50, sensorHeightMm=24, fNumber=2.8;
    double focusMetres=10, shutterSeconds=1.0/60, iso=100;
    double cocMm=0; // 0 = automatic
};
inline CameraLensValues cameraLensValues(const CameraLensComponent& l) {
    return {l.focalLengthMm.toDouble(),l.sensorHeightMm.toDouble(),
            l.fNumber.toDouble(),l.focusDistance.toDouble(),
            l.shutterSeconds.toDouble(),l.iso.toDouble(),
            l.circleOfConfusionMm.toDouble()};
}
bool cameraLensValuesValid(const CameraLensValues& v);
// Photographic exposure value at ISO 100: EV100 = log2(N^2 / t * 100 / S).
double cameraLensEV100(const CameraLensValues& v);
// EV100 of the default CameraLensComponent: the zero-stop reference.
inline double cameraLensReferenceEV100() {
    return cameraLensEV100(cameraLensValues(CameraLensComponent{}));
}
// Exposure multiplier in stops (scene colour *= 2^stops). A wider aperture,
// longer shutter or higher ISO brightens; Nemi scenes are not photometric,
// so the result is relative to the default lens, not absolute luminance.
inline double cameraLensExposureStops(const CameraLensValues& v,double compensation=0) {
    if(!cameraLensValuesValid(v)||!std::isfinite(compensation))return 0;
    return cameraLensReferenceEV100()-cameraLensEV100(v)+compensation;
}
inline double cameraLensCocMm(const CameraLensValues& v) {
    return v.cocMm>0?v.cocMm:v.sensorHeightMm/800.0; // 24 mm -> 0.03 mm
}

struct CameraDepthOfFieldPlan {
    double nearMetres=0, farMetres=0;   // sharp interval limits
    double hyperfocalMetres=0;
    double blurRadiusAtInfinityPx=0;    // background disc radius, image pixels
    bool valid=false;
    bool farInfinite=false;             // focus at/after hyperfocal distance
};
// Thin-lens depth of field for an image `imageHeightPx` tall (the render target).
CameraDepthOfFieldPlan cameraLensDepthOfField(const CameraLensValues& v,int imageHeightPx);

// Parameters for a symmetric "focus plane + sharp interval" defocus pass
// (PRISMA depthOfField metric mode). The sharp interval is [near, far]; an
// infinite far limit is capped by `maxRangeMetres`.
struct CameraDofPassValues {
    float focusDistance=0, focusRange=0, maxBlurPx=0;
    bool valid=false;
};
CameraDofPassValues cameraLensDofPass(const CameraDepthOfFieldPlan& p,
                                      float maxRangeMetres=500.f,
                                      float maxBlurLimitPx=16.f);
} // namespace nemi::render
