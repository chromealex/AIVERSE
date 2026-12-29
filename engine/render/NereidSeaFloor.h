#pragma once
// What the NEREID spectral sea knows of the ground and of the eye: the bed around it, asked from the host a few places a frame
// (engine/fledge/sea_floor.fdg), and what the shaders are told of the lens, the grid and the water (engine/fledge/sea_look.fdg). Presentation only.
#include "NereidSeaGpu.h"
#include <array>
#include <functional>
#include <memory>
#include <span>

namespace nemi::render::nereidsea {

class SeaFloor {
public:
    static constexpr int kCells=128,kLevels=6;          // levels of cells from 2 m to 2 km
    struct Lie {Vec up,east,north;double radius=0,level=0;bool flat=false;};    // of the sheets

    /// Of the ground over the radius at a unit direction in steps of so many metres, and the share of ice there; either may be missing.
    SeaFloor(std::function<double(Vec,double)> heights,std::function<double(Vec)> ice);
    ~SeaFloor();
    /// Once a frame; a bit for each level that changed. instant: all at once, for stills. Clock: how much is asked depends on it.
    unsigned survey(const Lie& lie,Vec eye,double high,bool instant);
    void forget();                                      // another sea
    bool dry()const;                                    // no water anywhere around
    /// Height, share of the waves of an open sea and the way to it, for each cell of a level.
    void rows(int level,std::span<float> out)const;
    double height(double east,double north)const;       // of the bed over the still sea
    double open(double east,double north)const;         // 1 where the waves of an open sea come
    double unsure()const;                               // 1 while the learnt ground is old in part
private:
    struct State;
    std::unique_ptr<State> state_;
};

struct SeaGrid {int rings=8,drawn=0;double over=0,sun=0,skyAt=0,sky=0;};
struct SeaLook {
    double zNear=.1,zFar=1000,unit=1,reach=0,high=0,wave=0,aside=0,bed=0,sea=0,clarity=-1,thin=0,sight=0,unsure=0;
    int width=1,height=1;
    bool phone=false,flat=false,rowsDown=false,heights=false,under=false,windy=false;
    /// ways: the eye, the axes of the lens, the star, the axes of the sea; lens: the block of sea_lens.fdg from its matrix on; beds: four numbers a level.
    SeaGrid fill(const std::array<Vec,7>& ways,const float (&wide)[4],const float (&color)[3],float* lens,float* beds)const;
};

} // namespace nemi::render::nereidsea
