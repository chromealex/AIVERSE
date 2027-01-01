// Splash on the host: CPU previews of the in-engine splash (editor, MCP splash_preview). The timeline is the same code
// the client runs (engine/splash/SplashData.h).
#pragma once
#include <string>
#include <vector>

#include "engine/splash/SplashData.h"
#include "tools/branding/BrandImage.h"

namespace nemi::branding {

// CPU render of the in-engine splash at timeline time t, `progress` 0..1, W x H pixels.
struct SplashImages {      // decoded layer images (frames or sheet) of a spec
    std::vector<std::vector<Image>> frames;   // per layer
    std::vector<Image> sheets;                // per layer (empty when frames are used)
    std::vector<std::string> warnings;
};
std::string splashPreviewPath(const std::string& projectDir, const std::string& engineDir, const std::string& asset);
SplashImages loadSplashImages(const splash::Spec& s, const std::string& projectDir, const std::string& engineDir = {});
Image renderSplashFrame(const splash::Spec& s, const SplashImages& imgs, float t, float progress, int W, int H);
// Strip of frames side by side at the given times (labelled with the time), for agents.
Image splashStrip(const splash::Spec& s, const std::string& projectDir, const std::vector<float>& times, int W, int H, std::vector<std::string>* warnings, const std::string& engineDir = {});

} // namespace nemi::branding
