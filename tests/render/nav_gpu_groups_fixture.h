#pragma once
#include "nav_gpu_grid_fixture.h"
#include "engine/nav/GpuNavGroups.h"
#include "tests/NumericCheck.h"

// NAV stage 2d GPU twins: flocking, formation slots and multi-agent conflict detection must equal
// engine/fledge/Crowd.h and fledge::gridMeeting bit for bit.
// Float numeric mode (Q16 kernels vs double CPU): flock accelerations and formation slots within 1e-3 (absolute plus
// relative) for at least 99% of agents / slots; conflicts are on integer grid paths and stay exact.
namespace nemi::nav::test {

inline void runGroups(gfx::Device& d) {
    if (!GpuNavGroups::supported(d)) { std::cout << "NAV GPU groups SKIP\n"; return; }
    GpuNavGroups g;
    require(g.initialize(d), "compile groups kernels", d);
    Buffers bf(d);
    Rng r(33);
    auto rf = [&](uint32_t span) { return fromQ16(int64_t(r.next() % (span * 65536u)) - int64_t(span) * 32768); };
    // --- flocking: a dense flock with coincident pairs, negative ids and pushes
    fledge::FlockRules<Real> fc;
    std::vector<fledge::FlockBird<Real>> agents;
    std::vector<Vec3> goals, pushes;
    for (int i = 0; i < 700; ++i) {
        fledge::FlockBird<Real> a{int64_t(i * 37 % 701) - 350, {rf(60), rf(8), rf(60)}, {rf(6), rf(2), rf(6)}};
        if (i % 97 == 5 && !agents.empty()) a.position = agents.back().position;   // coincident
        agents.push_back(a);
        goals.push_back(i % 50 == 0 ? a.position : Vec3{rf(80), Real{}, rf(80)});
        pushes.push_back(i % 4 ? Vec3{} : Vec3{rf(2), Real{}, rf(2)});
    }
    std::vector<std::array<uint32_t, 4>> aw;
    for (size_t i = 0; i < agents.size(); ++i) gpuFlockAgent(agents[i], goals[i], pushes[i], aw);
    const auto ab = bf.upload(aw), ob = bf.make(agents.size() * 32);
    uint32_t capped = 0;
    ::nemi::test::TwinTally flockTally, slotTally;
    fledge::FlockRules<Real> tight;
    tight.maxAccel = Real::fromRatio(3, 2); tight.separationRadius = Real::fromInt(5);
    for (const auto& cfgF : {fc, tight}) {
        const GpuGroupParams fp = gpuFlockParams(uint32_t(agents.size()), cfgF);
        submit(d, [&] { return g.encodeFlock(d, ab, ob, fp); });
        const auto fo = bf.read<std::array<uint32_t, 4>>(ob, agents.size() * 2);
        const auto ref = fledge::flock<Real>(cfgF, agents, goals, pushes);
        for (size_t i = 0; i < agents.size(); ++i) {
            if constexpr (!kDeterministicSimulation) flockTally.add(::nemi::test::vecNear(gpuReadVec3(fo[2 * i], fo[2 * i + 1]), ref[i], 1e-3));
            else require(gpuReadVec3(fo[2 * i], fo[2 * i + 1]) == ref[i], "flock agent " + std::to_string(i), d);
            capped += ref[i].length() + Real::fromRatio(1, 100) >= cfgF.maxAccel;
        }
    }
    // --- formation slots
    const auto tab = gpuSinTable();
    std::vector<GpuSlotQuery> qs;
    for (int shape = 0; shape < 4; ++shape)
        for (int n : {1, 2, 3, 7, 16, 25, 40, 101})
            for (int i = 0; i < n; ++i) {
                GpuSlotQuery q;
                q.shape = shape; q.index = i; q.count = n;
                q.spacing = i % 5 == 3 ? -rf(4) : rf(4);
                q.groundDelta = i % 9 == 0 ? Vec3{} : Vec3{rf(100), Real{}, rf(100)};
                q.target = {rf(500), rf(20), rf(500)};
                q.leader = {rf(500), rf(50), rf(500)};
                q.yawTurns = rf(6); q.pitchTurns = rf(1);
                qs.push_back(q);
            }
    std::vector<std::array<uint32_t, 4>> qw;
    for (const auto& q : qs) gpuSlotQuery(q, qw);
    const auto qb = bf.upload(qw), tb = bf.upload(tab), sb = bf.make(qs.size() * 96);
    submit(d, [&] { return g.encodeSlots(d, qb, tb, sb, uint32_t(qs.size())); });
    const auto so = bf.read<std::array<uint32_t, 4>>(sb, qs.size() * 6);
    for (size_t i = 0; i < qs.size(); ++i) {
        const auto& q = qs[i];
        const Vec3 off = fledge::formation<Real>(fledge::Formation(q.shape), q.count, q.spacing)[size_t(q.index)];
        const Vec3 slot = fledge::formationSlots<Real>(q.target, q.groundDelta, {&off, 1})[0];
        const Vec3 slot3 = fledge::formationSlot3D<Real>(q.leader, q.yawTurns, q.pitchTurns, off);
        const std::string at = "slot " + std::to_string(i);
        if constexpr (!kDeterministicSimulation) {
            slotTally.add(::nemi::test::vecNear(gpuReadVec3(so[6 * i], so[6 * i + 1]), off, 1e-3) && ::nemi::test::vecNear(gpuReadVec3(so[6 * i + 2], so[6 * i + 3]), slot, 1e-3) &&
                          ::nemi::test::vecNear(gpuReadVec3(so[6 * i + 4], so[6 * i + 5]), slot3, 1e-3));
            continue;
        }
        require(gpuReadVec3(so[6 * i], so[6 * i + 1]) == off, at + " offset", d);
        require(gpuReadVec3(so[6 * i + 2], so[6 * i + 3]) == slot, at + " ground slot", d);
        require(gpuReadVec3(so[6 * i + 4], so[6 * i + 5]) == slot3, at + " 3D slot", d);
    }
    if constexpr (!kDeterministicSimulation) {
        std::cout << "  groups float mode: flock " << flockTally.differ << "/" << flockTally.compared << ", slots " << slotTally.differ << "/"
                  << slotTally.compared << " differ (tolerance 1e-3, 1%)\n";
        require(flockTally.ok() && slotTally.ok(), "groups twins within the float tolerance", d);
    }
    // --- multi-agent conflicts: independent shortest paths (many conflicts) and a CBS solution (none)
    NavGrid grid = randomNavGrid(r, 40, 30, 15);
    GridLinks links(grid.cells(), {GridLink{3 * 40 + 2, 25 * 40 + 37, 30, true, true, 4}, GridLink{10 * 40 + 20, 12 * 40 + 22, 15, false, true, 2}});
    for (const auto& l : links.links()) { grid.cost[l.from] = 1; grid.cost[l.to] = 1; }
    std::vector<fledge::GridEnds> ag;
    std::vector<uint8_t> usedS(grid.cells()), usedG(grid.cells());
    for (int tries = 0; ag.size() < 48 && tries < 20000; ++tries) {
        const uint32_t s = r.next() % grid.cells(), t = r.next() % grid.cells();
        if (!grid.cost[s] || !grid.cost[t] || usedS[s] || usedG[t] || s == t) continue;
        if (!gridAStar(grid, s, t, &links).found()) continue;
        usedS[s] = usedG[t] = 1;
        ag.push_back({int32_t(s), int32_t(t)});
    }
    std::vector<std::vector<int32_t>> alone, together;
    for (const auto& a : ag) alone.push_back(fledge::gridTogether(gridCosts(grid, &links), {&a, 1}, false).tracks.at(0).cells);
    const auto best = fledge::gridTogether(gridCosts(grid, &links), std::span(ag).first(10), true);
    require(best.complete, "ways of agents that never meet", d);
    for (const auto& t : best.tracks) together.push_back(t.cells);
    uint32_t pairsChecked = 0, conflicts = 0, transit = 0;
    for (const auto* set : {&alone, &together}) {
        const auto& tracks = *set;
        for (const auto& t : tracks) for (int32_t c : t) transit += c < 0;
        std::vector<std::array<uint32_t, 4>> pairs;
        for (uint32_t i = 0; i < tracks.size(); ++i) for (uint32_t j = i + 1; j < tracks.size(); ++j) pairs.push_back({i, j, 0, 0});
        const auto pb = bf.upload(gpuTracks(tracks)), prb = bf.upload(pairs), cb = bf.make(pairs.size() * 16);
        submit(d, [&] { return g.encodeConflicts(d, pb, prb, cb, uint32_t(pairs.size())); });
        const auto co = bf.read<std::array<uint32_t, 4>>(cb, pairs.size());
        for (size_t k = 0; k < pairs.size(); ++k) {
            const std::vector<std::vector<int32_t>> two{tracks[pairs[k][0]], tracks[pairs[k][1]]};
            const auto c = fledge::gridMeeting(two);
            const uint32_t kind = c.tick < 0 ? 0 : c.to < 0 ? 1 : 2;   // none, in one cell, changing places
            require(co[k][0] == kind && (!kind || (co[k][1] == uint32_t(c.tick) && co[k][2] == uint32_t(c.cell) && (kind == 1 || co[k][3] == uint32_t(c.to)))),
                    "meeting of pair " + std::to_string(k), d);
            conflicts += kind != 0;
        }
        pairsChecked += uint32_t(pairs.size());
    }
    require(fledge::gridMeeting(together).tick < 0, "ways together: nobody meets", d);
    require(conflicts > 0, "agents alone meet", d);
    std::cout << "NAV GPU groups parity PASS (" << agents.size() << " flock agents x 2 configs, " << capped << " at max acceleration; " << qs.size()
              << " formation slots incl. 3D; " << pairsChecked << " agent pairs, " << conflicts << " meetings, " << transit << " link transit ticks)\n";
    g.shutdown(d);
}

} // namespace nemi::nav::test
