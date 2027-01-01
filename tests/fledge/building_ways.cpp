// The packets of the states of lifts and the ground inside buildings (engine/fledge/lift_frames.fdg and building_ground.fdg behind
// engine/buildings/BuildingLiftReplication.h and BuildingNavSource.h). The digests are those of the C++ before. Prints times with an
// argument.
#include "engine/buildings/BuildingLiftReplication.h"
#include "engine/buildings/BuildingNavSource.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cstdio>
#include <string>

using namespace nemi;
using namespace nemi::building;
namespace {
int failed = 0;
template <class T> void add(uint64_t& h, const T& v) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&v), sizeof v, h); }
void text(uint64_t& h, const std::string& s) { h = fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), h), add(h, uint8_t(255)); }
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s %016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected %016llx\n", what, (unsigned long long)wanted), ++failed;
}
uint64_t large(Random& r) { const uint64_t high = r.below(1u << 31); return high << 31 | r.below(1u << 31); }

// Mostly good states, some with one thing wrong; packets with single bytes changed or cut.
uint64_t packets() {
    Random r(5);
    uint64_t h = 1469598103934665603ull;
    for (int round = 0; round < 4000; ++round) {
        BuildingLiftStateFrame frame;
        frame.sceneId = r.below(50), frame.serverTick = large(r);
        const uint32_t lifts = r.below(40) ? r.below(5) : 33, riders = r.below(80) ? r.below(6) : 257;
        const auto rarely = [&r] { return r.below(60) == 0; };
        for (uint32_t i = 0; i < lifts; ++i) {
            BuildingLiftSnapshot s;
            s.featureIndex = rarely() ? 0 : i * 3, s.phase = BuildingLiftPhase(r.below(rarely() ? 8 : 5));
            s.currentFloor = r.below(rarely() ? 12 : 8), s.targetFloor = rarely() ? 300 : r.below(8);
            s.platformYmm = rarely() ? -1 : int64_t(r.below(1000001)), s.phaseElapsedMs = rarely() ? 700 : r.below(651);
            s.revision = rarely() ? 0 : large(r), s.passengerCount = rarely() ? 9 : r.below(9);
            frame.lifts.push_back(s);
        }
        for (uint32_t i = 0; i < riders; ++i) {
            const uint64_t actor = rarely() ? 0xffffffffull : large(r);
            frame.passengers.push_back({actor, lifts ? r.below(lifts) * 3 : 1});
        }
        std::string error = "kept";
        std::vector<uint8_t> data;
        add(h, encodeBuildingLiftStateFrame(frame, data, &error)), text(h, error);
        h = fnv1a64(data.data(), data.size(), h);
        if (data.empty()) continue;
        if (r.below(2)) data[r.below(r.below(2) ? uint32_t(data.size()) : 28)] = uint8_t(r.below(256));
        if (r.below(8) == 0) data.resize(r.below(uint32_t(data.size())));
        BuildingLiftStateFrame read;
        add(h, decodeBuildingLiftStateFrame(data, read, &error)), text(h, error);
        add(h, read.sceneId), add(h, read.serverTick);
        for (const auto& s : read.lifts)
            add(h, s.featureIndex), add(h, s.phase), add(h, s.currentFloor), add(h, s.targetFloor), add(h, s.platformYmm), add(h, s.phaseElapsedMs), add(h, s.revision),
                add(h, s.passengerCount);
        for (const auto& p : read.passengers) add(h, p.actorId), add(h, p.liftFeature);
    }
    return h;
}

uint64_t ground(double& spent) {
    using Part = lib::systems::BuildingGraphPart;
    Random r(9);
    uint64_t h = 1469598103934665603ull;
    for (int round = 0; round < 60; ++round) {
        lib::systems::BuildingStructureGraph graph;
        const float wide = 4 + float(r.below(120)) / 10.f, deep = 4 + float(r.below(120)) / 10.f;
        const auto box = [&graph](Part part, float x, float y, float z, float w, float t, float d) {
            lib::systems::BuildingGraphSolid s{};
            s.part = part, s.x0 = x, s.y0 = y, s.z0 = z, s.x1 = x + w, s.y1 = y + t, s.z1 = z + d;
            graph.solids.push_back(s);
        };
        const int floors = 1 + int(r.below(4));
        for (int f = 0; f <= floors; ++f) {
            box(Part::Floor, 0, float(f) * 3.f - .2f, 0, wide, .2f, deep);
            for (int k = 0; k < 8; ++k) {
                const Part part = Part(r.below(12));
                const float x = float(r.below(100)) / 100.f * wide, z = float(r.below(100)) / 100.f * deep, y = float(f) * 3.f + float(r.below(3)) * .1f;
                const float w = .1f + float(r.below(300)) / 100.f, t = .35f + float(r.below(300)) / 100.f, d = .1f + float(r.below(300)) / 100.f;
                box(part, x, y, z, w, t, d);
            }
        }
        const int64_t x = r.below(1000), y = r.below(100), z = r.below(1000);
        const uint32_t yaw = r.below(4);
        BuildingNavSourceOptions options;
        options.cell = Real::fromRatio(1 + r.below(4), 4);
        BuildingNavSource source;
        const auto start = std::chrono::steady_clock::now();
        if (!source.initialize(graph, wide, deep, {Real::fromRatio(x, 7), Real::fromRatio(y, 7), Real::fromRatio(-z, 7)}, yaw, options)) return 0;
        std::vector<nav::Span> here, there;
        for (int32_t row = -1; row <= source.config().depth; ++row)
            for (int32_t column = -1; column <= source.config().width; ++column) {
                here.clear(), source.spans(column, row, here);
                add(h, here.size());
                for (const auto& s : here) add(h, s.y.toDouble());
                for (int way = 0; way < 2; ++way) {
                    there.clear(), source.spans(column + way, row + 1 - way, there);
                    for (uint32_t i = 0; i <= here.size(); ++i)
                        for (uint32_t j = 0; j <= there.size(); ++j) {
                            const bool walks = source.link(column, row, i, column + way, row + 1 - way, j);
                            if (walks != source.link(column + way, row + 1 - way, j, column, row, i)) return 1;
                            add(h, walks);
                        }
                }
            }
        spent += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    }
    return h;
}
} // namespace

int main(int count, char**) {
    double spent = 0;
    const bool fixed = Real::fromRatio(1, 3).toDouble() * 65536 == 21845;
    same("states of lifts", packets(), 0x572e6b3d57546f0f);
    same("ground of buildings", ground(spent), fixed ? 0x8e884027f7c69ee5 : 0x55f746c4bb01a879);
    if (count > 1) std::printf("ground of 60 buildings %.1f ms\n", spent);
    return failed != 0;
}
