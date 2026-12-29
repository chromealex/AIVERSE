#pragma once
#include "engine/data/Json.h"
#include "engine/render/fledge/BenchWalk.h"
#include <stdexcept>
#include <vector>

namespace nemi::bench {
// Presentation-only shot track. Sample absolute time so frame rate cannot change the path. The rules are in engine/fledge/bench_tour.fdg.
struct CameraTour {
    struct Shot { render::Camera from, to; double duration; };
    std::vector<Shot> shots;
    double duration=0;
    void load(const Json& j) {
        shots.clear();duration=0;
        track=fledge::benchTour(j.dump(-1));duration=track.all;
        const auto camera=[&](size_t i) {
            const float* v=track.cameras.data()+7*i;
            render::Camera c;c.target={v[0],v[1],v[2]};c.distance=v[3];c.yaw=v[4];c.pitch=v[5];c.fovY=v[6];return c;
        };
        for(size_t i=0;i<track.seconds.size();++i)shots.push_back({camera(2*i),camera(2*i+1),track.seconds[i]});
    }
    bool joinsPrevious(int i) const { return fledge::benchTourJoins(track,i); }
    render::Camera sample(double time,int& shot) const {
        if(shots.empty())throw std::runtime_error("tour: empty track");
        const auto p=fledge::benchTourSample(track,time);shot=p.shot;
        render::Camera c;c.target=p.target;c.distance=p.distance;c.yaw=p.yaw;c.pitch=p.pitch;c.fovY=p.view;return c;
    }
private:
    fledge::BenchTour track;
};
}
