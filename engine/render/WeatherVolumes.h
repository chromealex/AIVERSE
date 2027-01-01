#pragma once
// Weather one can see, over the HDR scene: funnels of tornadoes and waterspouts, a hurricane of
// cloud with an eye, a wall and arms, a wall of dust that comes nearer, the veil of rain, snow, fog or dust, falling drops and flakes,
// lightning. Presentation only: what the weather does is PHYSIS; world/PhysisWeatherPresentation.h
// turns a PHYSIS world into a WeatherView. World units are metres, Y is up.
#include "Math3D.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::render {
struct PostFrame;

// The fields of these structs and their order are those of engine/fledge/drawn_weather.fdg.
struct WeatherFunnel {
    double turned=0;            // radians since it was born: the wind over the radius, summed up over time
    float3 foot{};              // on the ground
    float3 dust{.40f,.30f,.205f};
    float ceiling=600;          // from the foot to the cloud it hangs from
    float radius=30;            // of the fiercest wind
    float grown=1;              // 0..1: how far it has come down
    float fire=0;               // 0..1: share of a fire whirl, glows from below
    uint32_t id=0;              // nonzero
    bool clockwise=false;       // seen from above
    bool waterspout=false;      // a pale column with spray instead of dust
};
struct WeatherHurricane {
    double turned=0;            // radians of the wall, summed up like that of a funnel
    float3 center{};            // y: underside of the cloud
    float eyeRadius=2000;       // of the clear eye
    float outerRadius=40000;
    float height=9000;          // of the wall over the underside
    float strength=1;           // 0..1
    bool enabled=false;
    bool clockwise=false;
};
// A storm of dust one can stand before and be swallowed by. The veil of WeatherFall takes over where the eye is in it.
struct WeatherDustFront {
    double rolled=0;            // metres it has gone, summed up over time: its billows roll by them
    float3 center{};            // of the whole body, on the ground
    float3 way{0,0,1};          // where it goes; y is ignored
    float3 color{.70f,.49f,.30f};   // share of light a grain gives back
    float halfWidth=20000;      // across its way; along it half of that
    float height=1500;          // of the full wall
    float grown=1;              // 0..1: it rises from the ground and settles again
    float strength=1;           // 0..1: how thick
    bool enabled=false;
};
struct WeatherBoltPoint { float3 position{};float bright=0; };   // bright 0 breaks the line
struct WeatherBolt { std::vector<WeatherBoltPoint> points;float light=1; };  // light: of this moment
struct WeatherFall {
    double fallen=0;            // metres, the speed summed up over time, so a change of it never makes drops jump
    std::array<double,3> carried{}; // metres, the wind summed up
    float3 wind{};              // m/s
    float3 color{.80f,.84f,.90f};   // of the veil under a white sky; dust is brown
    float amount=0;             // 0..1: how many drops of the budget
    float snow=0;               // 0..1: share of flakes
    float speed=6.5f;           // m/s downwards: length and slant of a streak
    float extinction=0;         // of light by everything in the air, 1/m
    float grains=0;             // 0..1: sand that flies past with the wind
};
struct WeatherView {
    static constexpr size_t kFunnels=4,kBolts=4,kBoltPoints=96;
    bool enabled=false;
    std::array<WeatherFunnel,kFunnels> funnels{};
    WeatherHurricane hurricane;
    WeatherDustFront front;
    std::vector<WeatherBolt> bolts;
    WeatherFall fall;
    float flash=0;              // light of strokes hidden in the cloud, 0..4
    float daylight=1;           // share of direct light that gets through the clouds
    double seconds=0;           // presentation clock: swaying of funnels, tumbling of flakes
};
// Clamps every number into the range the shaders are made for; drops what is not finite.
WeatherView sanitizeWeather(WeatherView);
bool weatherVisible(const WeatherView&);

// Metres behind the edge at the foot of a wall of dust, below zero before it: the outline the shader draws
// and physis::dustFrontInside() computes.
float dustFrontInside(const WeatherDustFront&,float3 position);
// Share of the star's rays it leaves at a point outside: its shadow runs ahead of it when the star stands behind.
float dustFrontLight(const WeatherDustFront&,float3 position,float3 sun);

// Corner of a camera-facing line of two world points; what a drop, a flake and a stroke are drawn with.
struct WeatherLineVertex { float3 a,b;float side=0,end=0,width=0,bright=0;float4 color{}; };
// Both are pure and deterministic: the same view gives the same vertices.
void buildWeatherBolts(const WeatherView&,std::vector<WeatherLineVertex>&);
void buildWeatherFall(const WeatherView&,float3 camera,int drops,float3 light,std::vector<WeatherLineVertex>&);

class WeatherVolumes {
public:
    void shutdown(gfx::Device&);
    // quality 2: 40 steps a ray and 3000 drops; 3: 72 and 6000. Below that PRISMA has no HDR frame
    // and nothing is drawn. False: nothing drawn.
    bool draw(gfx::Device&,const PostFrame&,const WeatherView&,int quality,
              gfx::TextureHandle source,gfx::TextureHandle depth,gfx::TextureHandle target,
              gfx::TextureHandle scratchDepth,gfx::BufferHandle triangle);
    const std::string& lastError()const{return error_;}
    size_t lastLines()const{return lines_.size()/6;}
private:
    bool make(gfx::Device&);
    gfx::ShaderHandle volume_,line_;
    gfx::PipelineHandle volumePipe_,linePipe_;
    gfx::BufferHandle buffer_;
    size_t capacity_=0;
    std::vector<WeatherLineVertex> lines_;
    bool failed_=false;
    std::string error_;
};
}
