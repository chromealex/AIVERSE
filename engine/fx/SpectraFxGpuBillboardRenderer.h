// Draws the particles of SpectraFxGpuEvolution, all with one draw: engine/fledge/particle_draw.fdg.
#pragma once
#include <array>
#include <cstdint>
#include <string>
#include "../gfx/Gfx.h"
#include "../render/Math3D.h"
#include "SpectraFxGpuEvolution.h"
#include "SpectraFxGpuCompaction.h"
#include "SpectraFxGpuAlphaSort.h"
#include "FxLiveAppearance.h"

namespace nemi::fx {
class SpectraFxGpuBillboardRenderer {
public:
    enum class Shape : uint8_t { Billboard=0, HexCrystal=8, Snowflake=9 };
    struct Appearance {
        render::float3 color{1,1,1};
        float radius=0.2f;
        bool additive=false;
        Shape shape=Shape::Billboard;
        float crystalThicknessRatio=.10f; // of the radius
        render::float3 crystalNormal{0,0,1}; // in the world
        float crystalVariation=0.f; // how much crystals differ, 0 to 1
        float crystalTumbleTurns=0.f; // turns in a life, up to 8
        bool crystalEdgeAA=false; // four rays for a pixel
        uint32_t crystalSeed=1; // 24 bits
    };
    // Whether the particles need the numbers of their births.
    static bool requiresCrystalIdentity(const Appearance& a) noexcept;
    static bool validAppearance(const Appearance& a) noexcept;
    // A spot with a live change; crystals have none.
    static bool composeLiveBillboard(const Appearance& base,const LiveFxAppearance& value,Appearance& out) noexcept;

    bool init(gfx::Device& device); // no computing needed
    // Makes what crystals want. Not in a pass.
    bool prepareAppearance(const Appearance& appearance);
    // In a pass, after the step. `right` and `up` of the camera are unit vectors.
    bool draw(const SpectraFxGpuEvolution& particles,const render::mat4& viewProj,render::float3 cameraRight,render::float3 cameraUp,
              const Appearance& appearance,const SpectraFxGpuCompaction* compaction=nullptr,const SpectraFxGpuAlphaSort* alphaSort=nullptr,
              float opacity=1.f,gfx::TextureHandle slotAppearance={});
    bool ready() const {return with_[2]!=0;}
    const uint32_t* numbers() const {return with_.data();} // for the modules that draw with it
    const std::string& lastError() const {return error_;}
    void release();

private:
    bool made(int code);
    gfx::Device* device_=nullptr;
    std::array<uint32_t,8> with_{}; // what draws, of particle_draw.fdg
    std::string error_;
};
} // namespace nemi::fx
