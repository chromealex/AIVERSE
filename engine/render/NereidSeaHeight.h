#pragma once
// Height of the spectral sea at one place, summed on the CPU from its largest waves: what a boat, a camera or a swimmer rides
// on. The sheets the GPU draws are the same waves (NereidSeaWaves.h); the test compares the two. The sum is in engine/fledge/sea_waves.fdg.
//
// Presentation only: floats, never an input of the deterministic simulation. GPU-TWIN: the displacement sheet itself.
#include <array>
#include <cstddef>
#include <vector>

namespace nemi::render::nereidsea {

/// Four waves that are summed together. Lengths are in turns: a wave stands at kx*east + ky*north - pace*seconds + phase; dx and dy
/// are the way it runs. A wave without height takes the place of one that is not there.
struct FourWaves {double kx[4]{},ky[4]{},pace[4]{},phase[4]{};float dx[4]{},dy[4]{},height[4]{};};
/// Waves of one band, the highest first.
struct WaveList {
    std::vector<FourWaves> fours;
    std::size_t waves=0,near=0;                             // near: so many of them move the water sideways enough to matter
    std::size_t size()const{return fours.size()*4;}
    void add(double x,double y,double ux,double uy,double p,double at,double h) {
        const std::size_t i=waves++%4;if(!i)fours.emplace_back();
        FourWaves& f=fours.back();f.kx[i]=x;f.ky[i]=y;f.dx[i]=float(ux);f.dy[i]=float(uy);f.pace[i]=p;f.phase[i]=at;f.height[i]=float(h);
    }
};
struct WaveSum {double east=0,north=0,up=0;};               // sideways way and height

/// Sum of the first `count` waves, always whole groups of four, at a place in metres and a moment in seconds.
WaveSum sumWaves(const WaveList& w,std::size_t count,double east,double north,double seconds);
/// The same for the waves of three bands where the bottom takes some of them: height, and in `east` how far the water that stands here has come.
WaveSum standingWaves(const std::array<WaveList,3>& bands,double east,double north,double seconds,double depth,double open);

} // namespace nemi::render::nereidsea
