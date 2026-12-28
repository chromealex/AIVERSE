// The sphere of nearly equal cells (engine/fledge/Geodesic.h). The recorded results are those of the C++ that it took the
// place of: they must not change with the platform.
#include "engine/fledge/Geodesic.h"
#include <cstdio>
#include <cstring>
using namespace nemi::fledge;

static uint32_t hash = 2166136261u;
template<class List> static void add(const List& list) {
    for (const auto& item : list) {
        uint32_t words[sizeof item / 4];
        std::memcpy(words, &item, sizeof item);
        for (uint32_t w : words) {
            hash = (hash ^ w) * 16777619u;
            hash ^= hash >> 15;
        }
    }
}

int main() {
    const struct { int parts; uint32_t hash; } recorded[] = {{1, 0x7aa9a3d9}, {2, 0xc15e374e}, {3, 0xb526538f}, {8, 0x693882fb}, {40, 0xc99e5014}};
    int failures = 0;
    for (const auto& r : recorded) {
        const Geodesic made = geodesicSphere(r.parts);
        hash = 2166136261u;
        add(made.centres), add(made.first), add(made.next), add(made.areas), add(made.faceCentres), add(made.faceStarts);
        add(sphereChords(made.centres, made.first, made.next));
        if (made.centres.size() == size_t(10 * r.parts * r.parts + 2) && hash == r.hash) continue;
        ++failures;
        std::fprintf(stderr, "%d parts: 0x%08x\n", r.parts, hash);
    }
    if (!failures) std::puts("geodesic sphere: as recorded");
    return failures != 0;
}
