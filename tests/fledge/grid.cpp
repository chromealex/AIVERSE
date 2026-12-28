// Grids of cells (engine/fledge/Grid.h). The recorded results are those of the C++ that the package took the place of:
// they must not change with the platform.
#ifdef NEMI_OLD_GRID
#include NEMI_OLD_GRID
using namespace nemi::lib;
#else
#include "engine/fledge/Grid.h"
using namespace nemi::fledge;
#endif
#include <cstdio>
#include <initializer_list>

static uint32_t state = 1;
static uint32_t next() {
    state ^= state << 13u;
    state ^= state >> 17u;
    state ^= state << 5u;
    return state;
}

template <class List> static void add(uint32_t& hash, const List& list) {
    if (!list) {
        hash = (hash ^ 0x5bd1e995u) * 16777619u;
        return;
    }
    for (const auto item : *list) {
        const auto v = uint64_t(item);
        hash = (hash ^ uint32_t(v)) * 16777619u;
        hash = (hash ^ uint32_t(v >> 32u)) * 16777619u;
        hash ^= hash >> 15u;
    }
}

int main() {
    enum { Squared, Signed, Spread, Parts, VolumeParts, Steps, Filled, Count };
    const char* const names[Count] = {"squared", "signed", "spread", "parts", "volume parts", "steps", "filled"};
    const uint32_t recorded[Count] = {0xf30af791, 0xfe793e42, 0xaddff24f, 0x72856817, 0xd3f50b18, 0x955fd9ca, 0x4e6ff152};
    uint32_t hash[Count];
    for (uint32_t& h : hash) h = 2166136261u;
    for (int round = 0; round < 400; ++round) {
        const size_t w = 1 + next() % (round % 10 ? 40u : 300u), h = 1 + next() % 40u;
        const uint32_t part = 1 + next() % 9u;
        std::vector<uint8_t> mask(w * h);
        std::vector<uint32_t> source(w * h);
        for (uint8_t& m : mask) m = next() % 10u < part ? uint8_t(1 + next() % 255u) : 0;
        for (uint32_t& s : source) s = next() % 7u ? next() % 1000u : next();
        const uint32_t loss = round % 9 ? next() % 300u : 0xfffffff0u * (round % 2);
        // sometimes one cell too many
        const size_t wide = round % 50 == 49 ? w + 1 : w;
        add(hash[Squared], gridSquaredDistance(wide, h, mask));
        add(hash[Signed], gridSignedSquaredDistance(wide, h, mask));
        for (const auto mode : {GridConnectivity::Four, GridConnectivity::Eight}) {
            add(hash[Spread], gridPropagate(wide, h, mask, source, loss, next() % 14u, mode));
            add(hash[Parts], gridComponents(wide, h, mask, mode));
        }
        const GridVolume box{1 + next() % 12u, 1 + next() % 12u, 1 + next() % 12u};
        std::vector<uint8_t> solid(box.width * box.height * box.depth);
        for (uint8_t& m : solid) m = next() % 10u < part ? uint8_t(1 + next() % 255u) : 0;
        std::vector<size_t> seeds(next() % 4u);
        for (size_t& s : seeds) s = next() % (solid.size() + (round % 40 == 39));
        for (const auto mode : {VolumeConnectivity::Six, VolumeConnectivity::Eighteen, VolumeConnectivity::TwentySix}) {
            add(hash[VolumeParts], volumeComponents(box, solid, mode));
            add(hash[Steps], volumeDistance(box, solid, seeds, mode));
            add(hash[Filled], volumeFloodFill(box, solid, next() % solid.size(), mode));
        }
    }
    int failures = 0;
    for (int i = 0; i < Count; ++i) {
        if (hash[i] == recorded[i]) continue;
        ++failures;
        std::printf("%s: 0x%08x\n", names[i], hash[i]);
    }
    if (!failures) std::puts("grids: as recorded");
    return failures != 0;
}
