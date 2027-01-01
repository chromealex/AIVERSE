// Nemi LENS: explicit dependencies for recursive captures (portal/mirror).
// The order is found in engine/fledge/camera_order.fdg. A cycle or excessive recursive depth cannot reach GPU.
#pragma once
#include "CameraCaptureViews.h"
#include <array>
#include <cstdint>
#include <vector>

namespace nemi::render {
enum class CameraCaptureIssue : uint8_t {
    InvalidTarget, DuplicateTarget, InvalidInput, MissingInput,
    DependencyCycle, RecursionLimit
};
struct CameraCaptureNode {
    CameraCaptureView capture{};
    std::array<uint64_t,8> samples{};
    uint8_t sampleCount=0;
    uint8_t recursionDepth=0;
};
struct CameraCaptureDiagnostic {
    uint64_t targetKey=0;
    CameraCaptureIssue issue=CameraCaptureIssue::InvalidTarget;
};
struct CameraCaptureGraphPlan {
    std::vector<CameraCaptureView> ordered;
    std::vector<CameraCaptureDiagnostic> diagnostics;
};
CameraCaptureGraphPlan makeCameraCaptureGraphPlan(const std::vector<CameraCaptureNode>& input, unsigned maxDepth=4);
} // namespace nemi::render
