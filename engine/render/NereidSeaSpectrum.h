#pragma once
// Spectrum of the spectral sea, worked out on the CPU a few rows at a time (engine/fledge/sea_waves.fdg): wind waves and swell in five
// bands of wavelength, the starting amplitudes the GPU transform moves on from (NereidSeaWaves.h) and the largest waves for what
// rides on them (NereidSeaHeight.h). The steps count work, not time, so every machine takes as many.
//
// Presentation only: never an input of the deterministic simulation.
#include "NereidSeaHeight.h"
#include <array>
#include <cstdint>

namespace nemi::render::nereidsea {

inline constexpr int kSeaBands=5;
inline constexpr double kSeaLong[kSeaBands]={2311,367,58.7,9.31,1.483},kSeaTurn[kSeaBands]={0,.42,-.31,.83,-.67};
inline constexpr double kSeaLoop=1024;                  // seconds until the sea repeats

struct SeaWind {
    double gravity=9.81,windMS=7,swell=1,heading=0;     // heading: where the wind blows to, radians from east to north
    uint32_t seed=1;
    bool operator==(const SeaWind&)const=default;
};

/// Whether the waves of one wind would not do for the other.
bool windsDiffer(const SeaWind& a,const SeaWind& b);
/// Where the wind blows to on a turning body, radians from the east to the north; y: of the unit direction, towards the pole.
double beltHeading(double y,bool slow);
/// Of the block of sea_waves.fdg: the bands and the noise for a place; side: points of a band; out: 104 numbers from `turn` on.
void seaSheets(double east,double north,int side,float* out);

class SeaSpectrum {
public:
    // The result, whole once step() has said so.
    std::vector<float> start;                           // of every point of all bands side by side: its wave and the one that runs against it
    std::array<WaveList,3> big;
    float scale[kSeaBands]{},steep[kSeaBands]{};
    double shortest=370,rest=0;                         // wave number where water skin takes over from gravity; slopes shorter than the last band

    bool busy()const{return n_>0;}
    const SeaWind& wind()const{return wind_;}
    void stop(){if(n_||!start.empty())*this={};}       // its memory too

    /// n: points of a band, a power of two.
    void begin(const SeaWind& wind,int n);
    /// Some of the work; true when the result is whole. all: to the end at once.
    bool step(bool all=false);

private:
    struct Wave {double height;int32_t point;};         // of the sheet
    SeaWind wind_;int n_=0;
    std::array<int32_t,2> at_{};                        // the band and the row that come next
    std::array<double,2> sums_{};
    std::vector<double> one_,far_;                      // numbers of the points of one band; what depends on the length of a wave only
    std::vector<Wave> large_;
};

} // namespace nemi::render::nereidsea
