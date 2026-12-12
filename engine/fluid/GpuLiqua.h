#pragma once
// GPU twin of the LIQUA substep (engine/fluid/Liqua.h): Vulkan, GLES 3.1 and Metal from one kernel body per pass.
// Each pass follows the CPU reference's operation order term by term; neighbour lists come from SPATIUM's
// GpuNeighborGrid on the same quantised points as gpuNeighborReference, so both sides visit the same neighbours.
//   deterministic mode (Fixed): bit for bit with BasicLiquaSolver<Fixed> after any number of substeps;
//   float mode (FloatReal on the CPU, float on the GPU): within a stated tolerance for one substep.
// Passes: predict (+ grid points) -> neighbour grid -> iterations x (lambda, delta, apply) -> velocity -> viscosity.
// Buffers stay on the GPU between substeps; read back only for parity checks or CPU consumers.
#include "Liqua.h"
#include "engine/compute/GpuReal.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/spatial/GpuNeighborGrid.h"
#include <array>
#include <string>
#include <vector>

namespace aiverse::fluid {

// Real constants in the uniform word array (index of the real, not of the word).
enum GpuLiquaConst : uint32_t {
    kLqInvD0 = 0, kLqKg, kLqInvWdq, kLqInvDt, kLqDt, kLqRelax, kLqVisc, kLqTensileK,
    kLqGravity = 8, kLqLo = 11, kLqHi = 14, kLqConstCount = 17
};

struct alignas(16) GpuLiquaParams {
    std::array<uint32_t, 4> info{};                      // particles, maxNeighbors, 0, 0
    std::array<std::array<uint32_t, 4>, 9> c{};          // kLqConstCount reals as words
};
static_assert(sizeof(GpuLiquaParams) == 160);

struct GpuLiquaBuffers {
    gfx::BufferHandle x, v, pred;     // 3 reals per particle
    gfx::BufferHandle lam;            // 2 reals per particle: lambda, density ratio
    gfx::BufferHandle delta, vtmp;    // 3 reals per particle
    spatial::GpuNeighborBuffers grid; // points / pairs / radix scratch / ranges / neighbour rows
};

template <class S>
inline GpuLiquaParams gpuLiquaParams(const BasicLiquaSolver<S>& s) {
    const auto& c = s.constants();
    const auto& p = s.params();
    std::vector<uint32_t> w;
    for (S v : {c.invD0, c.kg, c.invWdq, c.invDt, p.dt, p.relaxation, p.viscosity, p.tensileK,
                c.gravityDt.x, c.gravityDt.y, c.gravityDt.z, c.lo.x, c.lo.y, c.lo.z, c.hi.x, c.hi.y, c.hi.z})
        compute::gpuRealAppend(w, v);
    GpuLiquaParams g;
    g.info = {uint32_t(s.size()), p.maxNeighbors, 0, 0};
    for (size_t k = 0; k < w.size(); ++k) g.c[k / 4][k % 4] = w[k];
    return g;
}

template <class S>
inline std::vector<uint32_t> gpuLiquaPack(const std::vector<BasicVec3<S>>& v) {
    std::vector<uint32_t> w;
    w.reserve(v.size() * 3 * compute::kGpuRealWords<S>);
    for (const auto& e : v) { compute::gpuRealAppend(w, e.x); compute::gpuRealAppend(w, e.y); compute::gpuRealAppend(w, e.z); }
    return w;
}
template <class S>
inline std::vector<BasicVec3<S>> gpuLiquaUnpack(const std::vector<uint32_t>& w, size_t count) {
    std::vector<BasicVec3<S>> v(count);
    for (size_t i = 0; i < count; ++i)
        v[i] = {compute::gpuRealRead(w.data(), i * 3, S{}), compute::gpuRealRead(w.data(), i * 3 + 1, S{}),
                compute::gpuRealRead(w.data(), i * 3 + 2, S{})};
    return v;
}
// Bytes of one per-particle buffer holding `reals` reals per particle.
template <class S>
inline size_t gpuLiquaBytes(size_t particles, size_t reals) { return particles * reals * compute::kGpuRealWords<S> * 4; }

namespace gpu_liqua_detail {
enum class Pass : uint32_t { Predict, Lambda, Delta, Apply, Velocity, Viscosity, Total };

inline constexpr char kFunctions[] = R"S(
RT lqPoly6(RT r2){if(!rLt(r2,rOne()))return rZero();RT t=rSub(rOne(),r2);return rMul(rMul(t,t),t);}
RT lqSpiky(RT r2,RT kg){
    if(!rLt(r2,rOne())||!rLt(rZero(),r2))return rZero();
    RT r=rSqrt(r2);
    if(!rLt(rZero(),r))return rZero();
    RT t=rSub(rOne(),r);
    return rDiv(rMul(rMul(kg,t),t),r);
}
RT lqClamp(RT v,RT lo,RT hi){return rLt(v,lo)?lo:(rLt(hi,v)?hi:v);}
R3 lqClampBox(R3 k,R3 lo,R3 hi){return mk3(lqClamp(k.x,lo.x,hi.x),lqClamp(k.y,lo.y,hi.y),lqClamp(k.z,lo.z,hi.z));}
)S";
inline constexpr char kBox[] = R"S(
    R3 lo=mk3(CR(11u),CR(12u),CR(13u)),hi=mk3(CR(14u),CR(15u),CR(16u));
)S";
inline constexpr char kRow[] = R"S(
    uint stride=p.info.y+1u,base=i*stride,cnt=min(rows[base],p.info.y);
)S";
inline constexpr char kPredict[] = R"S(
    if(i>=p.info.x)return;
    R3 v=r3Add(LD3(vel,i),mk3(CR(8u),CR(9u),CR(10u)));
    ST3(vel,i,v);
    R3 q=lqClampBox(r3Add(LD3(xs,i),r3Scale(v,CR(4u))),lo,hi);
    ST3(pred,i,q);
    RT g=rInt(4096);
    points[i]=ivec4(rFloorInt(rMul(q.x,g)),rFloorInt(rMul(q.y,g)),rFloorInt(rMul(q.z,g)),0);
)S";
inline constexpr char kLambda[] = R"S(
    if(i>=p.info.x)return;
    R3 pi=LD3(pred,i);
    RT invD0=CR(0u),kg=CR(1u);
    RT rho=rOne(),sumGrad2=rZero();
    R3 gradI=mk3(rZero(),rZero(),rZero());
    for(uint k=0u;k<cnt;++k){
        uint j=rows[base+1u+k];
        R3 d=r3Sub(pi,LD3(pred,j));
        RT r2=r3Dot(d,d);
        rho=rAdd(rho,lqPoly6(r2));
        R3 g=r3Scale(d,rMul(lqSpiky(r2,kg),invD0));
        gradI=r3Add(gradI,g);
        sumGrad2=rAdd(sumGrad2,r3Dot(g,g));
    }
    RT ratio=rMul(rho,invD0);
    RT cst=rSub(ratio,rOne());
    if(rLt(cst,rZero()))cst=rZero();
    sumGrad2=rAdd(sumGrad2,r3Dot(gradI,gradI));
    STR(lam,i*2u,rDiv(rNeg(cst),rAdd(sumGrad2,CR(5u))));
    STR(lam,i*2u+1u,ratio);
)S";
inline constexpr char kDelta[] = R"S(
    if(i>=p.info.x)return;
    R3 pi=LD3(pred,i);
    RT kg=CR(1u),invWdq=CR(2u),tk=CR(7u),li=LDR(lam,i*2u);
    R3 acc=mk3(rZero(),rZero(),rZero());
    for(uint k=0u;k<cnt;++k){
        uint j=rows[base+1u+k];
        R3 d=r3Sub(pi,LD3(pred,j));
        RT r2=r3Dot(d,d);
        RT w=rMul(lqPoly6(r2),invWdq);
        RT w2=rMul(w,w);
        RT scorr=rNeg(rMul(tk,rMul(w2,w2)));
        acc=r3Add(acc,r3Scale(d,rMul(rAdd(rAdd(li,LDR(lam,j*2u)),scorr),lqSpiky(r2,kg))));
    }
    ST3(delta,i,r3Scale(acc,rNeg(CR(0u))));
)S";
inline constexpr char kApply[] = R"S(
    if(i>=p.info.x)return;
    ST3(pred,i,lqClampBox(r3Add(LD3(pred,i),LD3(delta,i)),lo,hi));
)S";
inline constexpr char kVelocity[] = R"S(
    if(i>=p.info.x)return;
    R3 q=LD3(pred,i);
    ST3(vtmp,i,r3Scale(r3Sub(q,LD3(xs,i)),CR(3u)));
    ST3(xs,i,q);
)S";
inline constexpr char kViscosity[] = R"S(
    if(i>=p.info.x)return;
    R3 pi=LD3(pred,i),vi=LD3(vtmp,i);
    R3 acc=mk3(rZero(),rZero(),rZero());
    for(uint k=0u;k<cnt;++k){
        uint j=rows[base+1u+k];
        R3 d=r3Sub(pi,LD3(pred,j));
        acc=r3Add(acc,r3Scale(r3Sub(LD3(vtmp,j),vi),lqPoly6(r3Dot(d,d))));
    }
    ST3(vel,i,r3Add(vi,r3Scale(acc,rMul(CR(6u),CR(0u)))));
)S";

