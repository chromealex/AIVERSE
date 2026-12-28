// Pictures and simple shapes for roads (engine/fledge/RoadPaint.h). The recorded result is that of the C++ that the Fledge
// code took the place of: it must not change with the platform.
#include "engine/fledge/RoadPaint.h"
#include <cmath>
#include <cstdio>
using namespace nemi::fledge;

static uint32_t hash = 2166136261u;
static void add(uint32_t v) { hash = (hash ^ v) * 16777619u; }
template <class T> static void add(const std::vector<T>& list) {
    for (const T v : list) add(uint32_t(v));
    add(uint32_t(list.size()));
}

int main() {
    for (int material = -1; material < 26; ++material) add(roadTile(material, 64));
    add(roadMarks(64));
    add(roadVerges(64));
    const uint32_t atlases = hash;

    RoadStrip city;
    city.lanes = {{1, 1, 0.75f}, {1, 1}, {0, 1, 2}, {0, 3}};
    city.median = 0.5f;
    city.left = 2.25f;
    city.right = 3;
    city.laneLines = city.medianCurb = true;
    add(roadStrip(city, 0));
    add(roadStrip(city, 4 | 8));
    RoadStrip country;
    country.lanes = {{1}, {1}, {0}, {0}};
    country.left = country.right = 1;
    country.laneLines = true;
    for (int centre = 0; centre < 5; ++centre) {
        country.centre = centre;
        add(roadStrip(country, centre));
    }
    for (int surface = 4; surface < 6; ++surface) {
        country.surface = surface;
        add(roadStrip(country, 0));
    }
    country.lanes.backward.clear();
    country.lanes.backwardUse.clear();
    country.left = 0;
    add(roadStrip(country, 0));
    const uint32_t strips = hash;

    const bool none = roadStrip({}, 0).empty() && roadTile(0, 1).empty() && roadMarks(0).empty() && roadShape("boat", 1).empty();
    for (const char* name : {"lamp", "tree", "tree_pit", "bush", "flowerbed", "bollard", "pole", "bench", "stop_sign", "shelter", "sign"}) {
        const std::vector<float> list = roadShape(name, 0.25f);
        add(uint32_t(list.size()));
        for (const float v : list) add(uint32_t(int32_t(std::floor(v * 1000 + 0.37f))));
    }
    std::printf("roads: atlases %08x, strips %08x, all %08x\n", atlases, strips, hash);
    return none && hash == 0xde2cbecau ? 0 : 1;
}
