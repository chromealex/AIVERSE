#pragma once
// A match as a row of whole numbers, for the game layer in Fledge (engine/fledge/game/crossing.fdg has the same order). It is cut into
// sections, one for each component, resource or part of the module, so that only those that changed go back into the objects.
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace nemi { class Simulation; }
namespace nemi::game {

struct MatchWords {
    std::vector<int64_t> w;
    std::vector<int64_t> cuts;   // where each section starts
    void cut() { cuts.push_back(int64_t(w.size())); }
    // With `find`, the path to that number, to say where two matches differ.
    int64_t find = -1;
    std::vector<std::string> path;
    std::string found;
    void put(int64_t v) {
        if (find >= 0 && int64_t(w.size()) == find) { found.clear(); for (auto& p : path) found += p; }
        w.push_back(v);
    }
};

struct MatchReader {
    const int64_t* w = nullptr;
    size_t at = 0;
    const MatchWords* had = nullptr;   // the match that Fledge got
    const int64_t* cuts = nullptr;     // of w
    size_t sections = 0, size = 0;
    size_t section = 0;
    int64_t next() { return w[at++]; }
    // Goes to the next section; true if it is not as it was.
    bool changed() {
        const size_t s = section++, a = size_t(cuts[s]), b = s + 1 < sections ? size_t(cuts[s + 1]) : size;
        const size_t c = size_t(had->cuts[s]), d = s + 1 < had->cuts.size() ? size_t(had->cuts[s + 1]) : had->w.size();
        at = a;
        return b - a != d - c || std::memcmp(w + a, had->w.data() + c, (b - a) * 8) != 0;
    }
};

void giveMatch(MatchWords& out, Simulation& sim);
void takeMatch(MatchReader& in, Simulation& sim);

}   // namespace nemi::game
