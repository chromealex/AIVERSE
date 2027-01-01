#pragma once
// Single-upload shared PBR texture & material bank for all Schism gore, decal,
// non-humanoid archetype (Combat Mech, 8-Legged Spider), and mesh-fracture cap assets.
// Models borrow resident GPU TextureHandles (`Image::borrowedTexture = true`), eliminating
// redundant texture uploads (~85% gore VRAM reduction) and centralizing GPU cleanup.

#include "Drawn.h"
#include "engine/render/Model.h"
#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace nemi::demo::anatomy_fps {

enum class SchismMaterialId : std::size_t {
    OrganicFlesh = 0,
    OrganicBone,
    OrganicMarrow,
    OrganicCrossSectionCap,
    BloodPool,
    BulletHole,
    ExitWound,
    WallBloodBurst,
    WallBloodStreak,
    ConcreteExterior,
    ConcreteRubbleCap,
    GlassExterior,
    GlassFrostedCap,
    MechArmor,
    MechFrame,
    MechShearedCap,
    MechReactorCore,
    MechArmorHole,
    MechOilSplat,
    SpiderChitin,
    SpiderJoint,
    SpiderIchorCap,
    SpiderIchorSplat,
    Count
};

class SchismMaterialBank final {
public:
    bool init(gfx::Device& device) {
        if (initialized_) return true;
        std::map<std::string, std::vector<int>> pictures; // where its colours, relief and gloss are in images_, or -1
        std::size_t next = 0;
        for (drawn::Surface& surface : drawn::surfaces()) {
            if (next == templates_.size()) break;
            render::Material& material = templates_[next++] = std::move(surface.material);
            if (surface.picture.empty()) continue;
            auto [found, fresh] = pictures.try_emplace(surface.picture, 3, -1);
            if (fresh) {
                std::vector<render::Image> made = drawn::picture(surface.picture, kPictureSize);
                const std::size_t first = made.size() == 1 ? 1 : 0; // a single one is a relief
                for (std::size_t i = 0; i < made.size() && first + i < 3; ++i) {
                    made[i].repeat = surface.repeat;
                    found->second[first + i] = keepImage(device, std::move(made[i]));
                }
            }
            if ((surface.parts & 1) != 0) material.baseTex = found->second[0];
            if ((surface.parts & 2) != 0) material.normalTex = found->second[1];
            if ((surface.parts & 4) != 0) material.mrTex = found->second[2];
        }
        auto& glass = templates_[static_cast<std::size_t>(SchismMaterialId::GlassExterior)].subsurface;
        glass.mode = render::SubsurfaceMode::Thin;
        glass.thinTransmission = 0.78f;
        glass.ior = 1.52f;
        glass.transmissionTint = {0.82f, 0.94f, 1.0f};
        initialized_ = true;
        return true;
    }

    void shutdown(gfx::Device& device) {
        for (auto& img : images_) {
            if (img.tex.valid() && !img.borrowedTexture) {
                device.destroyTexture(img.tex);
            }
            img.tex = {};
        }
        images_.clear();
        initialized_ = false;
    }

    bool ready() const noexcept { return initialized_; }

    // Appends a material descriptor + its borrowed resident textures to `model` and
    // returns the material index inside `model.materials`.
    int bindMaterial(render::Model& model, SchismMaterialId id) const {
        const auto idx = static_cast<std::size_t>(id);
        if (idx >= templates_.size()) return 0;
        render::Material mat = templates_[idx];
        mat.baseTex = borrowTextureSlot(model, mat.baseTex);
        mat.normalTex = borrowTextureSlot(model, mat.normalTex);
        mat.mrTex = borrowTextureSlot(model, mat.mrTex);
        mat.emissiveTex = borrowTextureSlot(model, mat.emissiveTex);
        model.materials.push_back(std::move(mat));
        return static_cast<int>(model.materials.size() - 1);
    }

    static SchismMaterialId capMaterialForTag(uint32_t capSurfaceTag) noexcept {
        switch (capSurfaceTag) {
            case 1u: return SchismMaterialId::ConcreteRubbleCap;
            case 2u: return SchismMaterialId::GlassFrostedCap;
            case 3u: return SchismMaterialId::MechShearedCap;
            case 4u: return SchismMaterialId::SpiderIchorCap;
            default: return SchismMaterialId::OrganicCrossSectionCap;
        }
    }

private:
    static constexpr int kPictureSize = 256;

    int keepImage(gfx::Device& device, render::Image image) {
        if (!render::uploadStandaloneImage(device, image)) return -1;
        std::vector<uint8_t>{}.swap(image.rgba);
        images_.push_back(std::move(image));
        return static_cast<int>(images_.size() - 1);
    }

    static render::Image borrowed(const render::Image& owner) {
        render::Image out;
        out.name = owner.name;
        out.width = owner.width;
        out.height = owner.height;
        out.repeat = owner.repeat;
        out.nearest = owner.nearest;
        out.tex = owner.tex;
        out.borrowedTexture = true;
        return out;
    }

    int borrowTextureSlot(render::Model& model, int bankImgIdx) const {
        if (bankImgIdx < 0 || static_cast<std::size_t>(bankImgIdx) >= images_.size()) {
            return -1;
        }
        const auto& src = images_[static_cast<std::size_t>(bankImgIdx)];
        if (!src.tex.valid()) return -1;
        for (std::size_t i = 0; i < model.images.size(); ++i) {
            if (model.images[i].tex == src.tex) {
                return static_cast<int>(i);
            }
        }
        model.images.push_back(borrowed(src));
        return static_cast<int>(model.images.size() - 1);
    }

    bool initialized_ = false;
    std::vector<render::Image> images_;
    std::array<render::Material, static_cast<std::size_t>(SchismMaterialId::Count)> templates_{};
};

} // namespace nemi::demo::anatomy_fps
