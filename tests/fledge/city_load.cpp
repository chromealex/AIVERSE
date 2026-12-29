// Players without a person that load a city server, and the texts about a run (CityLoad.h).
#include "engine/fledge/CityLoad.h"
#include "tests/TestCheck.h"
#include <algorithm>
#include <cstdio>

using namespace nemi;
namespace load = fledge::city_load;

namespace {
// The chance that these players always had.
uint32_t roll(uint32_t& s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }

void thumbs() {
    int sent = 0;
    for (uint64_t seed : {1ull, 77ull, 0xfeedfacecafeull}) for (size_t who = 0; who < 40; ++who) {
        load::Thumb thumb{.chance = load::chance(seed, who)};
        uint32_t own = uint32_t(seed * 2654435761u + uint32_t(who) * 40503u + 1);
        uint64_t next = 0;
        int32_t angle = 0, mag = 0;
        bool fire = false;
        for (uint64_t now = 0; now < 60000; now += 50) {
            bool wanted = false;
            if (now >= next) {
                next = now + 500 + roll(own) % 2000;
                const int32_t a = int32_t(roll(own) & 0xFFFF), m = roll(own) % 5 ? 1000 : 0;
                const bool f = roll(own) % 40 == 0;
                wanted = a != angle || m != mag || f != fire;
                angle = a; mag = m; fire = f;
            }
            NEMI_TEST_CHECK(load::wander(thumb, now) == wanted);
            NEMI_TEST_CHECK(thumb.next == next && thumb.angle == angle && thumb.mag == mag && thumb.fire == fire);
            sent += wanted;
        }
    }
    NEMI_TEST_CHECK(sent > 4000);
}

void texts() {
    std::vector<double> ms;
    for (int i = 0; i < 200; ++i) ms.push_back(double((i * 77) % 200));
    NEMI_TEST_CHECK((load::times(ms) == std::array{99.5, 198.0, 199.0}) && std::is_sorted(ms.begin(), ms.end()));
    std::vector<double> none;
    NEMI_TEST_CHECK((load::times(none) == std::array{0.0, 0.0, 0.0}));
    const std::string run = load::run("all", {8, 40, 10, 20, 440, 20, 1000000, 5000, 1760, 1760, 88000, 44000000, 9000, 160, 11, 12, 13, 0, 5, 6, 7}, {120.4, 0.25, 1.5, 2.0625, 64.2});
    NEMI_TEST_CHECK(run == "{\"players\": 8, \"replicate\": \"all\", \"radius\": 40, \"rate\": 10, \"seconds\": 20, \"setupMs\": 120, \"stepAvgMs\": 0.250, \"stepP99Ms\": 1.500, "
                           "\"stepMaxMs\": 2.062, \"broadcastAvgMs\": 0.200, \"cpuShare\": 0.005, \"downBytesPerSec\": 5682, \"upBytesPerSec\": 28, \"snapshotsPerSec\": 10.0, "
                           "\"entitiesPerSnapshot\": 50.0, \"inView\": 56.2, \"simEvents\": 11, \"premisesTold\": 12, \"events\": 13, \"rejected\": 0, \"trafficCars\": 5, "
                           "\"trafficPeople\": 6, \"entities\": 7, \"rssMb\": 64}");
    const std::vector<std::string> names{"car", "person", "hero"};
    NEMI_TEST_CHECK(load::top(names, std::array<int64_t, 3>{30, 50, 30}, 110) == "snapshot entries by type: person 45.5% hero 27.3% car 27.3%");
    NEMI_TEST_CHECK(load::state({5, 12, 1, 1000, 30, 10, 2}, {5, .5, 1.25, 80}) ==
                    "t=   5s clients  12 step avg 0.50 ms max 1.25 ms late 1 | down 100 B/s per client, 3.0 entities per snapshot | rss 80 MB");
    NEMI_TEST_CHECK(load::far({4, 0, 10, 2000, 200, 40, 0, 0}) == "{\"bots\": 4, \"ready\": 0, \"downBytesPerSec\": 200, \"upBytesPerSec\": 20, \"snapshotsPerSec\": 4.0, \"inView\": 0.0}");
}
} // namespace

int main() {
    thumbs();
    texts();
    std::puts("ok");
    return 0;
}
