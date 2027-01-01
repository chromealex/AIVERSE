// Presentation only. PHYSIS remains the owner of authoritative weather.
#pragma once
#include <array>
#include "Math3D.h"
#include "../data/Json.h"
#include "../gfx/Gfx.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace nemi::render {
struct PostFrame;
// The fields and their order are those of AirSettings (engine/fledge/air_sky.fdg), which has the defaults and the limits too.
struct PhysicalSkySettings {
    float metersPerUnit=1, seaLevel=0;
    float rayleigh=1, mie=1, sunRadiance=20;
    float cloudBase=1500, cloudThickness=1500, cloudScale=2400;
    float coverage=.45f, extinction=.003f, anisotropy=.65f;
    float windX=12, windZ=4, haze=.00001f, rayDistance=8000;
    // Night sky: procedural stars, Milky Way, airglow and a phased moon. Celestial motion
    // follows the main sun (hour angle around the pole), so any day/night driver moves them.
    float starBrightness=1, starDensity=1, twinkle=1, milkyWay=1, nightGlow=1;
    float latitude=45, north=0, starRotation=0;          // degrees; north: azimuth of north from +Z towards +X
    float moonPhase=.4f, moonSize=2.5f, moonBrightness=1, moonTilt=5; // phase 0 new .. .5 full .. 1 new
    // The planet: ground radius and air shell thickness, exponential scale heights of the gas
    // (Rayleigh) and of the aerosols (Mie), metres; aerosol single-scattering albedo per channel
    // (1,1,1 grey water haze; orange dust scatters less blue than it absorbs). Earth by default.
    float planetRadius=6360000, atmosphereHeight=100000, rayleighHeight=8000, mieHeight=1200;
    std::array<float,3> mieTint{1,1,1};
    // Albedo of the planet's ground where view rays end below the horizon (land beyond the drawn
    // scene), linear 0..1. {0,0,0}: no ground radiance (the former look, a dark band below the horizon).
    std::array<float,3> groundAlbedo{0,0,0};
    bool enabled=false, clouds=true, godRays=true, stars=true, moon=true;
};
// CPU evaluation shared by the shader uniforms, hosts (moon as a night key light) and tests.
struct PhysicalSkyCelestial {
    float3 pole{0,1,0};          // celestial north pole, world space
    float3 axisX{1,0,0},axisY{0,0,1}; // world -> celestial frame rows together with pole (rotates with sidereal time)
    float3 moonDir{0,1,0};       // unit direction to the moon
    float moonIllumination=0;    // lit fraction of the disk, 0..1
    float moonRadius=.0072f;     // angular radius in radians
};
float3 physicalSkyRotate(float3 v,float3 axis,float angle);
PhysicalSkyCelestial evaluatePhysicalSkyCelestial(const PhysicalSkySettings& s,float3 sunDir);
// CPU twin of the pass's clear-sky single scattering (sky in shaders/air.fdg):
// radiance towards `dir` seen from `altitude` metres, for a unit sun along `sunDir`, before the
// sun colour, intensity and sunRadiance. Hosts use it to match fog, ambient and sky colours of
// forward shading to the drawn atmosphere (physicalSkyRadiance(s,sun,{0,0,1}) is the horizon).
float3 physicalSkyRadiance(const PhysicalSkySettings& s,float3 sunDir,float3 dir,float altitude=1,int steps=16,int lightSteps=4);
struct PhysicalSkyBudget { int atmosphereSteps, cloudSteps, lightSteps, raySteps; };
PhysicalSkyBudget physicalSkyBudget(int quality);
PhysicalSkySettings sanitizePhysicalSky(const PhysicalSkySettings& s);
// Each postfx.physicalSky block overlays the previous scope. Missing blocks reset
// to defaults on configure, preventing atmosphere leakage on project/map switches.
PhysicalSkySettings parsePhysicalSky(const Json& game,const Json& map,std::vector<std::string>* issues=nullptr);
class PhysicalSky {
public:
    void shutdown(gfx::Device&);
    bool draw(gfx::Device&,const PostFrame&,const PhysicalSkySettings&,int quality,double seconds,
              gfx::TextureHandle source,gfx::TextureHandle depth,
              gfx::TextureHandle target,gfx::TextureHandle scratchDepth,gfx::BufferHandle triangle,
              const float2* displacementMeters=nullptr);
    const std::string& lastError()const{return error_;}
private:
    gfx::ShaderHandle shader_;
    gfx::PipelineHandle pipe_;
    gfx::TextureHandle shaftLight_,shaftDepth_;
    gfx::TextureHandle cloudLight_,cloudDepth_;
    int cloudWidth_=0,cloudHeight_=0;
    float2 shaftCenter_{};
    std::array<float,9> shaftKey_{};
    bool shaftReady_=false,shaftUnavailable_=false;
    bool failed_=false;
    std::string error_;
};
}
