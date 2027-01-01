// Calls engine/fledge/texture_budget.fdg and video_colour.fdg: what stays here changes the images of the models.
#include "ModelTextureBudget.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::render {
using namespace fledge::detail;
namespace {

bool inBlocks(const Image& img) { return img.compressed && !img.compressed->levels.empty(); }
const std::vector<uint8_t>& pixelsOf(const Image& img) { return img.sharedRgba ? *img.sharedRgba : img.rgba; }

TextureUse useOf(const Image& img) {
    TextureUse out{};
    out.stored = -1;
    if (inBlocks(img)) {
        out.stored = 0;
        for (const auto& level : img.compressed->levels) out.stored += int64_t(level.size());
    }
    out.width = img.width, out.height = img.height;
    out.texel = img.importedLinearRadiance ? 8 : 4;
    out.levels = !img.nearest;
    out.kept = !modelImageReducible(img);
    return out;
}

// Pixels as whole numbers, which is what Fledge halves.
fl_arr_int wide(const std::vector<uint8_t>& from) { return {reinterpret_cast<int32_t*>(const_cast<uint8_t*>(from.data())), int64_t(from.size() / 4)}; }

} // namespace

uint64_t modelImageGpuBytes(const Image& img) { return uint64_t(nemi_fdg_texture_need(useOf(img))); }

std::vector<uint8_t> halveRgba8(const std::vector<uint8_t>& src, int width, int height, int& outW, int& outH) {
    outW = std::max(1, (width + 1) / 2), outH = std::max(1, (height + 1) / 2);
    std::vector<uint8_t> dst(size_t(outW) * size_t(outH) * 4u);
    const ThreadMemory memory;
    nemi_fdg_video_halve(wide(src), width, height, wide(dst));
    return dst;
}

bool modelImageReducible(const Image& img) {
    if (img.tex.valid() || img.borrowedTexture || img.textureCache || img.importedLinearRadiance || img.virtualFallbackMaxDimension > 0 || inBlocks(img)) return false;
    return img.width > 0 && img.height > 0 && pixelsOf(img).size() == size_t(img.width) * size_t(img.height) * 4u;
}

ModelTextureBudgetReport applyModelTextureBudget(const std::vector<Model*>& models, uint64_t budgetBytes, int startCap) {
    ModelTextureBudgetReport r;
    std::vector<Image*> all;
    std::vector<TextureUse> uses;
    for (Model* m : models)
        if (m)
            for (auto& img : m->images) {
                all.push_back(&img);
                uses.push_back(useOf(img));
                if (inBlocks(img)) ++r.compressedKept;
                else if (uses.back().kept) ++r.notReducible;
            }
    std::array<int32_t, 8> largest{};
    const auto was = uses;
    TextureBudget plan;
    {
        const ThreadMemory memory;
        plan = nemi_fdg_texture_budget(items(std::span(uses)), int64_t(std::min<uint64_t>(budgetBytes, INT64_MAX)), startCap, items(std::span(largest)));
    }
    r.budgetBytes = budgetBytes, r.images = all.size(), r.reduced = size_t(plan.reduced), r.maxDimension = plan.longest;
    r.estimatedBytesBefore = uint64_t(plan.before), r.estimatedBytesAfter = uint64_t(plan.after);
    switch (plan.reason) {
    case BudgetReason_Earlier: r.reason = "reduced to the cap chosen for earlier models"; break;
    case BudgetReason_Reduced: r.reason = "RGBA8 images reduced to fit the texture budget"; break;
    case BudgetReason_TooMuch: r.reason = "over budget after reducing RGBA8 images to 64 px: compressed / HDR images or geometry dominate"; break;
    default: break;
    }
    for (size_t i = 0; i < all.size(); ++i) {
        Image& img = *all[i];
        if (img.width == uses[i].width && img.height == uses[i].height) continue;
        std::vector<uint8_t> pixels = pixelsOf(img);
        while (img.width != uses[i].width || img.height != uses[i].height) {
            int w, h;
            pixels = halveRgba8(pixels, img.width, img.height, w, h);
            img.width = w, img.height = h;
        }
        img.sharedRgba.reset(), img.rgba = std::move(pixels);
        img.sourcePixelGeneration.reset(), img.invalidateRayAlphaCoverage();
    }
    for (const int32_t i : largest) {
        if (i < 0) break;
        const Image& img = *all[size_t(i)];
        r.largest.push_back({img.name, img.width, img.height, was[size_t(i)].width, was[size_t(i)].height, modelImageGpuBytes(img), inBlocks(img)});
    }
    return r;
}

ModelTextureBudgetReport ModelTextureBudgetLedger::apply(Model& model, const std::string& name) {
    std::lock_guard lock(mutex_);
    const uint64_t left = budgetBytes == 0 ? 0 : budgetBytes > all_.used ? budgetBytes - all_.used : 1;
    auto r = applyModelTextureBudget({&model}, left, all_.cap);
    if (r.maxDimension > 0) all_.cap = all_.cap == 0 ? r.maxDimension : std::min(all_.cap, r.maxDimension);
    all_.used += r.estimatedBytesAfter, all_.before += r.estimatedBytesBefore;
    all_.images += r.images, all_.reduced += r.reduced, all_.compressedKept += r.compressedKept;
    all_.models.push_back({name, r.estimatedBytesBefore, r.estimatedBytesAfter, r.images, r.reduced, r.maxDimension});
    if (budgetBytes > 0 && r.estimatedBytesAfter > left) all_.overBudget = true;
    return r;
}

ModelTextureBudgetLedger::Totals ModelTextureBudgetLedger::totals() const {
    std::lock_guard lock(mutex_);
    Totals out = all_;
    out.budget = budgetBytes;
    return out;
}

uint64_t autoTextureBudgetMiB(double deviceMemoryGiB, bool touchDevice) { return uint64_t(nemi_fdg_texture_budget_automatic(deviceMemoryGiB, touchDevice)); }

} // namespace nemi::render
