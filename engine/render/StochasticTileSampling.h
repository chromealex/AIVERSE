// Shared stochastic tiling for repeating PBR ground maps (sediment, gravel,
// sand, soil). A repeating map sampled once per point answers with the exact
// tile period: the one-tile-lag autocorrelation of the shaded ground is 1.
// Blending a few rotated/shifted copies whose weights change only every few
// tiles (the legacy TerraWeave 4-tile detile) keeps that period locally
// (measured ~.89). This kernel uses a SUB-tile triangle lattice instead:
// each lattice site picks its own quarter turn and phase, three sites are
// blended with sharpened barycentric weights and the blend is rescaled
// around the map mean so the local contrast stays that of a single sample.
//
// Contract:
// - uv is in tile units: the map repeats every 1.0 (repeat sampler).
// - originSite is the integer lattice coordinate of local uv (0,0). Float
//   world callers pass 0. Callers that keep a large integer patch anchor
//   (TerraWeave: 4-tile patches) pass stochasticTilePatchOrigin(patch), so
//   site identities stay global and exact far from the render origin.
// - Lattice: grid = (1.75u - v, 2v). Sites are .571/.576 tiles apart at
//   60.2 degrees; a 4-tile patch maps to the integer offset (7x-4y, 8y).
// - Gradients are explicit: callers rotate the continuous UV gradients
//   (never derivatives of the per-site coordinates, which jump at edges).
// - Tangent-space normal XY sampled at a site is rotated back with
//   the opposite turn; only XY of the blend is scaled by the gain.
// - Deterministic: integer hash of (site, seed); no time, no camera seed.
// Cost: 3 taps per channel (the legacy detile uses 4) plus one coarsest-mip
// read per channel for the mean.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace nemi::render {

inline uint32_t stochasticTileHash(int32_t x,int32_t y,uint32_t seed) {
    uint32_t v=uint32_t(x)*0x9e3779b9u^uint32_t(y)*0x85ebca6bu^seed*0xc2b2ae35u;
    v^=v>>16u;v*=0x7feb352du;v^=v>>15u;v*=0x846ca68bu;return v^(v>>16u);
}
inline std::array<double,2> stochasticTileTurn(double x,double y,uint32_t turn) {
    switch(turn&3u){
        case 1u:return {-y,x};
        case 2u:return {-x,-y};
        case 3u:return {y,-x};
        default:return {x,y};
    }
}
inline std::array<int32_t,2> stochasticTilePatchOrigin(int32_t patchX,int32_t patchY) {
    return {int32_t(uint32_t(7)*uint32_t(patchX)-uint32_t(4)*uint32_t(patchY)),int32_t(uint32_t(8)*uint32_t(patchY))};
}
// Below 1/32 tile per pixel the blend keeps full single-sample contrast;
// above 1/8 tile per pixel the mip chain already averages, so the gain
// returns to 1 instead of amplifying filtered noise.
inline constexpr double kStochasticTileGainFadeStart=1.0/32.0,kStochasticTileGainFadeEnd=1.0/8.0;

struct StochasticTileChart {
    std::array<std::array<double,2>,3> uv{};   // rotated + shifted sample coordinates
    std::array<uint32_t,3> turn{};             // quarter turns applied to uv and gradients
    std::array<double,3> weight{};             // sum 1
    double gain=1;                             // contrast restoration around the map mean
};
inline StochasticTileChart stochasticTileChart(std::array<int32_t,2> originSite,double u,double v,
                                               double footprint,uint32_t seed) {
    StochasticTileChart c;
    const double gx=1.75*u-v,gy=2.0*v;
    const double cx=std::floor(gx),cy=std::floor(gy);
    double fx=gx-cx,fy=gy-cy;
    const bool upper=fx+fy>1.0;
    const int32_t cornerX=int32_t(cx)+(upper?1:0),cornerY=int32_t(cy)+(upper?1:0);
    const int32_t step=upper?-1:1;
    if(upper){fx=1.0-fx;fy=1.0-fy;}
    std::array<double,3> w{std::max(1.0-fx-fy,0.0),std::max(fx,0.0),std::max(fy,0.0)};
    double sum=0,squares=0;
    for(auto& x:w){x*=x;sum+=x;}
    for(auto& x:w){x/=std::max(sum,1e-6);squares+=x*x;}
    c.weight=w;
    const double g=1.0/std::sqrt(std::max(squares,1.0/3.0));
    double t=std::clamp((footprint-kStochasticTileGainFadeStart)/(kStochasticTileGainFadeEnd-kStochasticTileGainFadeStart),0.0,1.0);
    t=t*t*(3.0-2.0*t);
    c.gain=g+(1.0-g)*t;
    for(int i=0;i<3;++i){
        const int32_t sx=cornerX+(i==1?step:0),sy=cornerY+(i==2?step:0);
        const uint32_t h=stochasticTileHash(int32_t(uint32_t(originSite[0])+uint32_t(sx)),
                                            int32_t(uint32_t(originSite[1])+uint32_t(sy)),seed);
        const uint32_t turn=h>>30u;
        const double su=(double(sx)+0.5*double(sy))/1.75,sv=0.5*double(sy);
        const auto r=stochasticTileTurn(u-su,v-sv,turn);
        c.uv[i]={r[0]+double(h&32767u)/32768.0,r[1]+double((h>>15u)&32767u)/32768.0};
        c.turn[i]=turn;
    }
    return c;
}

} // namespace nemi::render
