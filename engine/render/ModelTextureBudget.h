#pragma once
// Model texture memory budget (issue #484: keep a working lower tier when memory is limited). Before the first
// upload, estimate the GPU bytes of a loaded Model's images and, when they exceed a budget, lower the largest
// RGBA8 images by halving (2x2 box filter, the same reduction as the VT coarse fallback in Model.cpp) until the
// estimate fits. The reduced image replaces the source in the Model before uploadModel creates its texture, so a
// texture is never bound before its mip chain exists (createTexture builds level 0 and the mips in one call).
// KTX2 / DDS block-compressed images, HDR radiance and textures already on the GPU are left alone and reported.
// What is halved is decided by engine/fledge/texture_budget.fdg.
#include "Model.h"
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace nemi::render {

struct ModelTextureBudgetReport {
    uint64_t budgetBytes = 0;
    uint64_t estimatedBytesBefore = 0, estimatedBytesAfter = 0;   // RGBA8 with a full mip chain (x 4/3); blocks as stored
    int maxDimension = 0;                                         // 0: no reduction was needed
    size_t images = 0, reduced = 0, compressedKept = 0, notReducible = 0;
    std::string reason;                                           // why reduced / why it still does not fit, "" when fits
    struct Entry { std::string name; int width = 0, height = 0, sourceWidth = 0, sourceHeight = 0; uint64_t bytes = 0; bool compressed = false; };
    std::vector<Entry> largest;                                   // up to 8, by bytes after the budget, then in the order of the images
};

uint64_t modelImageGpuBytes(const Image& img);
// One 2x2 box reduction of RGBA8 pixels; odd edges repeat the last texel.
std::vector<uint8_t> halveRgba8(const std::vector<uint8_t>& src, int width, int height, int& outW, int& outH);
bool modelImageReducible(const Image& img);

// Applies the budget to every model (all share it). budgetBytes 0: only measures. startCap > 0 first brings every
// reducible image down to that size (a cap already chosen for earlier models). Call before uploadModel.
ModelTextureBudgetReport applyModelTextureBudget(const std::vector<Model*>& models, uint64_t budgetBytes, int startCap = 0);

// One budget shared by every model of a scene, in load order (main model, additions, streamed models). The cap
// only goes down: each model is first brought to the current cap, then lowered further if it does not fit what
// is left. Models already on the GPU are never replaced, so earlier models may keep more detail than later ones.
// Thread-safe: streamed models apply it on their prepare worker.
struct ModelTextureBudgetLedger {
    uint64_t budgetBytes = 0;          // 0: measure only
    std::string source;                // "recipe", "url", "auto (deviceMemory 4 GiB)", ...
    struct ModelEntry { std::string name; uint64_t before = 0, after = 0; size_t images = 0, reduced = 0; int cap = 0; };
    ModelTextureBudgetReport apply(Model& model, const std::string& name);
    struct Totals { uint64_t budget = 0, before = 0, used = 0; int cap = 0; size_t images = 0, reduced = 0, compressedKept = 0; bool overBudget = false;
                    std::vector<ModelEntry> models; };
    Totals totals() const;
private:
    mutable std::mutex mutex_;
    Totals all_;
};

// Automatic web budget from navigator.deviceMemory (GiB, rounded by the browser, at most 8) when the project sets
// none: <= 2 GiB -> 128 MiB, <= 4 GiB -> 256 MiB, else none. deviceMemoryGiB <= 0 (unknown, e.g. Safari):
// touch devices get 256 MiB, others none.
uint64_t autoTextureBudgetMiB(double deviceMemoryGiB, bool touchDevice);
}  // namespace nemi::render
