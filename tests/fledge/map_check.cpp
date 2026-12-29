// The check of a map: the findings behind the digest were compared with the C++ they were moved from.
#include "apps/editor/fledge/MapCheck.h"
#include "tests/TestCheck.h"

#include <cstdio>
#include <random>
#include <string>

int main() {
    using namespace nemi;
    std::mt19937 random(7);
    const auto any = [&](int n) { return int(random() % unsigned(n)); };
    uint64_t digest = 0xcbf29ce484222325ull;
    size_t found = 0;
    const auto add = [&](const std::vector<fledge::MapFinding>& findings) {
        for (const auto& f : findings)
            for (const char c : std::to_string(f.error) + std::to_string(f.object) + f.text + '\n') digest = (digest ^ uint8_t(c)) * 0x100000001b3ull;
        found += findings.size();
    };
    const std::string names[] = {"", "a", "b", "база", "d", "e1", "e2", "e3"};
    for (int i = 0; i < 4000; ++i) {
        const int wide = 8 + any(24), tall = 8 + any(24);
        std::string cells;
        for (int k = 0; k < wide * tall; ++k) cells += ".~#,="[any(5)];
        fledge::CheckedObjects o;
        for (int k = any(40); k > 0; --k) {
            o.x.push_back(float(any(wide * 4 + 8) - 4) * 0.25f), o.z.push_back(float(any(tall * 4 + 8) - 4) * 0.25f);
            o.owner.push_back(any(20) ? any(6) - 1 : 255), o.kind.push_back(any(20) ? any(16) : -1);
            o.ids.push_back(names[any(8)]), o.types.push_back(names[1 + any(7)]);
            o.wide.push_back(1 + any(5)), o.tall.push_back(1 + any(5));
        }
        const int count = any(5);
        fledge::CheckedPlayers p;
        for (int k = 0; k < count; ++k) p.names.push_back(names[1 + any(7)]), p.factions.push_back(names[any(8)]), p.flags.push_back(any(8));
        p.scripted = any(2) != 0;
        add(fledge::checkMapObjects(o, {cells, wide, tall, any(9) == 0, any(9) == 0}, count));
        add(fledge::checkMapPlayers(p, o));
        add(fledge::overlappingBuildings(o));
    }
    std::printf("check of maps: %zu findings, %016llx\n", found, static_cast<unsigned long long>(digest));
    std::fflush(stdout);
    NEMI_TEST_CHECK(digest == 0x7b50ae1725e1ff4aull);
    return 0;
}
