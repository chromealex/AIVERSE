// A block of soft matter over the Fledge rules (volume.fdg) ends in the same bits as with the C++ that they took the place of. The digests
// come from that C++. No viscosity here: its power of e comes from the C library, whose last bit may differ between systems.
#include "engine/cloth/Volume.h"
#include "engine/core/HashPrimitives.h"
#include <bit>
#include <cstdio>
#include <stdexcept>

using namespace nemi::cloth;

namespace {

uint64_t sum = 0;

void add(uint64_t v) { sum = nemi::splitMix64(sum ^ v); }
void add(float v) { add(uint64_t(std::bit_cast<uint32_t>(v))); }
void add(Vec v) { add(v.x); add(v.y); add(v.z); }

uint64_t press(unsigned cells, bool held, bool twisted) {
    Lattice block;
    block.cells = cells;
    block.pinBase = held;
    block.lower = {1100, 40000, 0, 30, 4, {1, 2, 0}};
    block.upper = {900, 9000, 0, 5, 1, {0, 0, 1}};
    std::vector<Probe> probes;
    for (int i = 0; i < 60; ++i) probes.push_back({{.005f, block.side + .03f - .0005f * float(i), 0}, .03f});
    std::vector<Vec> start;
    if (twisted)
        for (const Vec& p : simulateVolume(block, {probes.data(), 1}).rest) start.push_back({p.x + p.y * .3f, p.y, p.z * (1 - p.y * 4)});
    const auto run = simulateVolume(block, probes, nullptr, start);
    sum = 0;
    for (const auto& t : run.tetrahedra)
        for (unsigned i : t) add(uint64_t(i));
    for (const auto& f : run.frames) {
        for (const Vec& p : f.positions) add(p);
        add(f.reactionN); add(f.volumeRatio); add(f.minRatio); add(f.peakSpeed); add(uint64_t(f.contacts)); add(uint64_t(f.selfPairs));
    }
    return sum;
}

} // namespace

int main() {
    const uint64_t got[] = {press(2, true, false), press(4, true, false), press(2, false, true), press(4, true, true)};
    constexpr uint64_t want[] = {0xcf0155dd61b2b19c, 0x408bf52ae286437f, 0x87cfd7adcfa276ab, 0xe6f1ae42fba29b5b};
    int failures = 0;
    for (int i = 0; i < 4; ++i)
        if (got[i] != want[i]) {
            std::printf("block %d: 0x%llx, not 0x%llx\n", i, (unsigned long long)got[i], (unsigned long long)want[i]);
            ++failures;
        }
    try {
        Lattice wrong;
        wrong.cells = 3;
        simulateVolume(wrong, {});
        ++failures;
    } catch (const std::invalid_argument&) {
    }
    if (!failures) std::puts("a block of soft matter over Fledge: PASS");
    return failures != 0;
}
