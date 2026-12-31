#pragma once
#include "Cloth.h"
#include <string>

namespace nemi::gfx {class Device;}
namespace nemi::cloth {
// Presentation samples in SI units. The host owns input history and the optional device.
struct Layer {
    float density=1000,youngPa=16000,viscosity=14,recovery=15,fiberRatio=1;
    Vec fiber{1,0,0};
};
struct Lattice {
    unsigned cells=2;
    float side=.08f,bulkPa=400000;
    Layer lower,upper;
    bool pinBase=true,selfContact=true;
};
// An optional kinematic attachment moves one free node with the probe.
// The contact point is in patch coordinates. Negative node releases it.
struct Probe {
    Vec center;
    float radius;
    int attached=-1;
    Vec target{};
};
struct VolumeFrame {
    std::vector<Vec> positions;
    float reactionN=0,volumeRatio=1,minRatio=1,peakSpeed=0;
    unsigned contacts=0,selfPairs=0;
};
struct VolumeRun {
    std::vector<Vec> rest;
    std::vector<std::array<unsigned,4>> tetrahedra;
    std::vector<VolumeFrame> frames;
};
using SphereCorrection=Vec(*)(Vec position,Probe sphere);
// Retain the last two positions for the same lattice. VolumeStep derives
// velocity from this pair on both backends. Empty history starts at rest.
struct VolumeMotion { std::vector<Vec> previous,current; };
VolumeRun advanceVolume(VolumeMotion&,const Lattice&,std::span<const Probe>,SphereCorrection,
                        gfx::Device* device=nullptr);
// One tick per probe, 120 Hz. A supplied device must run the compute path or throw.
VolumeRun simulateVolume(const Lattice&,std::span<const Probe>,SphereCorrection,gfx::Device* device=nullptr,
                         std::span<const Vec> initial={});
}
