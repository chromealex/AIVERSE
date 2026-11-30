// Budgeted, resumable texture upload of a CPU-prepared Model (owner/render thread only).
//
// uploadModel() creates every texture and buffer of a Model in one call. For a large asset that is
// one long owner-thread frame (memcpy into staging, allocation, mip generation encode). A streaming
// host can instead call ModelUploadSlices::step() once per frame with a byte budget: it uploads the
// model's plain images (at least one per call) through the same uploadStandaloneImage() path, and
// once it returns true the final uploadModel() only creates the vertex/index buffers and finishes
// what step() does not touch. Images step() leaves to uploadModel (same result as before):
//   - shared texture-cache images (cache leases, publication policy),
//   - virtual-texture fallbacks and runtime/procedural graph images,
//   - base images of alpha-masked materials (uploadModel derives their alpha-coverage mip threshold).
// For the images it uploads the coverage fields get uploadModel's value for non-masked images (0).
// A Model abandoned half way is released with releaseModel() like any other (it frees what exists),
// after the host's usual GPU fence. Never call from a worker thread (Stage 101-104 rule).
#pragma once
#include "engine/render/Model.h"
#include <algorithm>
#include <cstdint>
#include <vector>

namespace aiverse::render {

struct ModelUploadSlices {
    size_t nextImage = 0;
    uint64_t uploadedBytes = 0;
    uint32_t uploadedImages = 0, steps = 0;
    std::vector<bool> masked;   // per image: base texture of an alpha-masked material (left to uploadModel)

    static uint64_t imageBytes(const Image& img) {
        if(img.compressed) {
            uint64_t total = 0;
            for(const auto& level : img.compressed->levels) total += level.size();
            if(total) return total;
        }
        const uint64_t texels = uint64_t(std::max(0, img.width)) * uint64_t(std::max(0, img.height));
        return texels * (img.importedLinearRadiance ? 8u : 4u) * 4u / 3u;   // + mips
    }
    bool sliceable(const Model& m, size_t i) const {
        const Image& img = m.images[i];
        return !img.tex.valid() && !img.textureCache && !img.borrowedTexture && img.textureKey.empty() &&
               img.virtualFallbackMaxDimension == 0 && !img.proceduralGraphImage && !img.proceduralGraphRetired &&
               img.width > 0 && img.height > 0 && (i >= masked.size() || !masked[i]);
    }
    // Upload images until `budgetBytes` is used (always at least one image when any is left).
    // Returns true when no image for step() is left: call uploadModel() next.
    bool step(gfx::Device& dev, Model& m, uint64_t budgetBytes) {
        if(masked.size() != m.images.size()) {
            masked.assign(m.images.size(), false);
            for(const auto& material : m.materials) {
                if(material.alpha == AlphaMode::Mask && material.baseTex >= 0 && size_t(material.baseTex) < masked.size())
                    masked[size_t(material.baseTex)] = true;
                for(int g : material.graphTextures) if(g >= 0 && size_t(g) < masked.size()) masked[size_t(g)] = true;
            }
        }
        ++steps;
        uint64_t spent = 0;
        bool any = false;
        for(; nextImage < m.images.size(); ++nextImage) {
            if(!sliceable(m, nextImage)) continue;
            Image& img = m.images[nextImage];
            const uint64_t bytes = imageBytes(img);
            if(any && spent + bytes > budgetBytes) break;
            img.alphaCoverageThreshold = 0;     // what uploadModel assigns to a non-masked image
            img.alphaCoverageMipmaps = false;
            if(uploadStandaloneImage(dev, img)) { spent += bytes; ++uploadedImages; m.markMaterialChanged(); }
            any = true;                          // a failed image is retried (and reported) by uploadModel
        }
        uploadedBytes += spent;
        return nextImage >= m.images.size();
    }
};

} // namespace aiverse::render