inline uint32_t bufferCount(Pass pass) {
    switch (pass) {
    case Pass::Predict: return 4;
    case Pass::Lambda: return 3;
    case Pass::Delta: return 4;
    case Pass::Apply: return 2;
    case Pass::Velocity: return 3;
    default: return 4;
    }
}
inline std::string source(Pass pass, bool metal, bool deterministic) {
    using spatial::GpuKernelBinding;
    const std::string decl = compute::gpuRealFunctions(deterministic) + kFunctions;
    const std::string params = "uvec4 info; uvec4 c[9];";
    switch (pass) {
    case Pass::Predict:
        return spatial::gpuKernelSource(metal, {{"uint", "xs"}, {"uint", "vel", false}, {"uint", "pred", false}, {"ivec4", "points", false}},
                                        params, decl, std::string(kBox) + kPredict);
    case Pass::Lambda:
        return spatial::gpuKernelSource(metal, {{"uint", "pred"}, {"uint", "rows"}, {"uint", "lam", false}}, params, decl,
                                        std::string(kRow) + kLambda);
    case Pass::Delta:
        return spatial::gpuKernelSource(metal, {{"uint", "pred"}, {"uint", "rows"}, {"uint", "lam"}, {"uint", "delta", false}},
                                        params, decl, std::string(kRow) + kDelta);
    case Pass::Apply:
        return spatial::gpuKernelSource(metal, {{"uint", "pred", false}, {"uint", "delta"}}, params, decl, std::string(kBox) + kApply);
    case Pass::Velocity:
        return spatial::gpuKernelSource(metal, {{"uint", "pred"}, {"uint", "xs", false}, {"uint", "vtmp", false}}, params, decl, kVelocity);
    default:
        return spatial::gpuKernelSource(metal, {{"uint", "pred"}, {"uint", "vtmp"}, {"uint", "rows"}, {"uint", "vel", false}},
                                        params, decl, std::string(kRow) + kViscosity);
    }
}
} // namespace gpu_liqua_detail

