// Local avoidance: ORCA / RVO2-style reciprocal velocity obstacles in fixed point (no floats), plus
// the yield rule: idle allies in the way are asked to step to a free side cell (and walk back later)
// instead of being treated as walls, so a unit can pass a gap of standing units.
//
// Per moving agent: up to `movement.neighbors` nearest agents (spatial hash, sorted by distance then
// entity index) become half-plane constraints on its velocity; the 2D linear program (RVO2's
// linearProgram1/2/3) picks the velocity closest to the preferred one. Cost is O(agents * K^2).
#include "Internal.h"
#include "engine/core/WorkerPool.h"
#include "engine/spatial/DenseCellLists.h"
#include "Driving.h"
#include "engine/core/SweptShapes.h"
#include "engine/fledge/Crowd.h"
#include "engine/nav/OrcaGpuBatch.h"
#include <algorithm>
#include <chrono>

namespace nemi::game {
using namespace detail;

// ORCA itself is engine/fledge/crowd_rules.fdg.
namespace {
using Other = fledge::CrowdOther<Real>;
Vec2 keepClear(Vec2 place, Vec2 velocity, Vec2 wish, Real radius, Real speed, std::span<const Other> others, Real ahead, Real step) {
    return fledge::keepClear<Real>({place, velocity, wish, radius, speed}, others, ahead, step);
}
const int kOrcaTwin = compute::computeTwinIndex("nav.orca");
constexpr size_t kAgentGrain = 32;   // agents per range on the simulation's workers
} // namespace

void GameCore::OrcaGpuDeleter::operator()(nav::OrcaGpuBatch* p) const { delete p; }

// Pipelined avoidance (rules movement.avoidanceTiming "pipelined"): the ORCA batch recorded on tick N, solved before tick
// N + 1 applies it. The layout is the GPU batch's: entries [0, S) are the solved agents with their neighbour rows,
// then every agent and every static collider as list-less neighbours. `bodies` keeps the same entries in Real for
// the CPU solve, so the CPU and the GPU twin solve exactly the same packet.
struct GameCore::AvoidanceJob {
    struct Body { Vec2 p, v, pref; Real r, speed; };
    uint32_t applyTick = 0;
    uint64_t restoreSerial = 0, id = 0;
    bool wantAsync = false, wantBlocking = false, submitted = false;
    uint32_t k = 0;
    Real invTH{}, invDt{};
    std::vector<Entity> entities;   // [0, S)
    std::vector<Body> bodies;       // [0, S + N + M)
    std::vector<nav::GpuOrcaAgent> packed;
    std::vector<uint32_t> table;    // (k + 1) per entry: count, then target entry | 0x80000000 (responsibility 1/2)
    std::shared_ptr<nav::OrcaGpuBatch::AsyncResult> slot;
};
void GameCore::AvoidanceJobDeleter::operator()(AvoidanceJob* p) const { delete p; }

void GameCore::setOrcaAvailability() {
    if (!compute_.policy) return;
    compute_.policy->setGpuAvailable(kOrcaTwin, (computeDevice_ && nav::GpuOrca::supported(*computeDevice_)) ||
                                                    (asyncDevice_ && nav::GpuOrca::residentSupported(*asyncDevice_)));
}

void GameCore::setCompute(const compute::ComputeContext& ctx, gfx::Device* device) {
    if (device != computeDevice_) { orcaGpu_.reset(); liquaGpu_.reset(); }   // GPU buffers belong to the old device
    compute_ = ctx;
    computeDevice_ = device;
    setOrcaAvailability();
    setLiquaCompute();
}

void GameCore::setAsyncCompute(gfx::Device* device) {
    if (device != asyncDevice_) {
        orcaAsync_.reset();   // buffers belong to the old device; a batch in flight there is solved on the CPU
        if (avoidanceJob_) avoidanceJob_->slot.reset();
    }
    asyncDevice_ = device;
    setOrcaAvailability();
}

void GameCore::submitAsyncCompute(gfx::Device& device) {
    AvoidanceJob* j = avoidanceJob_.get();
    if (!j || j->submitted || !j->wantAsync || asyncDevice_ != &device) return;
    j->submitted = true;   // one attempt per batch
    if (!orcaAsync_) orcaAsync_.reset(new nav::OrcaGpuBatch());
    auto slot = std::make_shared<nav::OrcaGpuBatch::AsyncResult>();
    if (orcaAsync_->submit(device, compute_.profiler, j->packed, j->table, j->k, j->invTH, j->invDt, j->id, slot)) {
        j->slot = std::move(slot);
        ++asyncStats_.submitted;
    } else if (!orcaAsync_->ready(device) && compute_.policy) {
        compute_.policy->setGpuAvailable(kOrcaTwin, computeDevice_ && nav::GpuOrca::supported(*computeDevice_));   // kernels refused
    }
}

void GameCore::collectAvoidance(Simulation& sim) {
    if (!avoidanceJob_) return;
    std::unique_ptr<AvoidanceJob, AvoidanceJobDeleter> job = std::move(avoidanceJob_);
    // a load or a state restore since the batch was recorded: its Mobile::plan came with the restored state
    if (job->applyTick != sim.tick() || job->restoreSerial != sim.stateRestoreSerial()) return;
    const uint32_t S = uint32_t(job->entities.size());
    std::vector<Vec2> v;
    if (job->slot && job->slot->done && job->slot->ok && job->slot->id == job->id && job->slot->velocities.size() >= S) {
        v.assign(job->slot->velocities.begin(), job->slot->velocities.begin() + S);
        ++asyncStats_.gpuApplied;
    } else if (job->wantBlocking && computeDevice_) {
        if (!orcaGpu_) orcaGpu_.reset(new nav::OrcaGpuBatch());
        if (orcaGpu_->run(*computeDevice_, compute_.profiler, job->packed, job->table, job->k, job->invTH, job->invDt, v)) v.resize(S);
        else { v.clear(); if (compute_.policy) compute_.policy->setGpuAvailable(kOrcaTwin, false); }
    }
    if (v.size() != S) {
        const auto t0 = std::chrono::steady_clock::now();
        v.resize(S);
        forRanges(sim.workers(), S, kAgentGrain, [&](size_t from, size_t to) {
        std::vector<Other> others;
        for (size_t s = from; s < to; ++s) {
            const AvoidanceJob::Body& a = job->bodies[s];
            const uint32_t* row = job->table.data() + size_t(s) * (job->k + 1);
            others.clear();
            for (uint32_t i = 0; i < row[0]; ++i) {
                const AvoidanceJob::Body& b = job->bodies[row[1 + i] & 0x7fffffffu];
                const Real resp = (row[1 + i] & 0x80000000u) ? kHalf : kOne;
                others.push_back({b.p, b.v, b.r, resp});
            }
            v[s] = keepClear(a.p, a.v, a.pref, a.r, a.speed, others, job->invTH, job->invDt);
        }
        });
        ++asyncStats_.cpuSolved;
        if (compute_.profiler)
            compute_.profiler->addCall(kOrcaTwin, compute::ComputePath::Cpu,
                                       uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - t0).count()));
    }
    World& w = sim.world();
    for (uint32_t s = 0; s < S; ++s)
        if (Mobile* m = w.alive(job->entities[s]) ? w.tryGet<Mobile>(job->entities[s]) : nullptr) {
            m->plan = v[s];
            m->planTick = job->applyTick;
        }
}

} // namespace nemi::game