// One GpuLiquaSolver compiles the kernels for one numeric mode (deterministic: Fixed words, else float words).
class GpuLiquaSolver {
    using Pass = gpu_liqua_detail::Pass;
    spatial::GpuKernelSet set_;
    spatial::GpuNeighborGrid grid_;
    bool deterministic_ = true;

public:
    static bool supported(const gfx::Device& d) {
        return spatial::gpuKernelSupported(d, 4) && spatial::GpuNeighborGrid::supported(d);
    }
    bool deterministic() const { return deterministic_; }
    bool initialize(gfx::Device& d, bool deterministic) {
        if (!supported(d)) return false;
        if (set_.ready(d) && deterministic_ != deterministic) return false;
        deterministic_ = deterministic;
        std::vector<spatial::GpuKernelSet::Source> sources;
        for (uint32_t k = 0; k < uint32_t(Pass::Total); ++k)
            sources.push_back({gpu_liqua_detail::source(Pass(k), true, deterministic),
                               gpu_liqua_detail::source(Pass(k), false, deterministic), gpu_liqua_detail::bufferCount(Pass(k))});
        if (!set_.initialize(d, sources, "LIQUA GPU solver")) return false;
        if (!grid_.initialize(d)) { set_.shutdown(d); return false; }
        return true;
    }
    // Encodes one substep (no completion). `grid` comes from BasicLiquaSolver::neighborParams() for the same
    // particle count; `iterations` from its params. False: nothing usable was written.
    bool step(gfx::Device& d, const GpuLiquaBuffers& b, const GpuLiquaParams& p, const spatial::GpuNeighborParams& grid,
              int iterations) {
        const uint32_t n = p.info[0];
        if (!set_.ready(d) || !d.frameSerial() || !n || n > spatial::kMaxGpuQueryEntries || grid.info[0] != n ||
            grid.info[3] != p.info[1] || iterations < 1 || iterations > 16) return false;
        if (!spatial::gpuBuffersDistinct({b.x, b.v, b.pred, b.lam, b.delta, b.vtmp, b.grid.points, b.grid.neighbors}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        const size_t real = deterministic_ ? 8 : 4;
        if (!bufferFits(d, b.x, n * 3 * real) || !bufferFits(d, b.v, n * 3 * real) || !bufferFits(d, b.pred, n * 3 * real) ||
            !bufferFits(d, b.lam, n * 2 * real) || !bufferFits(d, b.delta, n * 3 * real) || !bufferFits(d, b.vtmp, n * 3 * real))
            return false;
        const auto rows = b.grid.neighbors;
        if (!set_.encode(d, size_t(Pass::Predict), {b.x, b.v, b.pred, b.grid.points}, &p, sizeof p, n)) return false;
        if (!grid_.build(d, b.grid, grid)) return false;
        for (int it = 0; it < iterations; ++it) {
            if (!set_.encode(d, size_t(Pass::Lambda), {b.pred, rows, b.lam}, &p, sizeof p, n)) return false;
            if (!set_.encode(d, size_t(Pass::Delta), {b.pred, rows, b.lam, b.delta}, &p, sizeof p, n)) return false;
            if (!set_.encode(d, size_t(Pass::Apply), {b.pred, b.delta}, &p, sizeof p, n)) return false;
        }
        if (!set_.encode(d, size_t(Pass::Velocity), {b.pred, b.x, b.vtmp}, &p, sizeof p, n)) return false;
        return set_.encode(d, size_t(Pass::Viscosity), {b.pred, b.vtmp, rows, b.v}, &p, sizeof p, n);
    }
    void shutdown(gfx::Device& d) {
        set_.shutdown(d);
        grid_.shutdown(d);
    }
};

} // namespace aiverse::fluid
